"""Shared data loading for the trainer tools. Run the tools from anywhere in the repo."""
import collections
import functools
import json
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
RP_DOC = 'docs/reference/renegade_platinum/Trainer_Pokemon.txt'


def path(*parts):
    return os.path.join(ROOT, *parts)


def read(*parts):
    with open(path(*parts), encoding='utf-8', errors='replace') as f:
        return f.read()


def load(*parts):
    return json.loads(read(*parts))


@functools.lru_cache(None)
def enum(name):
    """Names of a generated enum; the position is the value."""
    return [line.strip() for line in read('generated', name + '.txt').splitlines() if line.strip()]


@functools.lru_cache(None)
def index(name):
    return {v: i for i, v in enumerate(enum(name))}


def norm(s):
    return re.sub(r'[^a-z0-9]', '', s.lower().replace('é', 'e').replace('♀', 'f').replace('♂', 'm'))


def pretty(const):
    """SPECIES_MR_MIME -> Mr Mime"""
    return const.split('_', 1)[1].replace('_', ' ').title() if const else '-'


@functools.lru_cache(None)
def trainers():
    out = {}
    for const in enum('trainers'):
        stem = const[len('TRAINER_'):].lower()
        if os.path.isfile(path('res/trainers/data', stem + '.json')):
            out[stem] = load('res/trainers/data', stem + '.json')
    return out


def is_unused(stem):
    return stem == 'none' or stem.startswith('dummy_') or stem.endswith('_dummy') or '_unused' in stem


@functools.lru_cache(None)
def species(const):
    return load('res/pokemon', const[len('SPECIES_'):].lower(), 'data.json')


# --- Level caps -------------------------------------------------------------

@functools.lru_cache(None)
def caps():
    """Level cap per stage: 0-8 is the number of badges, 9 is after the first Cynthia win, 10 is after
    Charon is arrested, 11 is after beating all eight Gym Leader rematches."""
    src = read('src/level_cap.c')
    order = ['COAL', 'FOREST', 'RELIC', 'COBBLE', 'FEN', 'MINE', 'ICICLE', 'BEACON']
    out = [int(re.search(r'#define LEVEL_CAP_START (\d+)', src)[1])]
    for badge in order:
        out.append(int(re.search(r'BADGE_ID_%s, (\d+)' % badge, src)[1]))
    for flag in ('DEFEATED_TRAINER_CHAMPION_CYNTHIA', 'ARRESTED_CHARON_STARK_MOUNTAIN', 'BEAT_ALL_GYM_LEADER_REMATCHES'):
        out.append(int(re.search(r'FLAG_%s, (\d+)' % flag, src)[1]))
    return out


# --- Where trainers are -----------------------------------------------------

@functools.lru_cache(None)
def areas():
    return load('tools/trainers/areas.json')


@functools.lru_cache(None)
def placements():
    """trainer stem -> set of map names that reference it"""
    out = collections.defaultdict(set)
    known = trainers()
    maps = path('res/field/maps')
    for m in os.listdir(maps):
        if not os.path.isdir(os.path.join(maps, m)):
            continue
        for name in ('events.json', 'scripts.s'):
            f = os.path.join(maps, m, name)
            if not os.path.isfile(f):
                continue
            for line in open(f, encoding='utf-8', errors='replace'):
                # Journal entries and comments mention trainers who are not there.
                if 'CreateJournalEvent' in line or line.lstrip().startswith('//'):
                    continue
                for t in re.findall(r'\bTRAINER_([A-Z0-9_]+)', line):
                    if t.lower() in known:
                        out[t.lower()].add(m)
    return out


@functools.lru_cache(None)
def rematches():
    """rematch stem -> (first battle stem, stage it unlocks at)"""
    # Vs. Seeker levels 1-5 unlock at Route 207, Celestic Town, Spear Pillar, Champion, Stark Mountain.
    stage = areas()['rematch_stages']
    out = {}
    src = read('src/overlay005/vs_seeker.c')
    for row in re.findall(r'^\s*\{ (TRAINER_[^}]*)\}', src, re.M):
        cells = [c.strip() for c in row.split(',')]
        base = cells[0][len('TRAINER_'):].lower()
        for level, cell in enumerate(cells[1:], 1):
            if cell.startswith('TRAINER_') and cell != cells[0]:
                out[cell[len('TRAINER_'):].lower()] = (base, stage[level - 1])
    # Daily Pokemon Center trainers: the first battle and four rematches use the same five steps.
    for name in areas()['daily_trainers']:
        for i in range(5):
            stem = name if i == 0 else f'{name}_rematch_{i}'
            if stem in trainers():
                out[stem] = (name, stage[i])
    return out


@functools.lru_cache(None)
def stage_table():
    """trainer stem -> (area index or None, stage or None)"""
    cfg = areas()
    by_map = {m: i for i, a in enumerate(cfg['areas']) for m in a['maps']}
    out = {}
    for stem in trainers():
        spots = sorted({by_map[m] for m in placements().get(stem, ()) if m in by_map})
        area = spots[0] if spots else None
        stage = cfg['areas'][area]['stage'] if area is not None else None
        if stem in rematches():
            base, stage = rematches()[stem]
            spots = sorted({by_map[m] for m in placements().get(base, ()) if m in by_map})
            area = spots[0] if spots else None
        elif re.search(r'^leader_\w+_rematch$', stem) or stem.startswith('rival_survival_area_'):
            stage = 10
        elif re.search(r'^(elite_four|champion)_\w+_rematch$', stem):
            stage = 11
        out[stem] = (area, cfg['stage_overrides'].get(stem, stage))
    return out


# --- Natures ----------------------------------------------------------------

@functools.lru_cache(None)
def class_genders():
    return dict(re.findall(r'\[(TRAINER_CLASS_\w+)\]\s*=\s*(GENDER_\w+)', read('include/data/trainer_class_genders.h')))


def scale_to_iv(scale):
    return scale * 31 // 255


def nature_of(stem, trainer_class, species_const, level, iv_scale):
    """Same steps as TrainerData_BuildParty in src/trainer_data.c."""
    seed = iv_scale + level + index('species')[species_const] + index('trainers')['TRAINER_' + stem.upper()]
    rnd = seed
    for _ in range(index('trainer_classes')[trainer_class]):
        seed = (seed * 1103515245 + 24691) & 0xFFFFFFFF
        rnd = seed >> 16
    low = 120 if class_genders()[trainer_class] == 'GENDER_FEMALE' else 136
    return enum('natures')[(((rnd << 8) & 0xFFFFFFFF) + low) % 25]
