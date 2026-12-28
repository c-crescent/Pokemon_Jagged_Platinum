#!/usr/bin/env python3
"""Check trainer parties against docs/trainer_difficulty_plan.md. Exits with 1 if there are errors.

  check.py                      all trainers in use, errors only
  check.py leader_roark         one or more trainers
  check.py --area "Oreburgh Gym" --warnings
  check.py --stage 0            everyone met before the first badge
"""
import argparse
import collections
import functools
import re
import sys

import common as c

BOSS = re.compile(r'^(leader|elite_four|champion|commander|galactic_boss|rival)_')
CAP_BOSS = re.compile(r'^(leader|elite_four|champion)_')  # the level caps are set by these
MAX_PARTY = 6
# Cynthia is meant to be above the cap.
ABOVE_CAP = {'champion_cynthia': 76, 'champion_cynthia_rematch': 100}

# Moves a boss may know early, agreed with the user (see the plan, design rule 5).
EARLY_MOVES = {
    ('leader_gardenia', 'SPECIES_BRELOOM', 'MOVE_SPORE'),
    ('leader_maylene', 'SPECIES_LUCARIO', 'MOVE_EXTREME_SPEED'),
}

# Pokemon a boss may have before they could evolve, as in the original game (see the plan, design rule 5).
EARLY_EVOLUTIONS = {
    ('commander_mars_valley_windworks', 'SPECIES_PURUGLY'),
    ('commander_jupiter_team_galactic_eterna_building', 'SPECIES_SKUNTANK'),
}

# Bosses with fewer than six Pokemon by design.
SMALL_TEAMS = {
    'rival_route_201': 1,
    'commander_mars_valley_windworks': 4,
    'commander_jupiter_team_galactic_eterna_building': 5,
    'galactic_boss_cyrus_celestic_town_ruins': 5,
}

# Design rule 10: trainers get nothing that makes the player miss.
MISS_MOVE_EFFECTS = {'BATTLE_EFFECT_' + e for e in (
    'ACC_DOWN', 'ACC_DOWN_2', 'LOWER_ACCURACY_HIT', 'EVA_UP', 'EVA_UP_2', 'EVA_UP_2_MINIMIZE')}
MISS_ALLOWED = {'MOVE_OCTAZOOKA'}  # signature move
MISS_HOLD_EFFECT = 'HOLD_EFFECT_ACC_REDUCE'


# Attacks never suggested as a stronger alternative, because the extra power has a price or a condition.
# Superpower is suggested despite its drawback, and Focus Punch is not (decided with the user).
COSTLY_EFFECTS = {'BATTLE_EFFECT_' + e for e in (
    'BIDE', 'BOUNCE', 'CHARGE_TURN_DEF_UP', 'CHARGE_TURN_HIGH_CRIT', 'CHARGE_TURN_HIGH_CRIT_FLINCH',
    'CONTINUE_AND_CONFUSE_SELF', 'CRASH_ON_MISS', 'DAMAGE_WHILE_ASLEEP', 'DEF_SPD_DOWN_HIT', 'DIG', 'DIVE',
    'DOUBLE_POWER_IF_HIT', 'DOUBLE_POWER_IF_MOVING_SECOND', 'DOUBLE_POWER_WHEN_STATUSED', 'FAIL_IF_NOT_USED_ALL_OTHER_MOVES',
    'FLY', 'HALVE_DEFENSE', 'HIT_FIRST_IF_TARGET_ATTACKING', 'HIT_IN_3_TURNS', 'HIT_LAST_WHIFF_IF_HIT',
    'INCREASE_POWER_WITH_LESS_HP', 'INCREASE_POWER_WITH_MORE_HP', 'RECHARGE_AFTER',
    'RECOIL_BURN_HIT', 'RECOIL_HALF', 'RECOIL_PARALYZE_HIT', 'RECOIL_QUARTER', 'RECOIL_THIRD',
    'RECOVER_DAMAGE_SLEEP', 'SHADOW_FORCE', 'SKIP_CHARGE_TURN_IN_SUN', 'SPEED_DOWN_HIT', 'USER_SP_ATK_DOWN_2')}


