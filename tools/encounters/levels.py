#!/usr/bin/env python3
"""Set and check wild Pokemon levels. The targets are explained in docs/wild_level_plan.md.

  levels.py           checks every map against its target and the level cap
  levels.py --apply   moves the levels to the targets (does nothing if they are already there)
  levels.py --report  rewrites docs/encounters_by_level.md

Only levels are changed, never species.
"""
import argparse
import fnmatch
import glob
import json
import os
import re
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'trainers'))
import common as c

LAND_WEIGHTS = [12, 11, 10, 10, 9, 9, 8, 7, 7, 6, 6, 5]
WATER_WEIGHTS = {
    'surf': [40, 20, 20, 10, 10],
    'good_rod': [40, 20, 20, 10, 10],
    'old_rod': [50, 35, 5, 5, 5],
    'super_rod': [40, 20, 25, 5, 10],
}
REPORT = 'docs/encounters_by_level.md'

# (stage, average level, maps). The stage is the one from tools/trainers/areas.json: badges owned, 9 = after the
# first Cynthia win. Each map gets the first line that matches it.
LAND = [
    (0, 2.5, 'route_201'),
    (0, 3.3, 'lake_verity_low_water'),
    (0, 4, 'route_202'),
    (0, 6, 'route_204_south'),
    (0, 6.5, 'ravaged_path route_203'),
    (0, 7.5, 'oreburgh_gate_1f'),
    (0, 9, 'oreburgh_gate_b1f'),
    (0, 8.5, 'oreburgh_mine_* route_207'),
    (1, 12.5, 'route_204_north'),
    (1, 13.5, 'valley_windworks_outside route_205_south'),
    (1, 15, 'eterna_forest'),
    (1, 16.5, 'route_205_north'),
    (1, 17, 'route_211_west mt_coronet_1f_north_room_1'),
    (2, 21, 'old_chateau*'),
    (2, 21.5, 'route_206'),
    (2, 23.5, 'wayward_cave_* route_208 mt_coronet_1f_south'),
    (2, 24.5, 'route_212_north trophy_garden'),
    (3, 28.5, 'route_209'),
    (3, 29.5, 'route_209_lost_tower_*'),
    (3, 29, 'solaceon_ruins_*'),
    (3, 30, 'route_210_south'),
    (3, 31, 'route_215'),
    (4, 34, 'route_214 ruin_maniac_cave_* maniac_tunnel'),
    (4, 35, 'valor_lakefront route_213'),
    (4, 35.5, 'route_212_south'),
    (4, 36, 'great_marsh_*'),
    (5, 39.5, 'route_210_north'),
    (5, 40, 'route_211_east'),
    (5, 40.5, 'route_218'),
    (5, 41, 'fuego_ironworks_outside'),
    (5, 42.5, 'route_221'),
    (5, 43, 'iron_island_*'),
    (6, 46.5, 'route_216 mt_coronet_1f_north_room_2 mt_coronet_b1f lake_verity'),
    (6, 47.5, 'route_217 acuity_lakefront'),
    (7, 50.5, 'lake_acuity lake_valor'),
    (9, 70.5, 'victory_road_1f_room_*'),
    (7, 51, 'mt_coronet_*'),
    (7, 54, 'sendoff_spring turnback_cave_*'),
    (7, 53.5, 'route_222'),
    (8, 63, 'victory_road_*'),
    (9, 72, 'route_224 snowpoint_temple_*'),
    (9, 73, 'route_225 route_229 route_230'),
    (9, 74, 'route_226 route_227 route_228'),
    (9, 75, 'stark_mountain_*'),
]

# Slots that keep their level: (map, land slot). Riley's cave has a rare Lv5 Riolu.
FIXED = {('iron_island_b3f', 11)}

# (stage, lowest level, highest level, maps)
SURF = [
    (6, 44, 50, 'mt_coronet_b1f lake_verity'),
    (7, 49, 55, 'lake_acuity lake_valor mt_coronet_4f_* sendoff_spring route_222 sunyshore_city'),
    (8, 58, 64, 'route_223 victory_road_b1f pokemon_league'),
    (9, 69, 75, 'victory_road_1f_room_2 route_224 route_225 route_226 route_227 route_228 route_229 route_230 resort_area'),
    (5, 37, 43, '*'),
]
GOOD_ROD = [(3, 25, 32, '*')]
SUPER_ROD = [(5, 40, 48, '*')]
WATER = {'surf': SURF, 'good_rod': GOOD_ROD, 'super_rod': SUPER_ROD}

# Water lists that keep their levels: Resort Area's Super Rod Magikarp are Lv1-100, as in Platinum.
FIXED_WATER = {('resort_area', 'super_rod')}


def match(name, table):
    return next((row for row in table if any(fnmatch.fnmatch(name, p) for p in row[-1].split())), None)


def path_of(name):
    return c.path('res/field/maps', name, 'encounters.json')


def maps():
    files = glob.glob(c.path('res/field/maps/*/encounters.json'))
    return {os.path.basename(os.path.dirname(f)): c.load(f) for f in sorted(files)}


def has_land(data):
    return data['land_rate'] and any(e['level'] for e in data['land_encounters'])


def free_slots(name):
    return [i for i in range(12) if (name, i) not in FIXED]


