import json
R=json.load(open('build/balance.json'))
K={'atk':'attack','spa':'special_attack','def':'defense','spd':'special_defense','spe':'speed'}
# Stat multipliers converted to base-stat equivalents at Lv100, 31 IV, 252 EV:
# stat = 2B+99, so m*stat = 2B'+99  =>  B' = m*B + 49.5*(m-1)
MULT={'Huge Power':[('atk',2)],'Pure Power':[('atk',2)],'Truant':[('atk',.5),('spa',.5)],
'Hustle':[('atk',1.3)],'Guts':[('atk',1.25)],'Toxic Boost':[('atk',1.5)],'Adaptability':[('atk',1.2),('spa',1.2)],
'Technician':[('atk',1.15),('spa',1.15)],'Solar Power':[('spa',1.35)],'Flower Gift':[('atk',1.35),('spa',1.35)],'Drought':[('atk',1.5),('spa',1.5)],'Drizzle':[('atk',1.5),('spa',1.5)],'Speed Boost':[('spe',1.25)],
'Swift Swim':[('spe',1.5)],'Chlorophyll':[('spe',1.5)],'Unburden':[('spe',1.15)],'Quick Feet':[('spe',1.1)],
'Marvel Scale':[('def',1.2)],'Iron Fist':[('atk',1.1)],'Reckless':[('atk',1.1)],'Skill Link':[('atk',1.15)],
'Normalize':[('atk',1.5),('spa',1.5)],'Tinted Lens':[('atk',1.1),('spa',1.1)],
'Sheer Force':[('atk',1.2),('spa',1.2)],'Analytic':[('atk',1.1),('spa',1.1)],'Sand Force':[('atk',1.1)],'Sand Rush':[('spe',1.5)],
'Moxie':[('atk',1.2)]}
FLAT={'Rain Dish':10,'Hydration':10,'Forecast':15,'Leaf Guard':5,'Simple':20,'Poison Heal':20,'Shadow Tag':20,'Magic Guard':15,'Intimidate':15,'Arena Trap':15,
'Levitate':10,'Serene Grace':10,'Thick Fat':10,'Filter':10,'Solid Rock':10,'Download':10,'Trace':10,
'Sand Stream':10,'Snow Warning':10,'Unaware':10,'Sturdy':15,'Volt Absorb':5,'Water Absorb':5,'Flash Fire':5,
'Motor Drive':5,'Storm Drain':5,'Lightning Rod':5,'Natural Cure':5,'Mold Breaker':5,'Scrappy':5,'Dry Skin':10,
'Color Change':20,'Heatproof':5,'Shed Skin':5,'No Guard':5,'Super Luck':5,'Stench':5,'Refrigerate':10,'Sniper':5,
'Multiscale':20,'Infiltrator':5,'Overcoat':2,'Magic Bounce':15,'Prankster':15,'Regenerator':15,'Contrary':15,'Imposter':20,'Defiant':10,'Competitive':10,'Harvest':10,
'Sap Sipper':5,'Cursed Body':5,'Poison Touch':5,'Pickpocket':5,'Weak Armor':5,'Rattled':5,'Healer':2,'Unnerve':2,'Stall':-10,'Klutz':-15}
SETTER=25  # team-wide value of permanent weather, on top of the setter's own 1.5x STAB
PLANNED={}  # abilities decided but not yet in the data: {'Name':'Ability'}
def val(a,r):
    a=a.replace(' (planned)','')
    if a in MULT:
        best='atk' if r['attack']>=r['special_attack'] else 'spa'
        ms=MULT[a]
        if a!='Truant':
            if len(ms)==2: ms=[(best,ms[0][1])]          # boosts both: count only the stat it attacks with
            elif ms[0][0] in('atk','spa') and ms[0][0]!=best: return 0  # boost to an attack stat it doesn't use
        return (SETTER if a in('Drought','Drizzle') else 0)-(25 if a=='Normalize' else 0)+round(sum(m*r[K[s]]+49.5*(m-1)-r[K[s]] for s,m in ms))
    return FLAT.get(a,0)
for r in R:
    if r['name'] in PLANNED and PLANNED[r['name']] not in r['abil']: r['abil']=[PLANNED[r['name']]+' (planned)']+r['abil']
    v=[(val(a,r),a) for a in r['abil']]
    r['adj'],r['adj_src']=max(v) if v else (0,'')
    r['ebst']=r['bst']+r['adj']
    if r['adj_src'] in('Huge Power','Pure Power'):
        r['role']='Physical (via ability)' if r['special_attack']<90 else 'Mixed (via ability)'
    if r['adj_src']=='Truant': r['role']+=' (halved by Truant)'
    r['special_case']=r['name'] in('Shedinja','Smeargle','Ditto','Wobbuffet','Unown')
json.dump(R,open('build/balance.json','w'))
for r in sorted(R,key=lambda r:-abs(r['adj']))[:30]:print(r['adj'],r['adj_src'],r['name'],r['bst'],'->',r['ebst'])