@functools.lru_cache(None)
def move_data(move):
    return c.load('res/moves', move[len('MOVE_'):].lower(), 'data.json')


def makes_player_miss(move):
    return move not in MISS_ALLOWED and move_data(move)['effect']['type'] in MISS_MOVE_EFFECTS


@functools.lru_cache(None)
def punching_moves():
    table = re.search(r'sPunchingMoves\[\]\s*=\s*\{(.*?)\}', c.read('src/battle/battle_lib.c'), re.S)
    return set(re.findall(r'MOVE_\w+', table.group(1)))


def team_weather(party):
    """Weather the team can set up itself: a subset of {'hail', 'rain', 'sandstorm', 'sun'}"""
    out = set()
    for mon in party:
        ability = c.species(mon['species'])['abilities'][bool(mon.get('second_ability'))]
        moves = mon.get('moves') or []
        if ability == 'ABILITY_SNOW_WARNING' or 'MOVE_HAIL' in moves:
            out.add('hail')
        if ability == 'ABILITY_DRIZZLE' or 'MOVE_RAIN_DANCE' in moves:
            out.add('rain')
        if ability == 'ABILITY_SAND_STREAM' or 'MOVE_SANDSTORM' in moves:
            out.add('sandstorm')
        if ability == 'ABILITY_DROUGHT' or 'MOVE_SUNNY_DAY' in moves:
            out.add('sun')
    return out


COSTS = {'BATTLE_EFFECT_USER_SP_ATK_DOWN_2', 'BATTLE_EFFECT_CHARGE_TURN_DEF_UP'}


# Second Abilities that need weather, and maps that always have it
WEATHER_ABILITIES = {
    'ABILITY_SWIFT_SWIM': 'rain', 'ABILITY_RAIN_DISH': 'rain', 'ABILITY_HYDRATION': 'rain',
    'ABILITY_CHLOROPHYLL': 'sun', 'ABILITY_SOLAR_POWER': 'sun', 'ABILITY_HARVEST': 'sun',
    'ABILITY_SAND_RUSH': 'sandstorm', 'ABILITY_SAND_FORCE': 'sandstorm', 'ABILITY_ICE_BODY': 'hail',
}
MAP_WEATHER = {'route_228': 'sandstorm', 'route_212_south': 'rain', 'route_216': 'hail', 'route_217': 'hail'}


def map_weather(stem):
    base = c.rematches().get(stem, (stem,))[0]
    return {MAP_WEATHER[m] for m in c.placements().get(base, ()) if m in MAP_WEATHER}


def expected_power(const, move, weather=frozenset(), item=None, slot=0):
    """(power x accuracy, accuracy) in this hack, or None for status and variable-power moves"""
    data = move_data(move)
    effect, power, accuracy = data['effect']['type'], data['power'] or 0, data['accuracy'] or 100
    if data['class'] == 'CLASS_STATUS' or power <= 1:
        return None
    ability = c.species(const)['abilities'][slot]
    if ability == 'ABILITY_SHEER_FORCE' and data['effect']['chance'] and effect not in COSTS:
        power *= 1.3
    if ability == 'ABILITY_TECHNICIAN' and power <= 60:
        power *= 1.5
    if ability == 'ABILITY_IRON_FIST' and move in punching_moves():
        power *= 1.2
    if effect == 'BATTLE_EFFECT_REMOVE_HELD_ITEM':
        power *= 1.5  # the player's Pokemon usually hold something
    if effect == 'BATTLE_EFFECT_DOUBLE_POWER_WHEN_STATUSED' and item in ('ITEM_FLAME_ORB', 'ITEM_TOXIC_ORB'):
        power *= 2
    if effect == 'BATTLE_EFFECT_MULTI_HIT':
        power *= 5 if ability == 'ABILITY_SKILL_LINK' else 3
    if effect in ('BATTLE_EFFECT_HIT_TWICE', 'BATTLE_EFFECT_POISON_MULTI_HIT'):
        power *= 2
    if (effect == 'BATTLE_EFFECT_BLIZZARD' and 'hail' in weather) or (effect == 'BATTLE_EFFECT_THUNDER' and 'rain' in weather):
        accuracy = 100
    return power * accuracy / 100, accuracy


