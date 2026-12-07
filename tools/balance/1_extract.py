import json,os,collections
LEG=set("articuno zapdos moltres mewtwo mew raikou entei suicune lugia ho_oh celebi regirock regice registeel latias latios kyogre groudon rayquaza jirachi deoxys uxie mesprit azelf dialga palkia heatran regigigas giratina cresselia phione manaphy darkrai shaymin arceus".split())
rows=[]
for n in sorted(os.listdir('res/pokemon')):
    p=f"res/pokemon/{n}/data.json"
    if not os.path.isfile(p) or n in LEG: continue
    d=json.load(open(p))
    if d.get('evolutions'): continue
    s=d['base_stats']
    if sum(s.values())==0 or n in('egg','bad_egg','none'): continue
    t=[x[5:].title() for x in dict.fromkeys(d['types'])]
    a=[x[8:].replace('_',' ').title() for x in dict.fromkeys(d['abilities']) if x!='ABILITY_NONE']
    bst=sum(s.values())
    pa,sa=s['attack']>=90,s['special_attack']>=90
    role='Mixed' if pa and sa else 'Physical' if pa else 'Special' if sa else 'Weak offense'
    pb,sb=s['hp']+s['defense']>150,s['hp']+s['special_defense']>150
    bulk='Mixed' if pb and sb else 'Physical' if pb else 'Special' if sb else 'Frail'
    rows.append(dict(name=n.replace('_',' ').title(),types=t,abil=a,bst=bst,role=role,fast=s['speed']>=85,bulk=bulk,**s))
json.dump(rows,open('build/balance.json','w'))
print(len(rows))
import statistics as st
b=[r['bst'] for r in rows];print(min(b),st.median(b),max(b))
for k in ['role','bulk','fast']:print(k,collections.Counter(r[k] for r in rows))
for r in sorted(rows,key=lambda r:r['bst'])[:40]:print(r['bst'],r['name'],r['types'],r['role'],r['fast'],r['bulk'],r['abil'])