def land_average(name, data, slots=None):
    slots = range(12) if slots is None else slots
    return sum(data['land_encounters'][i]['level'] * LAND_WEIGHTS[i] for i in slots) / sum(LAND_WEIGHTS[i] for i in slots)


def new_land(name, data):
    levels = [e['level'] for e in data['land_encounters']]
    target = match(name, LAND)[1]
    shift = round(target - land_average(name, data, free_slots(name)))
    return [lv if (name, i) in FIXED else lv + shift for i, lv in enumerate(levels)]


def water_range(slots):
    return min(e['level_min'] for e in slots), max(e['level_max'] for e in slots)


def new_water(slots, low, high):
    """Stretch the map's old range onto low-high, so stronger slots stay stronger."""
    old_low, old_high = water_range(slots)

    def scale(level):
        return low + int((level - old_low) * (high - low) / (old_high - old_low) + 0.5)

    return [(scale(e['level_max']), scale(e['level_min'])) for e in slots]


def replace_levels(text, key, levels):
    """Replace the numbers in one encounter list, leaving the rest of the file as it is."""
    start = text.index(f'"{key}"')
    end = text.index(']', start)
    values = iter(levels)
    block, count = re.subn(r'("level(?:_max|_min)?": )\d+', lambda m: m[1] + str(next(values)), text[start:end])
    assert count == len(levels), f'{key}: {count} levels, expected {len(levels)}'
    return text[:start] + block + text[end:]


def apply():
    changed = 0
    for name, data in maps().items():
        with open(path_of(name), encoding='utf-8', newline='') as f:
            old = text = f.read()
        if has_land(data):
            text = replace_levels(text, 'land_encounters', new_land(name, data))
        for kind, table in WATER.items():
            slots = data[kind + '_encounters']
            if data[kind + '_rate'] and (name, kind) not in FIXED_WATER:
                assert list(slots[0])[:2] == ['level_max', 'level_min']
                _, low, high, _ = match(name, table)
                text = replace_levels(text, kind + '_encounters', [v for pair in new_water(slots, low, high) for v in pair])
        if text != old:
            changed += 1
            with open(path_of(name), 'w', encoding='utf-8', newline='') as f:
                f.write(text)
    print(f'{changed} maps changed')


def check():
    errors = []
    for name, data in maps().items():
        if has_land(data):
            row = match(name, LAND)
            if row is None:
                errors.append(f'{name}: no land target')
                continue
            stage, target, _ = row
            average = land_average(name, data, free_slots(name))
            highest = max(e['level'] for e in data['land_encounters'])
            if abs(average - target) > 0.55:
                errors.append(f'{name}: average {average:.1f}, target {target}')
            if highest > c.caps()[stage]:
                errors.append(f'{name}: level {highest} is over the cap of {c.caps()[stage]}')
        for kind, table in WATER.items():
            if data[kind + '_rate'] and (name, kind) not in FIXED_WATER:
                stage, low, high, _ = match(name, table)
                if water_range(data[kind + '_encounters']) != (low, high):
                    errors.append(f'{name}: {kind} {water_range(data[kind + "_encounters"])}, target {(low, high)}')
                if high > c.caps()[stage]:
                    errors.append(f'{name}: {kind} is over the cap of {c.caps()[stage]}')
                if any(e['level_min'] > e['level_max'] for e in data[kind + '_encounters']):
                    errors.append(f'{name}: {kind} has a minimum above its maximum')
    print('\n'.join(errors) or 'All wild levels are on target.')
    return not errors


def report():
    """Rewrite the table, keeping the text above it and which maps count as post-game."""
    text = c.read(REPORT)
    old = {m[2]: (m[1], m[3]) for m in re.finditer(r'^\| \d+ \| (.+?) \(`(\w+)`\) \|.*\| (✔?) ?\|$', text, re.M)}
    rows = []
    for name, data in maps().items():
        if has_land(data):
            levels = [e['level'] for e in data['land_encounters']]
            basis, average = 'Land', land_average(name, data)
        else:
            kind = next((k for k in ('surf', 'super_rod', 'good_rod', 'old_rod') if data[k + '_rate']), None)
            if kind is None:
                continue
            levels = [(e['level_min'] + e['level_max']) / 2 for e in data[kind + '_encounters']]
            basis = kind.replace('_', ' ').title()
            average = sum(lv * w for lv, w in zip(levels, WATER_WEIGHTS[kind])) / 100
        title, post = old[name]
        rows.append((average, title, name, basis, int(min(levels)), int(max(levels)), post))
    rows.sort(key=lambda r: (round(r[0], 6), r[1]))
    assert len(rows) == len(old), f'{len(rows)} maps, the table had {len(old)}'
    head = text[:text.index('| 1 | ')]
    lines = [f'| {i} | {t} (`{n}`) | {b} | {a:.1f} | {lo} | {hi} | {p + " " if p else ""}|'
             for i, (a, t, n, b, lo, hi, p) in enumerate(rows, 1)]
    with open(c.path(REPORT), 'w', encoding='utf-8') as f:
        f.write(head + '\n'.join(lines) + '\n')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--apply', action='store_true')
    ap.add_argument('--report', action='store_true')
    args = ap.parse_args()
    if args.apply:
        apply()
    if args.report:
        report()
    sys.exit(not check())


if __name__ == '__main__':
    main()
