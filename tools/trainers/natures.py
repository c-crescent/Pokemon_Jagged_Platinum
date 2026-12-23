#!/usr/bin/env python3
"""Show which natures a trainer's Pokemon can get by changing iv_scale.

A trainer Pokemon's nature follows from trainer ID, class, species, level and iv_scale, so
changing any of them rerolls it. Set natures last.

  natures.py leader_roark                       every nature reachable with IVs of 28 or more
  natures.py leader_roark --min-iv 24           allow lower IVs
  natures.py leader_roark --want 3=jolly,adamant   only slot 3, only these natures
"""
import argparse
import sys

import common as c

STATS = ['Atk', 'Def', 'Spe', 'SpA', 'SpD']


def effect(nature):
    up, down = divmod(c.index('natures')[nature], 5)
    return 'neutral' if up == down else f'+{STATS[up]} -{STATS[down]}'


def reachable(stem, trainer_class, mon, min_iv):
    """nature -> highest iv_scale that gives it"""
    out = {}
    for scale in range(255, -1, -1):
        if c.scale_to_iv(scale) < min_iv:
            break
        nature = c.nature_of(stem, trainer_class, mon['species'], mon['level'], scale)
        out.setdefault(nature, scale)
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('trainer')
    ap.add_argument('--min-iv', type=int, default=28)
    ap.add_argument('--want', action='append', default=[], metavar='SLOT=NATURE,...')
    args = ap.parse_args()

    stem = args.trainer.lower()
    data = c.trainers().get(stem)
    if data is None:
        sys.exit(f'unknown trainer: {stem}')

    want = {}
    for w in args.want:
        slot, _, names = w.partition('=')
        want[int(slot)] = ['NATURE_' + n.strip().upper() for n in names.split(',')]
        for n in want[int(slot)]:
            if n not in c.index('natures'):
                sys.exit(f'unknown nature: {n}')

    for i, mon in enumerate(data['party'], 1):
        if want and i not in want:
            continue
        now = c.nature_of(stem, data['class'], mon['species'], mon['level'], mon['iv_scale'])
        print(f"{i}. {c.pretty(mon['species'])} Lv{mon['level']}: now {c.pretty(now)} ({effect(now)}), "
              f"iv_scale {mon['iv_scale']} = IV {c.scale_to_iv(mon['iv_scale'])}")
        found = reachable(stem, data['class'], mon, args.min_iv)
        for nature in want.get(i) or sorted(found, key=lambda n: -found[n]):
            if nature in found:
                s = found[nature]
                print(f'     {c.pretty(nature):8} {effect(nature):10} iv_scale {s:3} (IV {c.scale_to_iv(s)})')
            else:
                print(f'     {c.pretty(nature):8} {effect(nature):10} not reachable with IV >= {args.min_iv}')


if __name__ == '__main__':
    main()
