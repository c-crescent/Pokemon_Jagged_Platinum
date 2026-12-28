#!/usr/bin/env python3
"""Compare our trainers with Renegade Platinum's, area by area in story order.

  compare.py                         writes docs/reference/trainer_compare.md (git-ignored)
  compare.py --area "Oreburgh Gym"   prints one area, with full sets
  compare.py --list                  prints the areas, their stage and level cap

Needs the reference docs: tools/balance/fetch_references.sh
"""
import argparse
import difflib
import os
import re
import sys

import common as c

OUT = 'docs/reference/trainer_compare.md'
SET = re.compile(r'^(.+?) \(Lv\. ?(\d+)[^)]*\)')
ROW = re.compile(r'^(\S.*?)\s{2,}(\S.*Lv\. ?\d+.*)$')


def parse_rp():
    """area -> {'first': [(name, party)], 'rematch': [...], 'sets': [(name, [lines])]}"""
    if not os.path.isfile(c.path(c.RP_DOC)):
        sys.exit(f'{c.RP_DOC} is missing. Run tools/balance/fetch_references.sh from the repo root.')
    lines = [l.rstrip() for l in c.read(c.RP_DOC).splitlines()]
    out, area, kind = {}, None, 'first'
    for i, l in enumerate(lines):
        if i + 1 < len(lines) and lines[i + 1] == '---':
            area = out.setdefault(l, {'first': [], 'rematch': [], 'sets': []})
            kind = 'first'
        elif area is None or not l or l == '---':
            continue
        elif l == 'Rematches':
            kind = 'rematch'
        elif SET.match(l):
            if area['sets']:
                area['sets'][-1][1].append(re.sub(r'\s*/\s*', ' / ', re.sub(r'\s{2,}', ' ', l)))
        elif ROW.match(l):
            name, party = ROW.match(l).groups()
            area[kind].append((name, re.sub(r' Lv\. ?', ' ', party)))
        else:
            area['sets'].append((l, []))
    return out


def rp_key(name):
    name = re.sub(r'\(.*?\)', '', name)
    return c.norm(name.replace('PKMN Trainer', '').replace('PKMN', ''))


def our_key(stem):
    return c.norm(re.sub(r'_(rematch(_\d+)?|\d+)$', '', stem))


STARTERS = [('turtwig', 'grotle', 'torterra'), ('chimchar', 'monferno', 'infernape'), ('piplup', 'prinplup', 'empoleon')]


def starter(text):
    """Which starter line a team includes, to tell the versions of a rival's team apart."""
    return next((i for i, names in enumerate(STARTERS) if any(n in text.lower() for n in names)), None)


def find(stem, rows, used):
    """Index of the RP row for the same trainer: by class and name, then name, then a near-identical spelling."""
    key = our_key(stem)
    name = c.norm(c.trainers()[stem]['name'])
    open_rows = [i for i in range(len(rows)) if i not in used]
    for who, rp_name in (('rival', 'barry'), ('dawn', 'dawn'), ('lucas', 'lucas')):
        if stem.startswith(who + '_'):
            mine = starter(party_text(stem))
            return next((i for i in open_rows if rp_key(rows[i][0]) == rp_name and starter(rows[i][1]) == mine), None)
    for test in (
        lambda k: k == key,
        lambda k: len(k) > 4 and key.startswith(k),
        lambda k: len(name) > 2 and k.endswith(name),
        lambda k: difflib.SequenceMatcher(None, k, key).ratio() > 0.88,
    ):
        for i in open_rows:
            if test(rp_key(rows[i][0])):
                return i
    return None


def party_text(stem):
    return ', '.join(f"{c.pretty(m['species'])} {m['level']}" for m in c.trainers()[stem]['party'])


def our_sets(stem):
    data = c.trainers()[stem]
    for m in data['party']:
        ability = c.species(m['species'])['abilities'][bool(m.get('second_ability'))]
        nature = c.nature_of(stem, data['class'], m['species'], m['level'], m['iv_scale'])
        moves = ', '.join(map(c.pretty, m['moves'])) if m.get('moves') else 'level-up moves'
        yield (f"{c.pretty(m['species'])} (Lv. {m['level']}, IV {c.scale_to_iv(m['iv_scale'])}) @ "
               f"{c.pretty(m.get('item'))} / {c.pretty(nature)} / {c.pretty(ability)} / {moves}")


def area_report(i, rp, sets):
    area = c.areas()['areas'][i]
    table = c.stage_table()
    cap = c.caps()[area['stage']]
    out = [f"## {area['name']} (stage {area['stage']}, cap {cap})", '']
    ours = [s for s in table if table[s][0] == i and not c.is_unused(s)]
    for title, kind, group in (
        ('First battles', 'first', [s for s in ours if s not in c.rematches()]),
        ('Rematches', 'rematch', [s for s in ours if s in c.rematches()]),
    ):
        rows = [r for name in area['rp'] for r in rp[name][kind]]
        if not group and not rows:
            continue
        out += [f'### {title}', '', '| Trainer | Ours | Renegade Platinum |', '|---|---|---|']
        used = set()
        for s in sorted(group, key=lambda s: (c.trainers()[s]['party'][-1]['level'], s)):
            j = find(s, rows, used)
            if j is not None:
                used.add(j)
            note = f' (stage {table[s][1]})' if table[s][1] != area['stage'] else ''
            out.append(f"| {s}{note} | {party_text(s)} | {rows[j][1] if j is not None else '-'} |")
        out += [f'| *{r[0]}* | - | {r[1]} |' for j, r in enumerate(rows) if j not in used]
        out.append('')
    if sets:
        out += ['### Our sets', '']
        for s in ours:
            if s not in c.rematches():
                out += [f'**{s}**', ''] + [f'- {x}' for x in our_sets(s)] + ['']
        blocks = [b for name in area['rp'] for b in rp[name]['sets'] if b[1]]
        if blocks:
            out += ['### Renegade Platinum sets', '']
            for name, lines in blocks:
                out += [f'**{name}**', ''] + [f'- {x}' for x in lines] + ['']
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--area')
    ap.add_argument('--list', action='store_true')
    args = ap.parse_args()

    areas = c.areas()['areas']
    if args.list:
        for a in areas:
            print(f"{a['stage']}  cap {c.caps()[a['stage']]:2}  {a['name']}")
        return
    rp = parse_rp()
    for a in areas:
        for name in a['rp']:
            if name not in rp:
                sys.exit(f"{a['name']}: no Renegade Platinum area called {name}")
    if args.area:
        for i, a in enumerate(areas):
            if a['name'].lower() == args.area.lower():
                print('\n'.join(area_report(i, rp, True)))
                return
        sys.exit('unknown area; see --list')
    out = ['# Our trainers and Renegade Platinum\'s', '', 'Generated by tools/trainers/compare.py. Numbers are levels.', '']
    for i in range(len(areas)):
        out += area_report(i, rp, False)
    with open(c.path(OUT), 'w', encoding='utf-8') as f:
        f.write('\n'.join(out))
    print('wrote', OUT)


if __name__ == '__main__':
    main()
