import json,collections
R=json.load(open('build/balance.json'))
def tier(b): return 'A (≥535)' if b>=535 else 'B (490–534)' if b>=490 else 'C (440–489)' if b>=440 else 'D (<440)'
o=["# Balance pass: fully-evolved non-legendary Pokémon","",
"Scope: species with no further evolution, excluding legendaries/mythicals (229 total). Buffs only, no nerfs.","",
"Classification rules:","- **Offense**: Physical = Atk ≥ 90, Special = SpA ≥ 90, Mixed = both, Weak = neither",
"- **Speed**: Fast = Spe ≥ 85","- **Bulk**: Physical = HP+Def > 150, Special = HP+SpD > 150, Mixed = both, Frail = neither",
"- **eBST** = BST + ability value (best of its abilities). Stat-multiplying abilities are converted to base-stat equivalents at Lv100 with 31 IV / 252 EV (stat = 2B+99, so a ×m boost is worth B′ = m·B + 49.5·(m−1)). They count only on the attacking stat the Pokémon actually uses, except Truant, which halves both. Utility abilities get small flat values (Intimidate +15, Levitate +10, etc.).",
"- **Weather**: Torkoal and Ninetales can have Drought, Politoed and Pelipper can have Drizzle (one of two ability slots). Setters are valued as 1.5× on their attacking stat (permanent weather-boosted STAB) plus +25 team utility. Swift Swim and Chlorophyll count as 1.5× speed (2× in weather, discounted because it needs a setter on the team); Solar Power 1.35×; Rain Dish, Hydration and Dry Skin +10; Flower Gift +20; Forecast +15.","- **Tier** (eBST): A ≥ 535, B 490–534, C 440–489, D < 440","",
"Dual types are listed under both types. ⚑ = special case (Shedinja, Smeargle, Ditto, Wobbuffet, Unown), judged by hand rather than by eBST.",""]
c=collections.Counter(tier(r['ebst']) for r in R)
o+=["## Tier counts",""]+[f"- {k}: {c[k]}" for k in sorted(c)]+[""]
o+=["## Buff candidates (eBST < 490), lowest first","","| eBST | BST | Ability adj | Pokémon | Type | Offense | Fast | Bulk | Abilities |","|---|---|---|---|---|---|---|---|---|---|---|"]
for r in sorted(R,key=lambda r:r['ebst']):
    if r['ebst']<490:o.append(f"| {r['ebst']} | {r['bst']} | {r['adj']:+} {r['adj_src']} | {r['name']}{' ⚑' if r['special_case'] else ''} | {'/'.join(r['types'])} | {r['role']} | {'Y' if r['fast'] else ''} | {r['bulk']} | {', '.join(r['abil'])} |")
o+=["","## By type",""]
types=sorted({t for r in R for t in r['types']})
for t in types:
    g=sorted([r for r in R if t in r['types']],key=lambda r:-r['ebst'])
    o+=[f"### {t} ({len(g)})","","| eBST | BST | Adj | Pokémon | Types | HP/Atk/Def/SpA/SpD/Spe | Offense | Fast | Bulk | Tier | Abilities |","|---|---|---|---|---|---|---|---|---|---|---|"]
    for r in g:o.append(f"| {r['ebst']} | {r['bst']} | {r['adj']:+} | {r['name']}{' ⚑' if r['special_case'] else ''} | {'/'.join(r['types'])} | {r['hp']}/{r['attack']}/{r['defense']}/{r['special_attack']}/{r['special_defense']}/{r['speed']} | {r['role']} | {'Y' if r['fast'] else ''} | {r['bulk']} | {tier(r['ebst'])[0]} | {', '.join(r['abil'])} |")
    o.append("")
open('docs/balance_pass.md','w').write('\n'.join(o))
print(c)
for t in types:
    g=[r for r in R if t in r['types']];print(t,len(g),round(sum(r['ebst'] for r in g)/len(g)),sum(r['ebst']<490 for r in g))