def stronger_move(const, level, moves, move, weather, form=0, item=None, slot=0):
    """The strongest attack of the same type and class it could know instead, if better than this one"""
    now, data = expected_power(const, move, weather, item, slot), move_data(move)
    if now is None or data['priority'] > 0:
        return None
    best = None
    for other, known in all_moves(const, form).items():
        new = move_data(other)
        if (known > level or other in moves or new['type'] != data['type'] or new['class'] != data['class']
                or new['priority'] < data['priority'] or new['effect']['type'] in COSTLY_EFFECTS or makes_player_miss(other)):
            continue
        power = expected_power(const, other, weather, item, slot)
        if power and power[0] > now[0] and power[1] >= min(90, now[1]) and (best is None or power[0] > best[1]):
            best = other, power[0]
    return best and best[0]


def describe(move):
    data = move_data(move)
    note = {'BATTLE_EFFECT_MULTI_HIT': ' per hit', 'BATTLE_EFFECT_HIT_TWICE': ' per hit',
            'BATTLE_EFFECT_POISON_MULTI_HIT': ' per hit', 'BATTLE_EFFECT_REMOVE_HELD_ITEM': ', x1.5 against a held item'}
    accuracy = f'{data["accuracy"]}%' if data['accuracy'] else 'never misses'
    return f'{data["name"]} ({data["power"]} power{note.get(data["effect"]["type"], "")}, {accuracy})'


@functools.lru_cache(None)
def miss_items():
    out = set()
    for const in c.enum('items'):
        try:
            data = c.load('res/items/data', const[len('ITEM_'):].lower() + '.json')
        except FileNotFoundError:
            continue
        if data.get('holdEffect') == MISS_HOLD_EFFECT:
            out.add(const)
    return out


def default_moves(const, level):
    """The last four level-up moves, used when a trainer Pokemon has no set moves."""
    out = []
    for need, move in c.species(const)['learnset']['by_level']:
        if need <= level and move not in out:
            out.append(move)
    return out[-4:]


@functools.lru_cache(None)
def parents():
    """species -> (pre-evolution, lowest level it can evolve at)"""
    out = {}
    for const in c.enum('species'):
        try:
            data = c.species(const)
        except FileNotFoundError:
            continue
        for method, param, target in data.get('evolutions') or []:
            level = param if isinstance(param, int) and method.startswith('EVO_LEVEL') else 1
            if target not in out or level < out[target][1]:
                out[target] = (const, level)
    return out


def line(const):
    """The species and its pre-evolutions."""
    out = [const]
    while out[-1] in parents():
        out.append(parents()[out[-1]][0])
    return out


def min_level(const):
    level = 1
    while const in parents():
        const, need = parents()[const]
        level = max(level, need)
    return level


@functools.lru_cache(None)
def machine_moves():
    out = {}
    for kind, count in (('tm', 92), ('hm', 8)):
        for i in range(1, count + 1):
            out[f'{kind.upper()}{i:02}'] = c.load('res/items/data', f'{kind}{i:02}.json')['teachesMove']
    return out


# The move each Rotom form learns when it changes form (rotomFormMoves in src/pokemon.c), by form number.
ROTOM_FORM_MOVES = (None, 'MOVE_OVERHEAT', 'MOVE_HYDRO_PUMP', 'MOVE_BLIZZARD', 'MOVE_AIR_SLASH', 'MOVE_LEAF_STORM')
# Forms with their own learnsets, by form number.
FORM_LEARNSETS = {
    'SPECIES_WORMADAM': (None, 'sandy', 'trash'),
}
# Forms the player can change at will. Moves carry over, so these add to the base form's.
CHANGEABLE_FORMS = {
    'SPECIES_SHAYMIN': (None, 'sky'),
    'SPECIES_GIRATINA': (None, 'origin'),
    'SPECIES_DEOXYS': (None, 'attack', 'defense', 'speed'),
}


