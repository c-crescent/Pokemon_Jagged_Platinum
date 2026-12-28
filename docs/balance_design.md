# Pokémon balance pass: rules and decisions

Goal: bring the power of fully-evolved, non-legendary Pokémon closer together. Read this before
changing any base stats or abilities. The current ranking is in `docs/balance_pass.md`, which is generated.

## Status

- 95 Pokémon changed, all on `main`. **Nothing has been tested in a battle or in game.**
- The cutoff was an eBST of **490**. Every group and special case is done.
- **Skipped by the user:** Ledian, Quagsire, Rotom, Skarmory, Gastrodon, Clefable, Wobbuffet.

## Rules

- **Buffs only. Never nerf.** No base stat or ability may get worse. That includes Pokémon already
  at the top, like Slaking and the pseudo-legendaries. Only the user can make an exception (so far:
  Camerupt's Speed, lowered for Trick Room); never propose one.
- **Scope:** final evolutions only (species with no `evolutions` in `res/pokemon/<name>/data.json`),
  excluding legendaries and mythicals (`LEG` in `tools/balance/1_extract.py`). That is 229 species.
- **No hidden traits.** Never give a species an effect the player can't see, such as a code check
  keyed to it. Use stats, types, abilities and moves. Reworking a named ability is fine if its description is updated.
- **Don't put moves at level 1 only.** A level 1 move never comes up during a playthrough. Give new
  moves a real level. To free one of the 20 learnset slots, drop the level 1 copy of a repeated move, not the leveled one.
- **Keep a move listed at the evolution level.** A move at the level a Pokémon evolves at (for
  example Beedrill's Fury Attack at 10) is what it learns on evolving. It isn't a duplicate, so
  don't remove it.
- **Always fill the second Ability slot** when a Pokémon officially has one from our pool, even if it is weaker than the first (user's rule).
- **Judge strength by eBST, not raw BST.** Abilities are part of a Pokémon's power.
- Buffs should reinforce the Pokémon's existing role. For example, push a weak attacker's main
  attacking stat past 90, or add speed or bulk. Keep each to roughly +60–80 BST, so nothing jumps more than one tier at once.
- Starters and pseudo-legendaries should stay on top. Gimmick Pokémon like Delibird, Luvdisc, Unown and Spinda should get a
  role, not a full climb to the cutoff.
- The user likes ideas from Megas and later forms, new type combinations, and niches for double battles (they are adding more of
  them), and dislikes two Pokémon filling the same role (Fearow was reworked to differ from Dodrio).

## How to work with the user

1. **One Pokémon at a time**, never in bulk or by formula (a natural pair together only if the user asks).
2. Gather its data, what the hack already changed (Chatter is already 200 power), and Renegade Platinum's and Platinum Kaizo's changes.
3. Say what it lacks: stats, ability, movepool (level-up, TM, tutor, egg) and typing. Then give a short table of options
   (stat buffs, ability changes or learnset additions) with a recommendation.
4. **Edit nothing until the user clearly confirms** ("do B", "apply"). A tweak such as "make the stats
   higher" means revise the plan and ask again.
5. Apply, add a line to the decisions log, regenerate the report, run `make`.
6. Commit only when asked. "Next" means plan the next Pokémon.

## Classification (from the user's spec)

- **Attacker:** Physical if Atk ≥ 90, Special if SpA ≥ 90, Mixed if both; otherwise weak offense.
  Huge Power and Pure Power users count as physical attackers.
- **Speed:** fast if Spe ≥ 85.
- **Bulk:** Physical if HP+Def > 150, Special if HP+SpD > 150, Mixed if both; otherwise frail.
- Group by type. A dual-type Pokémon belongs to both of its types.

## Ability valuation (eBST = BST + value of the Pokémon's best ability)

- **Stat multipliers** are converted to equivalent base stats at Lv100 with 31 IV and 252 EV.
  A stat there is 2B+99, so a ×m multiplier is worth B′ = m·B + 49.5·(m−1). EVs and IVs get
  multiplied too, so Huge Power is worth more than a doubled base stat (Azumarill's Atk 50 is
  worth about 150).
- A multiplier counts only on the attacking stat the Pokémon actually uses. Hustle on Togekiss
  is worth 0.
- **Truant is seriously detrimental:** it halves both attacking stats, so Slaking's BST of 670
  becomes an eBST of 493.
- **Normalize (changed in this hack):** all moves become Normal and get 1.5× power
  (`battle_lib.c`, power calculation). It's valued as 1.5× on the best attacking stat, minus 25
  for losing type coverage.
- Utility abilities get small flat values: Intimidate +15, Levitate +10, Shadow Tag +20,
  Normalize −10, Klutz −15, and so on. All values are in `tools/balance/2_ability_adjust.py`.

## Weather

- **Automatic weather setters:** Drought on Torkoal and Ninetales, Drizzle on Politoed and Pelipper, and Snow Warning on Froslass
  and Jynx, alongside Abomasnow, which always had it. All are in slot 1. Slot 2 of the sun and rain setters keeps White Smoke,
  Flash Fire, Water Absorb and Keen Eye respectively. Politoed lost Damp, since a species only has two slots.
- **Setters get a huge bonus.** Each is valued at 1.5× on its attacking stat (permanent
  weather-boosted STAB), plus +25 for the team.
- Swift Swim and Chlorophyll count as 1.5× speed. The real effect is 2× in weather, discounted
  because it needs a setter on the team.
- Solar Power and Flower Gift count as 1.35×. Rain Dish, Hydration and Dry Skin are +10 each, and Forecast +15.
- Fire and Water attackers with no weather ability get no credit for a teammate's weather.

## Tools and reference hacks

```
tools/balance/fetch_references.sh      # rebuilds docs/reference/ (git-ignored)
python3 tools/balance/1_extract.py && python3 tools/balance/2_ability_adjust.py && python3 tools/balance/3_report.py
make                                   # not bare ninja, which fails on the NitroSDK PCH
                                       # after adding a constant, the AI script can assemble too early: run make again
```

Run these from the repo root. The second line rewrites `docs/balance_pass.md`. If the hack changes how an ability works,
update its value in `2_ability_adjust.py`.

- **Renegade Platinum** (Drayano): `docs/reference/renegade_platinum/Pokemon_Changes.txt` (headed `NNN - Name`) has stats,
  abilities, types and full level-up/TM changes per species. Also Move, Type and Evolution changes.
- **Platinum Kaizo** (SinisterHoodedFigure): `docs/reference/platinum_kaizo/*.tsv` has the Pokédex
  (stats, types, abilities, catch rate), move changes and evolution changes. Learnsets are only at
  `romhackguides.com/hacks/platinum-kaizo/pokemon/<name>/`.
- Later-generation evolutions and forms (Sirfetch'd, Iron Bundle and so on) are also valid inspiration.
- Several moves differ from vanilla (power, replaced moves), so read `res/moves/<move>/data.json`
  rather than relying on memory. There is no Fairy type.
- **Report limits:** eBST ignores typing, moves, Plus/Minus and held items, and overrates Luvdisc
  (Swift Swim on a wall). It reads only Wormadam's Plant form.

## Open items

- **Thick Club:** sold at the Pastoria Mart for 1000. Marowak's stats assume it.
- **Sableye:** Magic Bounce or Magic Guard was left open. The [ability patch](ability_patch_plan.md) proposes Prankster.

## Needs testing in battle

The decisions log says what each change does. Test all of them: Color Change, Plus/Minus, Normalize, Flower Gift, Tail Glow, Attack
Order, Defend Order, Growth, Toxic Boost, Extreme Speed, Sturdy and the retyped Pokémon (effectiveness and the summary screen). Also check:

- **Color Change:** switching resets the type; try Hidden Power, Sleep Talk, Snatch and Magic Coat.
- **Flower Gift:** Solar Beam and Weather Ball damage, and the Sunshine form change.
- **Defend Order and Growth in sun:** they say "sharply rose" for each stat and stop at +6.
- **Toxic Boost:** try Toxic Orb; check the name and description on the summary screen and the in-battle party screen.

- **Drought/Drizzle:** Ninetales, Torkoal, Politoed and Pelipper start permanent sun or rain on switching in.
- **Light Ball:** doubles move power for Pikachu and Raichu, physical and special.
- **Stench:** 10% flinch on damaging moves; never stacks with a flinching move or King's Rock.
- **Refrigerate:** Return, Body Slam and Explosion hit as Ice moves (STAB, effectiveness, Yache Berry); Hidden Power and Weather
  Ball keep their own type.
- **Lightning Rod:** an Electric move on a Ground-type holder raises its Sp. Atk, with no "doesn't affect" message.

## Adding a new ability (as done for Toxic Boost)

- Append it to `generated/abilities.txt`, and add its text to `res/text/ability_names.json` and `ability_descriptions.json`.
- Do **not** add it to `ability_names_uppercase.json`: that bank only feeds Easy Chat, and a new entry would renumber every
  later chat word.
- Add the effect in `src/battle/`, check whether the trainer AI (`trainer_ai/script.s`) should know about it, and give it a
  value in `tools/balance/2_ability_adjust.py`.

## Decisions log

- **Delibird** (Iron Bundle-inspired): stats 45/55/45/65/45/75 → 45/55/45/**105**/45/**110**
  (BST 330 → 405). Type Ice/Flying → **Ice/Water**. Added Brine (TM55), Surf (HM03) and Waterfall (HM07)
  so TMs cover Water STAB. The level-up learnset stays as it is (user: TM coverage is enough).
  Ability is unchanged (Vital Spirit/Hustle).
- **Unown** (after Platinum Kaizo): SpA 72 → **144** (doubled; BST 336 → 408). Abilities
  Levitate/None → **Levitate/Wonder Guard**. The user wants the ability to stay a random roll, so
  Wonder Guard is not guaranteed. The learnset stays Hidden Power only.
- **Farfetch'd** (after Sirfetch'd): 52/65/55/58/62/60 → **62/120/85**/58/**72/65** (BST 352 → 462).
  Normal/Flying → **Fighting/Flying**. Keen Eye → **Super Luck** (Inner Focus kept). Level-up adds
  Rock Smash and Detect (Lv1), Leaf Blade (29), Brave Bird (41) and Close Combat (49). Feint was
  dropped to stay within the 20-entry level-up limit (`MAX_LEARNSET_ENTRIES`). TMs add Bulk Up
  (TM08) and Brick Break (TM31).
- **Spinda** (hybrid of Renegade Platinum and our own pass): 75 in every stat (BST 360 → 450).
  Tangled Feet → **Iron Fist** (Own Tempo kept). Level-up learnset follows Renegade's: adds Psycho
  Boost and Superpower (Lv1), Fake Out, Zen Headbutt, Wish, Trick Room and Hyper Voice. Every
  existing move is kept, most at earlier levels. Renegade's Disable was left out to stay at 20 entries.
- **Delcatty** (after Renegade Platinum): 70/65/65/55/55/70 → 70/**95**/65/**85**/55/**95** (BST 380 → 465).
  Adds Last Resort and Hyper Voice at Lv1 (19 entries). Abilities stay Cute Charm/Normalize.
- **Level 1 fix** (applies to the entries above and below): Farfetch'd now learns Rock Smash at 5 and
  Detect at 17; Spinda Psycho Boost at 55 and Superpower at 58; Delcatty Hyper Voice at 20 and Last
  Resort at 34; Ariados Scary Face at 5 and Constrict at 8 (level 1 copies removed).
- **Normalize** changed for every user: it now also gives moves 1.5× power (Struggle excluded),
  stacking with STAB. The description text is updated.
- **Sableye** (Mega Sableye-inspired): 50/75/75/65/65/50 → 50/**85/115/85/105**/50 (BST 380 → 490).
  Adds Nasty Plot (Lv45) and Recover (Lv47) by level-up and drops Foresight (20 entries). Abilities
  are unchanged (Keen Eye/Stall); Magic Bounce or Magic Guard is still open. Foul Play doesn't
  exist in this game.
- **Kricketune** (after Renegade Platinum, but keeping its SpA): 77/85/51/55/51/65 → **80/115/70**/55/**70**/65
  (BST 384 → 455). Swarm/None → Swarm/**Technician**. Night Slash moved from 42 to 25, and Knock
  Off added at 34 (15 entries).
- **Beautifly** (Renegade stats, Kaizo ability, extra Speed): 60/70/50/90/50/65 → 60/70/**60/125/60/90**
  (BST 385 → 465). Swarm/None → Swarm/**Tinted Lens**. Air Cutter (21)
  and Air Slash (36) added, Bug Buzz moved from 41 to 27, Fly (HM02) added.
- **Beedrill** (Mega Beedrill-inspired, built around the buffed Twineedle at 45×2): 65/80/40/45/80/75
  → 65/**120**/40/45/80/**115** (BST 385 → 465). Swarm/None → Swarm/**Technician**, which makes
  Twineedle its strongest move. X-Scissor added at 28, Poison Jab
  moved from 37 to 31 (16 entries). Megahorn deliberately left out so it doesn't outclass Twineedle.
- **Butterfree** (bulky status attacker, set apart from Beautifly): 60/45/50/80/80/70 →
  **75**/45/**65/100/100**/70 (BST 385 → 455). Air Slash added at 23, Bug Buzz moved from 40 to
  28, Captivate dropped from level-up (still TM78), Fly (HM02) added. 19 entries. Compound
  Eyes/None → Compound Eyes/**Tinted Lens**.
- **Corsola** (Renegade special-wall stats with Kaizo's Solid Rock): 55/55/85/65/85/35 →
  **65**/55/**115/90/115**/35 (BST 380 → 475). Hustle → **Solid Rock** (Natural Cure kept). Water Pulse
  added at 16, and Iron Defense and Amnesia at 28 (17 entries).
- **Dustox** (poison staller, set apart from Beautifly and Butterfree): 60/50/70/50/90/65 →
  **80**/50/**85/70/110**/65 (BST 385 → 460). Adds Poison Powder (13), Toxic Spikes (30), Sludge
  Bomb (36), Earth Power (33, user's choice over Lava Plume) and Fly (HM02); 20 entries. Abilities unchanged (Shield Dust/None) by user choice.
- **Ariados** (Renegade stats, keeping its SpA, with Kaizo's Intimidate): 70/90/70/60/60/40 →
  70/**110**/70/60/**70/80** (BST 390 → 460). Swarm → **Intimidate** (Insomnia kept). Swords Dance
  added at 22 (it had no evolution move). Poison Jab moved from 50 to 33. X-Scissor (36), Cross
  Poison (45) and Megahorn (55) added. Spinarak-only leftovers Scary Face (5) and Constrict (8)
  dropped; both are still learned at level 1. 19 entries.
- **Mawile** (Mega Mawile-inspired): 50/85/85/55/55/50 → 50/**95/115**/55/**85**/50 (BST 380 → 450).
  Steel → **Steel/Dark** (the only Steel/Dark Pokémon in the dex; Fighting hits it 4×). Fire, Ice
  and Thunder Fang added at 22. Iron Head moved from 56 to 25 and Crunch from 36 to 28. Swords
  Dance (34) and Metal Burst (43) added. 19 entries. Hyper Cutter → **Huge Power**
  (Intimidate kept; the roll is random).
- **Tail Glow** now raises SpA by **+3** (Gen 5+). Special-cased in `BtlCmd_ChangeStatStage`
  (`battle_script.c`) for the user's own Tail Glow. Description updated.
- **Volbeat** (dedicated Tail Glow Baton Passer; its own SpA is deliberately left at 47): 65/73/55/47/75/85
  → **80**/73/**75**/47/**85/100** (BST 400 → 460). Adds Encore (25), Thunder Wave (29), Substitute
  (33) and Baton Pass (45); 17 entries. Abilities unchanged (Illuminate/Swarm) by user choice.
- **Illumise** (Wish support, partner to Volbeat): 65/47/55/73/75/85 → **80**/47/**75**/73/**100/95**
  (BST 400 → 470). Adds Thunder Wave (19) and U-turn (31) by level-up (15 entries). Abilities
  unchanged (Oblivious/Tinted Lens).
- **Ledian**: left unchanged by user choice. Don't propose it again.
- **Luvdisc** (Alomomola-inspired healing wall): 43/30/55/40/65/97 → **125/65/80**/40/65/97
  (BST 330 → 472). Swift Swim/None → Swift Swim/**Hydration**. Adds Aqua Jet (9), Protect (17),
  Wish (27), Mirror Coat (46) and Healing Wish (51); Water Pulse moved from 31 to 14 (18 entries).
  Regenerator was left out because it doesn't exist in this game. The report's eBST overrates it,
  since Swift Swim adds little to a wall.
- **Plus and Minus** now **double** SpA (was 1.5x) while the partner ability is on the same side
  (`battle_lib.c`). Descriptions updated. The user is adding more double battles, so this niche is
  deliberate; Plusle and Minun were done together by user request. eBST gives no credit for it.
- **Plusle** (the pair's fast attacker): 60/50/40/85/75/95 → 60/50/**60/110/80/115** (BST 405 → 475).
  Adds Discharge (27) and Thunderbolt (34); Nasty Plot moved from 51 to 24 (18 entries).
- **Minun** (the pair's sturdy half): 60/40/50/75/85/95 → **75**/40/**70/90/105**/95
  (BST 405 → 475). Adds Wish (21) and Discharge (27) (18 entries).
- **Pachirisu** (doubles redirector, after the 2014 World Champion set): 60/45/70/45/90/95 →
  **80**/45/**90**/45/**105**/95 (BST 405 → 460). Run Away → **Volt Absorb** (Pickup kept). Adds Follow
  Me (17) and Thunder Wave (21); Super Fang moved from 33 to 25 (13 entries).
- **Magcargo** (after Renegade Platinum): 50/50/120/80/80/30 → **60**/50/**150/110/100**/30
  (BST 410 → 500, past the usual +60-80 by user choice). Magma Armor → **Solid Rock** (Flame Body
  kept). Adds Will-O-Wisp (15), Heat Wave (50), Memento (54) and Overheat (58); 20 entries.
- **Chatot**: Keen Eye → **Scrappy** (Tangled Feet kept). Stats and learnset unchanged by user
  choice, because the user's buffed Chatter (200 power) already gives it enough damage.
- **Furret** (Renegade stats, Kaizo ability and moves): 85/76/64/45/55/90 → **95/85/65**/45/55/**105**
  (BST 415 → 450). Run Away/Keen Eye → **Adaptability** only. Adds Dig (19), Knock Off
  (21), Body Slam (28), Thunder Wave (32), Night Slash (38) and Super Fang (42). The level 1 copies of
  Defense Curl and Quick Attack were dropped (20 entries).
- **Parasect** (bulky Spore attacker): 60/95/80/60/80/30 → **80/115/100**/60/**90**/30 (BST 405 → 475).
  X-Scissor moved from 55 to 24 (learned on evolving). Adds Knock Off (28) and Seed Bomb (33)
  (16 entries). Abilities unchanged (Effect Spore/Dry Skin).
- **Sudowoodo** (after Renegade Platinum): 70/100/115/30/65/30 → **90/115/125**/30/**75**/30
  (BST 410 → 465). Adds Rollout (24), Counter (33), Stone Edge (42) and Head Smash (48). The
  level 1 copies of Flail and Low Kick were dropped (20 entries). Type and abilities unchanged.
- **Dugtrio** (Renegade moves, Kaizo-style Attack): Atk 80 → **100** (BST 405 → 425). Level-up
  follows Renegade: adds Faint Attack (16), Rock Slide (29) and Memento (45), with Tri Attack at 26 and
  Night Slash at 37. Sand Tomb (26) and Mud-Slap (15) are kept, and Bulldoze doesn't exist here
  (19 entries). Abilities unchanged.
- **Linoone** (after Renegade Platinum): 78/70/61/50/61/100 → **85/85**/61/50/61/**110**
  (BST 420 → 452). Adds Take Down (27), Double-Edge (35), Super Fang (47) and Extreme Speed (51);
  Belly Drum moved from 53 to 39. Level 1 copies of Tail Whip and Headbutt dropped (20 entries).
  Abilities unchanged.
- **Extreme Speed** is now priority **+2** (was +1), for every user.
- **Mothim** (Volcarona-inspired Calm Mind sweeper, the only Bug/Fire Pokémon): 70/94/50/94/50/66 →
  **75**/94/**55/110/75/95** (BST 424 → 504). Bug/Flying → **Bug/Fire**. Swarm/None → Swarm/**Tinted
  Lens**. Level-up: Flame Wheel (20), Silver Wind moved to 24, Calm Mind (29), Lava Plume (34), Bug
  Buzz moved to 39, Heat Wave (45); 18 entries. TMs add Calm Mind (TM04), Flamethrower (TM35) and
  Fire Blast (TM38). Tail Glow was rejected by the user.
- **Wormadam** (each cloak gets a role; all three forms): Anticipation/None → Anticipation/**Filter**.
  - Plant, special: 60/59/85/79/105/36 → **80**/59/**95/105/115**/36 (BST 424 → 490). Razor Leaf
    moved to 20, adds Bug Buzz (29) and Energy Ball (35), Leaf Storm moved to 45.
  - Sandy, physical: 60/79/105/59/85/36 → **80/105/115**/59/**95**/36 (BST 424 → 490). Adds Dig (20),
    X-Scissor (29), Rock Slide (35) and Earthquake (45).
  - Trash, mixed tank: 60/69/95/69/95/36 → **80/85/105/85/105**/36 (BST 424 → 496). Mirror Shot moved
    to 20, adds Bug Buzz (29) and Flash Cannon (35), Iron Head moved to 41.
- **Dunsparce** (Serene Grace flinch attacker, stats between ours and Dudunsparce): 100/70/70/65/65/45 →
  **118/95/80/80/78/55** (BST 415 → 506). Adds Headbutt (17), Body Slam (24) and Air Slash (31)
  (17 entries). Abilities unchanged.
- **Wigglytuff** (special tank): 140/70/45/75/50/45 → 140/70/**65/100/75**/45 (BST 425 → 495). Cute
  Charm/None → Cute Charm/**Magic Guard**. Hyper Voice moved from 45 to 29, adds Wish (33)
  (17 entries).
- **Masquerain** (Renegade stats and type, keeping Atk/Def): 70/60/62/80/82/60 → 70/60/62/**110/100/100**
  (BST 414 → 502). Bug/Flying → **Bug/Water**. Silver Wind moved to 29, Air Slash to 33, Bug Buzz to 38,
  adds Hydro Pump (46) and Surf (HM03). Level 1 copy of Sweet Scent dropped (20 entries). Intimidate kept.
- **Bibarel** (Renegade Platinum with an earlier Curse): 79/85/60/55/60/71 → **94/100/65**/55/**65**/71
  (BST 410 → 450). Adds Aqua Jet (15), Crunch (22), Aqua Tail (26), Swords Dance (38, and TM75) and
  Double-Edge (50); Curse moved from 53 to 36 (19 entries). Abilities unchanged.
- **Marowak** (the only Ground/Ghost Pokémon): 60/80/110/50/80/45 → **75**/80/110/50/**90**/45
  (BST 425 → 450). Ground → **Ground/Ghost**. Bone Rush moved from 43 to 28; adds Shadow Sneak (25),
  Swords Dance (32), Shadow Claw (37) and Earthquake (45). Level 1 copy of Tail Whip dropped
  (20 entries). Abilities unchanged. Attack was left at 80 because the user treats **Thick Club** as
  common for balance and will add a guaranteed way to get one.
- **Castform** (after Renegade Platinum, keeping HP/Atk/Def): SpA 70 → **105**, Spe 70 → **95**
  (BST 420 → 480). Weather Ball moved from 30 to 25; adds Hydro Pump, Fire Blast and Blizzard (35)
  (11 entries). Forecast kept.
- **Chimecho** (scaled-down Mega Chimecho): 65/50/70/95/80/65 → **75**/50/**95/115/100**/65
  (BST 425 → 500). Psychic → **Psychic/Steel**. Extrasensory moved from 46 to 26; adds Flash Cannon
  (31, and TM91), Wish (36) and Hyper Voice (43) (18 entries). Levitate kept.
- **Mightyena** (pack hunter): 70/90/70/60/60/70 → **75/110/75**/60/**70/95** (BST 420 → 485). Adds
  Fire, Ice and Thunder Fang (23); Crunch moved from 51 to 28 and Sucker Punch from 60 to 38. Level 1
  copy of Bite dropped (20 entries). Abilities unchanged.
- **Quagsire**: left unchanged by user choice. Don't propose it again.
- **Color Change** now works like **Protean**: just before using a move, the user becomes that move's
  type (`BattleSystem_TryColorChange`). It no longer reacts to being hit. Covers Hidden Power, Weather
  Ball, Natural Gift and moves called by Sleep Talk, Metronome, Mirror Move and the like. Struggle and
  Curse's ??? type are ignored. Valued +20 in the report.
- **Kecleon**: 60/90/70/60/120/40 → **70/100/80**/60/120/**50** (BST 440 → 480). Adds Fake Out (25) and
  Recover (46); Shadow Claw moved to 31 and Sucker Punch to 37 (19 entries).
- **Fearow** (critical-hit hunter, set apart from Dodrio): 65/90/65/61/61/100 → **70/105/70**/61/**65/105**
  (BST 442 → 476). Keen Eye/None → **Super Luck/Sniper**. Adds Night Slash (20), Focus Energy (26),
  Slash (33) and Sky Attack (45); Drill Peck moved from 47 to 29 (18 entries).
- **Noctowl** (Renegade typing, plus sleep and setup): 100/50/50/76/96/70 → 100/50/50/**90/100**/70
  (BST 442 → 460; lowered from Renegade's 106/116 by user choice). Normal/Flying → **Psychic/Flying**. Keen Eye → **Tinted Lens** (Insomnia kept).
  Adds Psychic (34), Calm Mind (30, and TM04) and Dark Void (42). Level-up follows Renegade's order:
  Extrasensory 20, Psycho Shift 22, Air Slash 26, Reflect 30, Roost 46, Dream Eater 50. Level 1 copy
  of Hypnosis dropped (20 entries).
- **Raticate** (after Renegade Platinum, keeping SpA): 55/81/60/50/70/97 → 55/**97/70**/50/70/**113**
  (BST 413 → 455). Run Away → **Hustle** (Guts kept). Adds Counter (22), Flame Wheel (35), Reversal (43)
  and Last Resort (51). Level 1 copy of Quick Attack dropped (20 entries).
- **Lunatone and Solrock** (done together, aimed at double battles). The user rejected a hidden
  species-pair bonus: never add invisible species-keyed effects. Levitate kept.
  - Lunatone: 70/55/65/95/85/70 → **90**/55/**70/105/90**/70 (BST 440 → 480). Adds Helping Hand (15),
    Moonlight (27) and Earth Power (41); Psychic moved to 31 and Power Gem to 37.
  - Solrock: 70/95/85/55/65/70 → **90/105/90**/55/**70**/70 (BST 440 → 480). Rock Slide moved to 23;
    adds Helping Hand (15), Will-O-Wisp (27), Zen Headbutt (31), Morning Sun (37) and Earthquake (45).
- **Rotom**: left unchanged by user choice, since its form changes are its upgrade. Don't propose it again.
  The user later gave the forms their Gen 5 types: Heat Electric/Fire, Wash Electric/Water, Frost Electric/Ice, Fan
  Electric/Flying and Mow Electric/Grass. Base Rotom stays Electric/Ghost. Stats, moves and Levitate are unchanged.
- **Sandslash** (spiny bruiser): 75/100/110/45/55/65 → **85/110/115**/45/**65**/65 (BST 450 → 485).
  Sand Veil/None → Sand Veil/**Rough Skin**. Adds Dig (23), Night Slash (27), Swords Dance (34), Rock
  Slide (38) and Earthquake (44). Level 1 copy of Defense Curl dropped (20 entries).
- **Arbok** (bulky disruptor): 60/85/69/65/79/80 → **80/105/79**/65/79/**90** (BST 438 → 498).
  Abilities kept. Ice, Thunder and Fire Fang moved from 1 to 24; adds Poison Fang (26), Bulk Up (33)
  and Sucker Punch (38). Level 1 copies of Poison Sting and Bite and the level 1 Leer dropped
  (20 entries).
- **Banette** (after Mega Banette, without Prankster, which the user rejected): 64/115/65/83/63/65 →
  64/**145/75/93/73/75** (BST 455 → 525). Abilities kept. Adds Shadow Claw (37), Destiny Bond (43)
  and Gunk Shot (50). Level 1 copies of Screech, Night Shade and Curse dropped (17 entries).
- **Girafarig** (after Farigiraf, keeping its Speed): 70/80/65/90/65/85 → **105**/80/**70/115/70**/85
  (BST 455 → 525). Inner Focus/Early Bird → Inner Focus/**Scrappy**. Adds Hyper Voice (25) and Nasty
  Plot (35) (19 entries).
- **Jynx** (hail setter for double battles): 65/50/35/115/95/95 → **75**/50/**55/120**/95/**100**
  (BST 455 → 495). Oblivious/Forewarn → **Snow Warning**/None, so it is guaranteed. Blizzard moved
  from 55 to 33; adds Nasty Plot (41). Level 1 copies of Lovely Kiss and Powder Snow dropped
  (19 entries). Smoochum is unchanged.
- **Primeape** (after Annihilape, held to 490 by the user): 65/105/60/60/70/95 →
  **80/110/70**/60/**75**/95 (BST 455 → 490). Fighting → **Fighting/Ghost**. Abilities kept. Adds
  Shadow Claw (31), Bulk Up (38) and Drain Punch (44) (20 entries).
- **Persian** (after Alolan Persian, but keeping Normal): 65/70/60/65/65/115 →
  **70**/70/**65/100/70**/115 (BST 440 → 490). Normal → **Normal/Dark**. Abilities kept. Adds Swift
  (31), Hypnosis (36) and Dark Pulse (46). Level 1 copies of Bite and Fake Out dropped (20 entries).
- **Toxic Boost** (new ability, ID 124): **doubles** Attack while poisoned or badly poisoned (the
  official ability is 1.5x). It is deliberately left out of `ability_names_uppercase`, which only
  feeds Easy Chat; adding it there would renumber every later chat word. Valued as 1.5x Attack in the
  report, since it is conditional.
- **Zangoose** (after its later-gen Toxic Boost): 73/115/60/60/60/90 → **75**/115/**65**/60/**65/100**
  (BST 458 → 480). Immunity → **Toxic Boost**. Adds Facade (24) and Night Slash (29); Close Combat
  moved from 53 to 46 (16 entries).
- **Dodrio** (Reckless runner): 60/110/70/60/60/100 → **70/115**/70/60/**65/110** (BST 460 → 490).
  Run Away → **Reckless** (Early Bird kept). Adds Jump Kick (31, on evolving), Brave Bird (44), Swords
  Dance (50) and Hi Jump Kick (58); Drill Peck moved from 47 to 36 (20 entries).
- **Sharpedo**: Rough Skin/None → **Speed Boost**/Rough Skin. Adds Aqua Tail (36); the level 1 copy
  of Rage was dropped (20 entries). Stats unchanged by user choice.
- **Purugly** (after Renegade Platinum): 71/82/64/64/59/112 → **90/95/70/65/60/115** (BST 452 → 495).
  Adds Knock Off (38, on evolving) and Bulk Up (49) (18 entries). Abilities unchanged.
- **Seviper** (viper dragon, mixed breaker; the only Poison/Dragon Pokémon): 73/100/60/100/60/65 →
  **80/105/65/105/65/75** (BST 458 → 495). Poison → **Poison/Dragon**. Poison Jab moved from 52 to 22;
  adds Dragon Claw (31), Dragon Pulse (40) and Sludge Bomb (49) (16 entries), plus TM02 and TM59.
  Shed Skin kept.
- **Carnivine** (Renegade Platinum, without its Speed cut): 74/100/72/90/72/46 → 74/**110**/72/**100**/72/46
  (BST 454 → 474). Learnset follows Renegade's: adds Bug Bite (9), Razor Leaf (15), Sleep Powder and Stun
  Spore (24), Knock Off (27), Seed Bomb (30) and Energy Ball (39); the other moves come earlier, with Power
  Whip at 45 (20 entries). Bite stays at a real level (7) rather than Renegade's level 1. Adds Dark Pulse
  (TM79). Ability unchanged (Levitate).
- **Swellow** (after Renegade Platinum): 60/85/60/50/50/125 → 60/**90**/60/**80**/50/125 (BST 430 → 465).
  Guts/None → Guts/**Scrappy**. Level-up follows Renegade's order: adds Reversal (23), U-turn (31) and
  Brave Bird (43); Aerial Ace moved from 37 to 19, Agility from 48 to 27, Air Slash from 60 to 35 and
  Endeavor from 28 to 39. Extreme Speed takes Hurricane's slot at 47 (Hurricane doesn't exist here;
  Renegade had Extreme Speed at level 1). Level 1 copies of Focus Energy and Quick Attack dropped
  (15 entries).
- **Venomoth** (Orbeetle-inspired psychic moth; the only Bug/Psychic Pokémon): 70/65/60/90/75/90 →
  70/65/**65/110/85/100** (BST 450 → 495). Bug/Poison → **Bug/Psychic** (Venonat stays Bug/Poison).
  Psychic moved from 55 to 38 and Bug Buzz from 59 to 46; adds Morning Sun (42). The level 1 copy of
  Supersonic was dropped (18 entries). Sludge Bomb stays on TM36. Abilities unchanged (Shield Dust/Tinted Lens).
- **Granbull** (bulldog boxer; the only Normal/Fighting Pokémon): 90/120/75/60/60/45 →
  **100/125/95**/60/**80**/45 (BST 450 → 505). Normal → **Normal/Fighting** (Snubbull stays Normal).
  Level-up follows Renegade's additions, without Play Rough (no Fairy type): Lovely Kiss (23, on
  evolving, instead of Renegade's level 1), Super Fang (34), Close Combat (42), Heal Bell (46),
  Double-Edge (50) and Outrage (54); Crunch moved from 59 to 30; adds Drain Punch (32). The level 1
  Tail Whip and Charm were dropped (20 entries). Abilities unchanged (Intimidate/Quick Feet).
- **Lanturn** (bulky special attacker and doubles spread-move partner): 125/58/58/76/76/67 →
  125/58/**68/100/86**/67 (BST 460 → 504). Volt Absorb/Illuminate → Volt Absorb/**Water Absorb**.
  Level-up follows Renegade's order: Shock Wave (7), Spark 20→12, Charge Beam (18), Bubble Beam
  30→21, Signal Beam 35→24, Discharge 40→29, Flail 9→33, Thunderbolt (37), Take Down 23→41, Aqua
  Ring 47→45, Hydro Pump 52→49, Charge 57→53. Stockpile/Swallow/Spit Up stay at 27 (on evolving),
  which Renegade dropped. Thunder Wave keeps its level (6) and the level 1 copy goes (20 entries).
- **Swalot** (Stockpile tank, bulky on both sides): 100/73/83/73/83/55 → **120**/73/**93**/73/**103**/55
  (BST 467 → 517). Level-up follows Renegade's order: adds Smog (8), Pain Split (23) and Destiny Bond
  (43); Body Slam 24→26 (on evolving), Sludge Bomb 41→27, Toxic 27→31, Gastro Acid 47→39, Wring Out
  54→47, Gunk Shot 60→51. Renegade's level 1 Gunk Shot and Seed Bomb were left out (Seed Bomb is a
  tutor move), and the level 1 copies of Yawn, Poison Gas and Sludge were dropped (18 entries).
  Abilities unchanged (Liquid Ooze/Sticky Hold).
- **Crawdaunt** (after Renegade Platinum; the slow Adaptability brawler, set apart from Sharpedo):
  stats unchanged by user choice. Hyper Cutter/Shell Armor → **Adaptability**/Hyper Cutter. Level-up
  follows Renegade's: adds Aqua Jet (8), Double Hit (17), Switcheroo (29), Payback (45), Dragon Dance
  (49) and Superpower (53); Crabhammer 41→20, Night Slash 36→26, Knock Off 24→33, Swords Dance 48→37,
  Crunch 53→41, Guillotine 60→57, Swift 28→30 (on evolving). Snarl (was Assurance) dropped, as in
  Renegade. Harden, Vice Grip and Leer keep their levels (6, 9, 12) and their level 1 copies go (20 entries).
- **Whiscash** (Dragon Dance sweeper; the only Water/Ground that sets up): 110/78/73/76/71/60 →
  110/**100/78**/76/**76/75** (BST 468 → 515). Oblivious/Anticipation → **Hydration**/Anticipation.
  Level-up follows Renegade's order: adds Earth Power (28), Thrash (30, on evolving), Muddy Water (33),
  Dragon Dance (37, earlier than Renegade's 45) and Hydro Pump (49); Aqua Tail 39→25, Earthquake 45→41,
  Rest/Snore 33→22, Future Sight 51→37, Fissure 57→53. Mud Sport keeps its level (6); Water Sport was
  dropped to stay at 20 entries.
- **Pidgeot** (Mega Pidgeot-inspired fast special attacker; the only one among the Normal/Flying
  birds): 83/80/75/70/70/91 → 83/80/75/**110/75/105** (BST 469 → 528). Keen Eye/Tangled Feet → **No
  Guard**/Tangled Feet. Adds Air Cutter (19), Air Slash 60→29, Heat Wave (36, on evolving), Tailwind
  48→45 and Hyper Voice (50; TM83 is Natural Gift here). Renegade's Atk and Def cuts, its level 1
  moves and Hurricane were left out. The level 1 copies of Sand Attack, Gust and Quick Attack were
  dropped (16 entries).
- **Sturdy** changed for every user (Gen 5+): at full HP, a hit that would KO leaves the Pokémon at
  1 HP ("endured the hit!"). It still blocks one-hit KO moves, Mold Breaker ignores it, and it is checked
  before Focus Sash so the Sash isn't used up (`BattleControllerPlayer_UpdateHP` in
  `battle_controller_player.c`). Only direct move damage; Future Sight, Pursuit on switch-out and
  confusion self-hits don't trigger it. Description updated. Valued at +15 in eBST (was +5). Affects
  21 species, including Skarmory, Steelix, Magnezone, Aggron, Golem, Shuckle, Bastiodon and Sudowoodo.
- **Forretress** (hazard setter): stats unchanged by user choice; Sturdy now works as above.
  Level-up follows Renegade's order: Toxic Spikes gets a real level (27, beside Spikes), Power Trick at
  31 (on evolving, instead of Renegade's level 1), Pin Missile (15); Rapid Spin 15→12, Gyro Ball 45→34,
  Explosion 34→42, Iron Defense 40→46. Drill Run (doesn't exist here) left out. The level 1 copies of
  Selfdestruct and Bug Bite were dropped (20 entries).
- **Absol** (Mega Absol-inspired fast attacker): 65/130/60/75/60/75 → 65/**140**/60/**85**/60/**100**
  (BST 465 → 510). Abilities reordered to Super Luck/Pressure, as in Renegade. Level-up follows
  Renegade's order: Slash and Night Slash 22, Swords Dance 25, Psycho Cut 28, Sucker Punch 37; adds
  Megahorn (43) and Knock Off (46, instead of Renegade's level 1). Play Rough (no Fairy type) left out,
  and Snarl (was Assurance) dropped (20 entries). The Dark/Psychic retype was declined.
- **Hitmonchan** (Iron Fist boxer; the Hitmons are kept apart: Hitmonchan punches, Hitmonlee kicks,
  Hitmontop supports): 50/105/79/35/110/76 → **70/115/89**/35/110/**86** (BST 455 → 505). Abilities
  reordered to Iron Fist/Keen Eye. Level-up follows Renegade's order: Mach Punch and Comet Punch at 20
  (on evolving; Renegade had Mach Punch at level 1), Brick Break (25), Bullet Punch 27, elemental
  punches 29, Close Combat 56→35, Sky Uppercut 43, Focus Punch (45). Adds Shadow Punch (32) for Ghost
  types. Fake Out kept at 1; Tackle, Helping Hand (still a tutor move) and Foresight dropped (20 entries).
- **Camerupt** (Mega Camerupt-inspired Trick Room cannon): 70/100/70/105/75/40 →
  70/100/**90/125/95/20** (BST 460 → 500). **Speed lowered from 40 to 20 at the user's request**, an
  exception to buffs-only, so it moves first under Trick Room. Adds Trick Room (TM92), TM only by user
  choice. Abilities reordered to Solid Rock/Magma Armor. Level-up follows Renegade's order: adds Ancient
  Power (16), Curse (28) and Yawn (39); Lava Plume 28→22, Earth Power 35→25, Flamethrower 40→35,
  Earthquake 44→43, Eruption 51, Fissure 60→55. Level 1 copies of Ember and Magnitude dropped (18 entries).
- **Skarmory**: left unchanged by user choice (it already gains from the Sturdy rework). Don't propose it again.
- **Xatu** (Galarian Articuno-inspired Calm Mind sweeper; faster than Noctowl, with Recover instead of
  sleep): 65/75/70/95/70/95 → **75**/75/**80/110/90**/95 (BST 470 → 525). Abilities unchanged
  (Freezing Glare, Hurricane and Competitive don't exist here). Level-up follows Renegade's order:
  Confusion (14), Air Cutter (17), Ominous Wind 47→19, Air Slash (25), Wish 30→26, Psychic 59→30;
  Tailwind stays at 27 (Renegade had it at level 1). Adds Calm Mind (33, also TM04) and Recover (46).
  Lucky Chant and Me First dropped; Smelling Salt kept at 8 (20 entries).
- **Flower Gift** changed: in sun it now also gives 1.5x **SpA** to the holder and its allies, on top of
  the Gen 4 1.5x Atk and SpD (`battle_lib.c`, beside the Atk boost). Only Cherrim has it. The description
  ("Powers up party Pokémon when it is sunny") still fits. In eBST it is now valued like Solar Power,
  1.35x on the attacking stat (was +20 flat).
- **Cherrim** (sun special attacker that still boosts its partner): 70/60/70/87/78/85 →
  70/60/70/**107/83/90** (BST 450 → 480; Renegade's stats without its Atk cut). Level-up follows Renegade's
  order: adds Giga Drain (26), Weather Ball (28), Morning Sun (32), Grass Whistle (34), Energy Ball (38)
  and Healing Wish (46), with Weather Ball and Morning Sun at real levels instead of Renegade's level 1;
  Magical Leaf 19→16, Worry Seed 30→19, Solar Beam 43→50. The level 1 copy of Growth was dropped
  (17 entries).
- **Mr. Mime** (after Renegade Platinum, without its Atk cut): 40/45/65/100/120/90 → 40/45/65/**110**/120/**95**
  (BST 460 → 475). Soundproof/Filter → **Filter/Technician**. Level-up follows Renegade's order: adds
  Nasty Plot (39); Psybeam 25→21, Psychic 39→33, Encore 11→15, Double Slap 15→12. Dazzling Gleam (no
  Fairy type) left out and Recycle dropped, as in Renegade (20 entries).
- **Hitmonlee** (the kicker of the three Hitmons): stats unchanged by user choice. Limber/Reckless →
  **Reckless/Unburden**. Level-up follows Renegade's order: Double Kick and Low Kick at 20 (on evolving;
  Renegade had Low Kick at level 1), Brick Break 17→25, Jump Kick 13→27, Hi Jump Kick 29, Close Combat
  53→35, Blaze Kick 43, Reversal 57→45. Focus Energy stays at 21 and Fake Out at 1; Tackle and Helping
  Hand (still a tutor move) dropped (18 entries).
- **Vespiquen** (after Renegade Platinum): stats unchanged by user choice. Pressure/None →
  **Intimidate**/Pressure. Level-up follows Renegade's order: all three Orders at 21 (on evolving), Air
  Slash (25), Bug Buzz (37, at a real level instead of Renegade's level 1), Tailwind (45); Toxic 27→29,
  Power Gem 21→33, Slash 31→17. Adds Fly (HM02); Hurricane doesn't exist here (20 entries).
- **Attack Order** (Vespiquen only): power 90 → **110**; high critical-hit ratio kept.
- **Defend Order** (Vespiquen only): now raises Def and SpD by **+2** each (was +1). Special-cased in
  `BtlCmd_ChangeStatStage` (`battle_script.c`), beside Tail Glow, for the user's own Defend Order.
  Description updated. Heal Order was left unchanged by user choice.
- **Cacturne** (Technician ambusher): 70/115/60/115/60/55 → 70/115/**70**/115/**70/70** (BST 475 → 510).
  Sand Veil/None → Sand Veil/**Technician**. Adds Bullet Seed (37, also TM09); Needle Arm 45→33. The
  level 1 copy of Absorb was dropped (20 entries). Cacnea unchanged.
- **Raichu** (Alolan typing, Light Ball user): 60/90/55/90/80/100 → **50/80/45/80/70/90** (BST 475 → 415;
  -10 to every stat by user choice). Electric → **Electric/Psychic**. Static/None → Static/**Lightning
  Rod**. Adds Psychic (40), TM29 Psychic and HM03 Surf (18 entries). **Light Ball** now doubles move
  power for Raichu as well as Pikachu (`battle_lib.c`); its description names both. eBST ignores held
  items, so the report undervalues Raichu.
- **Kingler** (after Renegade Platinum, moves only): stats and abilities unchanged. Krabby and Kingler
  follow Renegade's level-up lists: Crabhammer at 23, Knock Off, X-Scissor, Agility, and Hammer Arm (28)
  for Kingler. Renegade's level 1 Amnesia and Superpower are at 32 and 55, its level 1 Agility copy is
  dropped, and Harden stays at 10. Both gain TM65 Shadow Claw and HM07 Waterfall (Krabby 17, Kingler 20
  entries).
- **The three Hitmons share a BST of 485** (user choice); this replaces the stats in the earlier
  Hitmonchan and Hitmonlee entries. Hitmonlee 50/120/53/35/110/87 → **55/125/58**/35/110/**102**.
  Hitmonchan 70/115/89/35/110/86 → **65/110/84**/35/110/**81**. Hitmontop 50/95/95/35/110/70 →
  **65/105/105**/35/110/**65**.
- **Hitmontop** (doubles support): abilities unchanged. Level-up follows Renegade's order from 20 to 45,
  with Rapid Spin, Focus Energy and Revenge at real levels (Drill Run doesn't exist here) and Fake Out
  at 26. Tackle stays at 1; Helping Hand (still a tutor move), Foresight and Gyro Ball (still TM74)
  dropped (18 entries).
- **Stench** reworked (as in Gen 5): the holder's damaging moves have a 10% chance to make the target
  flinch, unless the move can already flinch; it does not stack with King's Rock
  (`battle_controller_player.c`). The wild encounter effect is kept. Also affects Grimer and Muk. The
  AI no longer treats it as useless for Gastro Acid. Valued at +5 in eBST.
- **Stunky and Skuntank** (after Renegade Platinum): Stunky 63/63/47/41/41/74 → **65/65/50/40/40/75**,
  evolving at **32** (was 34). Skuntank 103/93/67/71/61/84 → **115/95/70/70/60/85** (BST 479 → 495).
  Abilities unchanged. Level-up follows Renegade, without Play Rough (not in this hack): adds Bite,
  Smog, Poison Jab, Crunch, Sludge Bomb, Sucker Punch, Gunk Shot and, for Skuntank, Flamethrower at 32
  (19 and 20 entries).
- **Sunflora** (slow sun nuke): 75/75/55/105/85/30 → **85/55/85/155/95/30** (BST 425 → 505;
  Renegade's stats with SpA raised from 125 by user choice). Abilities unchanged. Sunkern and Sunflora
  follow Renegade's level-up lists: add Morning Sun, Energy Ball, Natural Gift, Earth Power, Double-Edge
  and, for Sunflora, Leaf Storm (45). Sunflora's Pound was dropped (20 entries each).
- **Electrode**: 60/50/70/80/80/140 → SpA **100** (BST 480 → 500). Voltorb and Electrode:
  Soundproof/Static → Soundproof/**Aftermath**, and Renegade's level-up lists (adds Thunder Shock,
  Discharge, Thunderbolt and Thunder), with Tackle at 5 and Screech at 19. Electrode gains TM53 Energy
  Ball. Renegade's TM62 Bug Buzz was skipped: TM62 is Silver Wind here (18 entries each).
- **Manectric** (after Mega Manectric): 70/75/60/105/60/105 → 70/75/**70/115/70**/105 (BST 475 → 505).
  Electrike and Manectric: Lightning Rod/Static (the planned Intimidate was dropped). Level-up follows
  Renegade (adds Charge Beam, Ice Fang, Fire Fang at 25 and Crunch), without Wild Charge (not in this
  hack) or the second Roar. Manectric also gets Flamethrower at 43. Volt Tackle is kept at 50 (Electrike)
  and 55 (Manectric) (18 and 19 entries).
- **Breloom** (after Renegade Platinum): stats unchanged. Shroomish and Breloom: Poison Heal/Effect
  Spore (the planned Technician was dropped), and Renegade's level-up lists (Bullet Seed 13, Spore 19, Drain
  Punch). Renegade's level 1 Feint is at 28. Breloom gains TM54 False Swipe (Shroomish 17, Breloom 19
  entries).
- **Refrigerate** (new ability, ID 125): the holder's Normal moves become Ice and are **30%** stronger.
  Struggle, Hidden Power, Weather Ball, Natural Gift and Judgment are unaffected (`Move_IsRefrigerated`
  in `battle_lib.c`; the resist berry script knows it too). The AI's choice of
  next Pokémon after a faint also counts a candidate's Refrigerate.
- **Froslass** (after Mega Froslass, scaled down): 70/80/70/80/70/110 → 70/80/70/**110/80**/110 (BST 480
  → 520). Snow Cloak → **Snow Warning**/Snow Cloak. Level-up follows Renegade, without Draining Kiss,
  with Ominous Wind at 18 and Weather Ball at 36 (19 entries).
- **Glalie** (after Mega Glalie, scaled down): 80/80/80/80/80/80 → 80/**100/75/100/75/90** (BST 480 →
  520). Inner Focus/Ice Body → **Refrigerate**/Ice Body, for Snorunt too. Adds Body Slam (33),
  Double-Edge (48) and Explosion (55) (20 entries). Snorunt follows Renegade's level-up list and evolves
  at **32** (was 42).
- **Lightning Rod** now raises Sp. Atk for Ground types too (Rhyhorn line, Cubone, Marowak), as in later
  games. The AI counts the boost when its Surf or Discharge hits a Storm Drain or Lightning Rod
  partner, and both descriptions mention Sp. Atk.
- **Gastrodon:** skipped by user choice; the Storm Drain work is enough.
- **Exploud** (BST 480 → 500): SpA 91 → 111. Soundproof → Soundproof/**Scrappy** for the whole line, so
  its Normal moves hit Ghosts. All three use Renegade's level-up lists (Hyper Voice at 31 on Exploud);
  Exploud gets the elemental Fangs at 40 and drops Pound. Punk Rock was considered and not taken.
- **Lopunny** (BST 480 → 520): 65/76/84/54/96/105 → 65/**116**/84/**44**/96/**115**, Normal →
  **Normal/Fighting**, after a milder Mega Lopunny. Cute Charm/Klutz → **Scrappy/Limber**; Buneary gets
  the same abilities. Level-up follows Renegade's lists plus Drain Punch at 29. Lopunny gets Blaze Kick
  at 20 and Mega Kick at 53, and drops Splash, Foresight, Mirror Coat and Magic Coat.
- **Stantler** (BST 465 → 520): 73/95/62/85/65/85 → **83/110/72**/85/**75/95**, Normal →
  **Normal/Psychic**, after Wyrdeer but fast and physical so it differs from Girafarig. Abilities kept
  (Intimidate/Frisk). Level-up is Renegade's list (adds Thrash, Jump Kick, Bounce, Megahorn,
  Double-Edge).
- **Grumpig** (BST 470 → 490): Def 65 → 75, SpA 90 → 100. Types and abilities kept, as a doubles
  disruptor with Teeter Dance and Trick Room (TM). Spoink and Grumpig use Renegade's level-up lists.
  Psychic/Dark was considered and not taken.
- **Hypno** (BST 483 → 508): SpA 73 → 98. Insomnia/Forewarn → Insomnia/**Bad Dreams** for both stages.
  Level-up follows Renegade's lists, with Dream Eater at 24 and Nightmare at 26 on Hypno, which drops
  Pound.
- **Spiritomb** (BST 485 → 527): HP 50 → 92. Pressure only, by user choice (Cursed Body and Levitate
  were considered). Level-up is Renegade's list (adds Will-O-Wisp, Disable, Shadow Ball, Pain Split,
  Destiny Bond; Curse moves to 25).
- **Dewgong** (BST 475 → 495): Atk 70 → 80, SpA 70 → 80, as in Renegade. Abilities kept. Seel and
  Dewgong use Renegade's level-up lists, with Fake Out at 3 and Icicle Spear at 19 (Drill Run does not
  exist here). A Technician priority role was considered and not taken.
- **Octillery:** stats and abilities kept. Remoraid and Octillery use Renegade's level-up lists (Charge
  Beam at 16, Rock Blast at 25, Flash Cannon at 34; Octillery drops Wring Out). **Octazooka** 65 → 100
  power, still 100 accuracy with a 50% chance to lower accuracy.
- **Clefable:** skipped by user choice.
- **Shedinja:** stats and Wonder Guard kept. Level-up is Renegade's list (Shadow Sneak at 23,
  X-Scissor at 27), with Bug Bite at 20 and no Absorb. It can now learn Swords Dance by TM.
- **Smeargle:** Sketch every 5 levels from 1 to 96, as in Renegade.
- **Ditto** (BST 288 → 384): 48 → 64 in every stat. Limber → Limber/**Shadow Tag**. Imposter was
  considered and not taken.
- **Wobbuffet:** unchanged by user choice.
- **Slot 1 abilities for trainers:** enemy trainers always get slot 1, so the better ability now sits there
  for 92 species. Slots were only swapped, so wild odds are unchanged. When adding an ability, put the one
  trainers should have in slot 1. Notes for trainer teams are in `docs/trainer_difficulty_plan.md`.
- **Swinub, Piloswine, Mamoswine:** Oblivious/Snow Cloak → **Thick Fat**/Snow Cloak.
- **Qwilfish:** Poison Point/Swift Swim → **Swift Swim**/Poison Point, for Saturn's rain team.
- **Growth:** +1 SpA → **+1 Atk and SpA, or +2 each in sun**, as in Gen 5 and later. Cloud Nine and Air Lock stop the
  sun bonus. The effect is now `BATTLE_EFFECT_ATK_SP_ATK_UP_MORE_IN_SUN`, with its own subscript; no other move uses it.
  Trainers with the expert AI like it a little more in sun. Description updated.
- **Glaceon:** Snow Cloak/Snow Cloak → **Ice Body**/Snow Cloak, so trainers' Glaceon heal in hail instead of making the
  player miss.
- **Froslass:** Snow Cloak/Snow Cloak → **Snow Warning**/Snow Cloak, so trainers' Froslass bring hail instead of making the
  player miss.
- **Gen 5 Abilities:** 72 final evolutions and 79 earlier stages got Abilities from Gen 5 or later, which replaces the Abilities noted in some entries
  above (such as Dewgong, Breloom and Cacturne). The list and the reasons are in the [ability patch plan](ability_patch_plan.md).
- **New Abilities:** 26 were added, 25 from Gen 5 plus Competitive. They replace the Abilities noted in some entries above (such as Froslass,
  Garchomp and Ditto). Who gets them, and how they work here, is in the same plan.
- **Older Abilities:** Plus, Minus, Synchronize, Pickup, Flash Fire, Soundproof and Wonder Guard now follow Gen 5.
- **Memory:** the game has about 10 KB of main memory left before it no longer starts. Battle code counts towards it, so check this after
  adding much more.
