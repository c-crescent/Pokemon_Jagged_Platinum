#!/usr/bin/env python3
"""List how many trainers use each non-legendary Pokemon (design rule 11: at least 1, ideally 2).

  coverage.py                 Pokemon nobody uses, then those only one trainer uses
  coverage.py cranidos onix   who uses these

A trainer's rematches, and a rival's three starter versions, count as one trainer.
Each evolution stage counts separately.
"""
import argparse
import collections
import re
import sys

import common as c

LEGENDARY = {'SPECIES_' + s for s in '''
ARTICUNO ZAPDOS MOLTRES MEWTWO MEW RAIKOU ENTEI SUICUNE LUGIA HO_OH CELEBI
REGIROCK REGICE REGISTEEL LATIAS LATIOS KYOGRE GROUDON RAYQUAZA JIRACHI DEOXYS
UXIE MESPRIT AZELF DIALGA PALKIA HEATRAN REGIGIGAS GIRATINA CRESSELIA PHIONE MANAPHY DARKRAI SHAYMIN ARCEUS
'''.split()}
NOT_POKEMON = {'SPECIES_NONE', 'SPECIES_EGG', 'SPECIES_BAD_EGG'}


def base_trainer(stem):
    stem = c.rematches().get(stem, (stem,))[0]
    stem = re.sub(r'_(piplup|turtwig|chimchar)$', '', stem)
    return re.sub(r'_rematch(_\d+)?$', '', stem)


def users():
    out = collections.defaultdict(set)
    for stem, data in c.trainers().items():
        if not c.is_unused(stem):
            for mon in data['party']:
                out[mon['species']].add(base_trainer(stem))
    return out


def wanted():
    out = []
    for const in c.enum('species'):
        if const in LEGENDARY or const in NOT_POKEMON:
            continue
        try:
            c.species(const)
        except FileNotFoundError:
            continue
        out.append(const)
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('species', nargs='*')
    args = ap.parse_args()
    used, want = users(), wanted()
    if args.species:
        for name in args.species:
            const = 'SPECIES_' + name.upper().replace('-', '_')
            if const not in c.index('species'):
                sys.exit(f'unknown species: {name}')
            print(f'{c.pretty(const)}: {", ".join(sorted(used[const])) or "nobody"}')
        return
    for n, title in ((0, 'Used by nobody'), (1, 'Used by one trainer')):
        names = [c.pretty(s) for s in want if len(used[s]) == n]
        print(f'{title} ({len(names)}): {", ".join(names)}\n')
    print(f'{sum(bool(used[s]) for s in want)} of {len(want)} are used at least once, '
          f'{sum(len(used[s]) > 1 for s in want)} at least twice')


if __name__ == '__main__':
    main()