@functools.lru_cache(None)
def all_moves(const, form=0):
    """move -> lowest level it can be known at (1 for TM, tutor, egg and form moves)"""
    out = {}
    if const == 'SPECIES_ROTOM' and form:
        out[ROTOM_FORM_MOVES[form]] = 1
    learnsets = []
    for s in line(const):
        learnset = c.species(s)['learnset']
        if s in FORM_LEARNSETS and form:
            learnset = c.load('res/pokemon', s[len('SPECIES_'):].lower(), 'forms', FORM_LEARNSETS[s][form], 'data.json')['learnset']
        learnsets.append(learnset)
    if const in CHANGEABLE_FORMS and form:
        learnsets.append(c.load('res/pokemon', const[len('SPECIES_'):].lower(), 'forms', CHANGEABLE_FORMS[const][form], 'data.json')['learnset'])
    for learnset in learnsets:
        for level, move in learnset['by_level']:
            out[move] = min(level, out.get(move, 101))
        for tm in learnset.get('by_tm', []):
            out[machine_moves()[tm]] = 1
        for move in learnset.get('by_tutor', []) + learnset.get('egg_moves', []):
            out[move] = 1
    # Grandma Wilma on Route 210 teaches it to any Dragon type; it isn't in the learnsets.
    if 'TYPE_DRAGON' in c.species(const)['types']:
        out['MOVE_DRACO_METEOR'] = 1
    return out


def check(stem):
    errors, warnings = [], []
    data = c.trainers()[stem]
    party = data['party']
    _, stage = c.stage_table()[stem]
    cap = ABOVE_CAP.get(stem, c.caps()[stage] if stage is not None else None)
    boss = bool(BOSS.match(stem))

    if len(party) > MAX_PARTY:
        errors.append(f'{len(party)} Pokemon; only the first {MAX_PARTY} are used')
    if not data['ai_flags']:
        warnings.append('no AI flags')
    elif 'AI_FLAG_EVAL_ATTACK' not in data['ai_flags']:
        warnings.append('AI has no AI_FLAG_EVAL_ATTACK')
    if boss and 'AI_FLAG_EXPERT' not in data['ai_flags']:
        warnings.append('boss without AI_FLAG_EXPERT')
    # The build writes items and moves for the whole party or for nobody, going by the first member.
    for field in ('item', 'moves'):
        has = [mon.get(field) is not None for mon in party]
        if any(has) and not has[0]:
            errors.append(f'"{field}" is ignored for everyone because the first Pokemon has none')
        elif any(has) and not all(has):
            errors.append(f'"{field}" is missing on some Pokemon but the first one has it')
    if re.match('commander_|galactic_boss_', stem) and 'spear_pillar' not in stem and not data['double_battle']:
        warnings.append('Team Galactic boss without a double battle')
    if boss and stage is not None:
        ace = max(mon['level'] for mon in party)
        if CAP_BOSS.match(stem) and any(mon['level'] != ace for mon in party):
            warnings.append('cap boss whose Pokemon are not all the same level')
        if ace < cap and CAP_BOSS.match(stem):
            warnings.append(f'ace is Lv{ace}, cap is {cap}')
        want = next((n for name, n in SMALL_TEAMS.items() if stem.startswith(name)), 6)
        if len(party) < want:
            warnings.append(f'boss has {len(party)} Pokemon')

    weather = team_weather([mon for mon in party if mon['species'] in c.index('species')])
    for i, mon in enumerate(party, 1):
        const, level = mon['species'], mon['level']
        who = f'{i}. {c.pretty(const)} Lv{level}'
        if const not in c.index('species'):
            errors.append(f'{who}: unknown species')
            continue
        if cap is not None and level > cap:
            errors.append(f'{who}: above the level cap of {cap}')
        if mon.get('second_ability') and c.species(const)['abilities'][1] == 'ABILITY_NONE':
            errors.append(f'{who}: has no second ability')
        slot = int(bool(mon.get('second_ability')))
        needs = WEATHER_ABILITIES.get(c.species(const)['abilities'][slot])
        if slot and needs and needs not in weather | map_weather(stem):
            warnings.append(f'{who}: {c.pretty(c.species(const)["abilities"][slot])} without {needs}')
        need = min_level(const)
        if level < need and (stem, const) not in EARLY_EVOLUTIONS:
            errors.append(f'{who}: cannot be evolved before Lv{need}')
        if mon.get('item') is not None and mon['item'] not in c.index('items'):
            errors.append(f'{who}: unknown item {mon["item"]}')
        if mon.get('item') in miss_items():
            errors.append(f'{who}: {c.pretty(mon["item"])} makes the player miss (rule 10)')
        for move in default_moves(const, level) if mon.get('moves') is None else set(mon['moves']):
            if move in c.index('moves') and move != 'MOVE_NONE' and makes_player_miss(move):
                errors.append(f'{who}: {c.pretty(move)} makes the player miss (rule 10)')
        if mon.get('moves') is None:
            if boss:
                warnings.append(f'{who}: no moves set, uses its last four level-up moves')
            continue
        moves = [m for m in mon['moves'] if m != 'MOVE_NONE']
        if not moves:
            errors.append(f'{who}: has no moves')
        elif len(moves) < 4:
            warnings.append(f'{who}: only {len(moves)} moves')
        for move, n in collections.Counter(moves).items():
            if n > 1:
                errors.append(f'{who}: {c.pretty(move)} is listed {n} times')
            if move not in c.index('moves'):
                errors.append(f'{who}: unknown move {move}')
            elif const != 'SPECIES_SMEARGLE':
                known = all_moves(const, mon.get('form', 0)).get(move)
                if known is None:
                    errors.append(f'{who}: cannot learn {c.pretty(move)}')
                elif known > level and (stem, const, move) not in EARLY_MOVES:
                    errors.append(f'{who}: learns {c.pretty(move)} at Lv{known}')
                better = stronger_move(const, level, moves, move, weather, mon.get('form', 0), mon.get('item'), slot)
                if better:
                    warnings.append(f'{who}: {describe(move)} is weaker than {describe(better)}')
    return errors, warnings


def select(args):
    table = c.stage_table()
    out = [s.lower() for s in args.trainers] or [s for s in table if not c.is_unused(s)]
    for s in out:
        if s not in table:
            sys.exit(f'unknown trainer: {s}')
    if args.area:
        names = [a['name'].lower() for a in c.areas()['areas']]
        if args.area.lower() not in names:
            sys.exit('unknown area. Areas: ' + ', '.join(a['name'] for a in c.areas()['areas']))
        out = [s for s in out if table[s][0] == names.index(args.area.lower())]
    if args.stage is not None:
        out = [s for s in out if table[s][1] == args.stage]
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('trainers', nargs='*')
    ap.add_argument('--area')
    ap.add_argument('--stage', type=int, choices=range(12), help='badges owned; 9 after the first Cynthia win, 10 after Charon is arrested, 11 after all Gym Leader rematches')
    ap.add_argument('--warnings', action='store_true', help='also show where the plan is not met yet')
    args = ap.parse_args()

    chosen = select(args)
    bad = total = 0
    for stem in chosen:
        errors, warnings = check(stem)
        total += len(errors)
        bad += bool(errors)
        if errors or (args.warnings and warnings):
            print(stem)
            for e in errors:
                print('  ERROR', e)
            if args.warnings:
                for w in warnings:
                    print('  warn ', w)
    print(f'{len(chosen)} trainers checked: {total} errors in {bad} trainers')
    sys.exit(1 if total else 0)


if __name__ == '__main__':
    main()
