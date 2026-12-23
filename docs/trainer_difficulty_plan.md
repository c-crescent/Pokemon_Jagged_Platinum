# Plan: trainer difficulty

Status: **phase 1, the level caps and the post-game unlocks are applied (not tested in game), phase 2 is done; the rest
is proposed.** Raise enemy trainers to roughly Renegade Platinum's (RP) difficulty,
within this hack's level caps, moves and types. Wild levels follow afterwards (phase 6).

RP's trainer doc (v1.3.0) lists every area's rosters, plus items, abilities, moves and some natures
for 437 important Pokémon. Our numbers come from `res/trainers/data/*.json`.

## What the engine allows today

| Per Pokémon | Today | Notes |
|---|---|---|
| Species, form, level, moves, held item | Yes | Item and moves are all-or-nothing per party: the first member decides |
| IVs | One value for all six stats | `iv_scale` 0–255 maps to 0–31 |
| Nature | Indirectly | Follows from trainer ID, species, level, IVs and class, so changing `iv_scale` changes it |
| EVs | No | Always 0 |
| Ability | Slot 1 only | The personality value is always even |

**Decision: no new engine support.** RP's doc lists no EVs, so we don't need them. Instead:

- **Abilities:** put the ability we want trainers to have in slot 1 (phase 1).
- **Natures:** pick the `iv_scale` that produces the nature we want. With IVs of 28 or more, a boss
  Pokémon can reach about 14 of the 25 natures on average, and never fewer than 9. Set natures last, because a later level or
  species change rerolls them.

## The gap

| Boss | Our ace now | Our old cap | RP ace | Our party | RP party |
|---|---|---|---|---|---|
| Roark | 14 | 17 | 16 | 3 | 6 |
| Gardenia | 22 | 24 | 26 | 3 | 6 |
| Fantina | 26 | 31 | 33 | 3 | 6 |
| Maylene | 32 | 36 | 39 | 3 | 6 |
| Wake | 37 | 42 | 44 | 3 | 6 |
| Byron | 41 | 48 | 53 | 3 | 6 |
| Candice | 44 | 53 | 56 | 4 | 6 |
| Volkner | 50 | 58 | 62 | 4 | 6 |
| Elite Four | 53–59 | 65 | 72–75 | 5 | 6 |
| Cynthia | 62 | 65 | 78 | 6 | 6 |
| Rematches (Elite Four / Cynthia) | 69–75 / 78 | 80 | 84–87 / 89 | 5 / 6 | 6 |

- **Bosses sit below even the old caps**: 2 to 9 levels for Gym Leaders, 3 to 12 for the League.
- **Parties are small.** Our trainers average 2.3 Pokémon and 220 of the 723 in use have only one. RP's most
  common size is 3. (188 more trainer files are unused dummies with a placeholder Rattata; not counted here.)
- **AI is mostly basic.** 379 of the 723 have only `AI_FLAG_BASIC`.
- **Fewer trainers:** we have 539 first battles; RP lists about 640 rows. Both include rival and partner variants.

## Design rules

1. **Levels follow new caps based on RP's curve** (see "Level caps"). RP supplies the teams, sets and curve.
   - **Bosses who set a level cap have their whole team at one level (decided):** the cap, or above it for Cynthia and
     the secret bosses. Otherwise players could outlevel most of the team. The ace is the Pokémon the rest of the
     team is built to support, not the one with the highest level.
   - Gym trainers = cap − 3 or − 4.
   - Route trainers rise from about the previous cap to the next cap − 4.
2. **Fewer trainers means better trainers, not extra ones.** Level caps and the 999 Rare Candies already
   cover missing EXP. Put the difficulty into party size, sets and AI.
   - Early routes: 2 Pokémon. From badge 2: 2–3. From badge 5: 3–4. Bosses: 6.
3. **Keep each trainer's identity.** Start from our roster, then fill slots from RP. Prefer Gen 4 Pokémon
   and ones buffed in the balance pass.
4. **Translate RP sets, never copy them blindly.**
   - Eight RP moves don't exist here: Play Rough, Dazzling Gleam, Moonblast, Hurricane, Wild Charge,
     Scald, Drill Run and Bulldoze. Replace each with our closest move of a
     type that still helps the set.
   - Use Superpower wherever it's the best legal Fighting move, despite its stat drops. Don't pick Focus Punch just for its
     power (decided). Gardenia's Breloom keeps it for the Spore combo.
   - Icicle Crash is `MOVE_AVALANCHE` here, renamed and buffed (85 power, 95 accuracy, 30% flinch). Knock Off is 65 power, and
     1.5× against a target holding an item. See the README for all changed moves.
   - There is no Fairy type. Recheck coverage wherever RP relied on it, especially against Dragon and Dark.
   - RP retypes some Pokémon (such as Luxray, Electivire and Mismagius). Use **our** types, abilities,
     stats and move power (such as 1.5× Normalize and 110-power Attack Order).
5. **Sets must be legal** by our level-up, TM, tutor or egg data at that level, and evolutions must be
   possible at that level. Bosses may break this only when noted here and in
   `EARLY_MOVES` in `check.py`:
   - Gardenia's Breloom has Spore at 26 (normally 45). Floaroma Mart sells Chesto and Lum Berries before her.
   - Maylene's Lucario has Extreme Speed at 39 (normally 51), as her ace's priority move after Swords Dance.
   - Mars's Purugly (normally 38) and Jupiter's Skuntank (normally 34) are evolved in their first fights, as in the
     original game. See `EARLY_EVOLUTIONS` in `check.py`.
6. **Natures** are chosen for bosses, rivals, commanders and gym trainers, through `iv_scale`. Everyone
   else keeps whatever they get.
7. **Abilities are per species.** A set can only use the slot 1 ability, so adapt RP sets that rely on another.
8. **IVs:** 0–10 for early routes, rising to 20 late; gym trainers 20; bosses 28–31. Go a little lower when
   that is the only way to get a clearly better nature.
9. **AI flags:** all trainers get `BASIC` + `EVAL_ATTACK`. Gym trainers and bosses also get `EXPERT`.
   Others such as `SETUP_FIRST_TURN` go only on teams built for them.
   - `WEATHER` makes the lead set up weather on the first turn of the battle. It used to give every move the same bonus,
     so it did nothing; that is fixed. Use it on weather teams whose lead knows the weather move (Wake).
10. **Nothing that makes the player miss (decided)**, unless the user asks for it. `check.py` reports these as errors:
    - Accuracy drops: Sand-Attack, SmokeScreen, Flash, Kinesis, Mud-Slap, Mud Bomb, Muddy Water and Mirror Shot.
    - Allowed: Octazooka (a signature move) and Secret Power.
    - Evasion boosts: Double Team and Minimize.
    - Held items: BrightPowder and Lax Incense.
    - It also covers Pokémon with no set moves, which use their last four level-up moves.
11. **Every Pokémon gets used (goal, decided).** Each non-legendary, non-mythical Pokémon appears on at least one
    trainer's team, and two if possible. Evolution stages count separately. `coverage.py` lists what is missing. Every one
    has a trainer now, so run it after replacing a Pokemon.
12. **Fewer Heracross (decided).** It's on 26 trainer versions: 21 are the rival (7 fights, each with 3 starter versions),
    2 are Aaron, and the others are Collector Fernando, Black Belt Jeffery and Black Belt Willie. Aaron keeps it in his
    first League fight. Don't add it to new teams, and replace it as the other trainers are redone: Aaron's rematch,
    the three ordinary trainers and most of the rival's fights. Aaron's rematch now has Pinsir instead.
13. **Check Smogon for each Pokémon (decided).** Read its Gen 4 page (`smogon.com/dex/dp/pokemon/<name>/`) for set ideas
    before proposing a team. Then test the ideas with this hack's data, since stats, types, abilities and moves differ.
    A Pokémon with a boosting move such as Swords Dance usually wants a Speed nature like Jolly, not more Attack.

## Level caps (applied, not tested in game)

The old caps in `src/level_cap.c` were set for vanilla-sized teams. With RP's teams on our trainers, each part of
the game gives about twice the EXP (1.9 to 2.7 times). Average level after beating every trainer up to each boss:

| Boss | Old cap | Our teams now | RP teams, 6 Pokémon | RP teams, 4 Pokémon | New cap |
|---|---|---|---|---|---|
| Roark | 17 | 9 | 12 | 14 | 17 |
| Gardenia | 24 | 16 | 20 | 23 | **26** |
| Fantina | 31 | 22 | 28 | 32 | **33** |
| Maylene | 36 | 27 | 34 | 38 | **39** |
| Wake | 42 | 32 | 40 | 46 | **44** |
| Byron | 48 | 38 | 48 | 55 | **53** |
| Candice | 53 | 41 | 52 | 59 | **56** |
| Volkner | 58 | 45 | 57 | 66 | **62** |
| Elite Four (flat) | 65 | 49 | 63 | 72 | **72** (Cynthia fights at 76) |
| Post-game, until Charon is arrested | 80 | - | - | - | **84** |
| Gym Leader rematches and rival, after Charon is arrested | 80 | - | - | - | **90** |
| League rematch (flat), after beating all 8 leader rematches | 80 | - | - | - | **95** (Cynthia fights at 100) |
| After beating Cynthia's rematch | none | - | - | - | none |

- "Our teams now" is for 6 Pokémon. Assumes EXP is split evenly, the Medium Fast growth rate, and no wild battles, rematches
  or Rare Candies. It ignores EXP lost at the cap, and trainers with no RP match keep their current team. Real play lands higher.
- The gym caps are RP's boss levels, except Roark, where our 17 already covers RP's 16. The first
  League's 72 is RP's level for Aaron, the first member.
- **The League cap must stay flat (decided).** With a cap that rises per member, a player could beat one member, lose
  to the next, and come back levelled past the intended cap for the earlier members. They could also leave a Pokémon just
  below the cap so it evolves the moment the cap rises. The same goes for the rematches.
- **Cynthia is the exception and sits above the cap (decided).** Her rematch is the ultimate battle at Lv100, against a
  cap of 95. Her first fight at 76 (decided; RP uses 78) is 4 above the cap. Elite Four aces are at the cap.
- **Secret bosses, planned for later, are all Lv100 (decided).** Beating Cynthia's rematch removes the cap, so any the
  player can reach before that are fought at 95 or lower.
- **Post-game steps:** 84 until Charon is arrested, then 90, then 95 once all eight Gym Leader rematches are beaten.
  84 and 90 are easy to change in `sLevelCapRules`. The rival shares the leaders' cap.
- **The League rematch is locked behind the eight leader rematches (decided)**, together with the 95 cap. All five
  League rooms check `FLAG_BEAT_ALL_GYM_LEADER_REMATCHES`. Until it is set, players get the first League teams.

## Phases

### 1. Ability slot swaps (applied)
- Swapped the two abilities in `res/pokemon/<name>/data.json` for the species in the appendix. Whole lines
  swapped together, so evolving keeps the matching ability. Wormadam's forms got the same change.
- Wild and gift Pokémon roll either slot 50/50, so the player's odds don't change.
- Existing saves: a Pokémon that already has one of these abilities can switch to the other when it evolves.
- **Done when:** `make` passes, and a trainer battle shows a swapped ability such as Shinx's Intimidate.

### 2. Tooling (done)
In `tools/trainers/`. Run `tools/balance/fetch_references.sh` once first; it now also gets RP's trainer doc.
- `compare.py` writes `docs/reference/trainer_compare.md` (git-ignored): every area in story order, ours next
  to RP's. `compare.py --area "Oreburgh Gym"` prints one area with full sets, natures and abilities.
- `natures.py leader_roark --want 3=adamant,jolly` gives the `iv_scale` for a nature.
- `check.py` finds broken teams: levels over the cap, impossible evolutions, illegal moves, and items or
  moves the build would ignore. `--warnings` also lists where a trainer doesn't meet this plan yet.
  With `--warnings` it also names any attack that has a stronger legal one of the same type and class, using this hack's
  move data. A warning is a prompt, not an error: a weaker move can be right for its effect or for an early boss.
  Run it on a draft before proposing it.
- `coverage.py` lists the Pokémon no trainer uses yet, and those only one trainer uses.
- `areas.json` holds the story order and the stage (badges owned) of each area. Edit it if a stage is wrong.
- Today's data has 212 errors in 153 trainers: 129 break rule 10, the rest are mostly moves known too early. They go away as those trainers are redone.

### 3. Bosses, in story order
Gym Leaders, rival, Mars/Jupiter/Saturn, Cyrus, Elite Four, Cynthia. These define the curve, so they are
proposed **one at a time** for approval, like the balance pass. Rival teams need all three starter versions.

- **All Team Galactic fights are double battles (decided).** Their teams are mostly Poison and Dark types, and keep the iconic
  Pokemon. Mars and Jupiter's shared fight at Spear Pillar is already a double.

  | Fight | Level (cap) | Pokemon |
  |---|---|---|
  | Mars, Valley Windworks (applied) | 19 (26) | 4 |
  | Jupiter, Eterna (applied) | 27 (33) | 5 |
  | Cyrus, Celestic Town (applied) | 46 (53) | 5 |
  | Saturn, Lake Valor (applied) | 53 (56) | 6 |
  | Mars, Lake Verity (applied) | 53-54 (56) | 6 |
  | Cyrus, Galactic HQ (applied) | 58 (62) | 6 |
  | Saturn, Galactic HQ (applied) | 57 (62) | 6 |
  | Mars and Jupiter, Spear Pillar (applied) | 58 (62) | 6 each |
  | Cyrus, Distortion World (applied) | 60 (62) | 6 |
  | Mars, then Jupiter, Stark Mountain (applied) | 78 (84) | 6 each |

  | Leader | Style | Full team |
  |---|---|---|
  | Mars | Speed and Fake Out | Purugly, Crobat, Bronzong, Persian, Mightyena, Beedrill |
  | Jupiter | Poison, status and Intimidate | Skuntank, Arbok, Weezing, Ariados, Cacturne, Muk |
  | Saturn | Rain, which heals Toxicroak (Dry Skin) | Toxicroak, Politoed, Tentacruel, Crawdaunt, Qwilfish, Seviper |
  | Cyrus | Earthquake beside Flying partners | Weavile, Honchkrow, Crobat, Gyarados, Houndoom, Drapion |

  - Stark Mountain: the script fully heals the player between Mars and Jupiter, since the two fights run back to back.
  - If the player has only one healthy Pokemon, a double battle trainer fights a single battle instead (`Trainer_Encounter`).
  - Grunts and Galactic scientists fight double battles alone. They approach and talk like single battle trainers
    (`Script_IsTrainerDoubleBattle`). Two who spot the player together are fought at once. Pairs started by a script
    (Jubilife, Veilstone, Iron Island, Spear Pillar) are already doubles, so they do not need `double_battle`.
  - **Grunt teams (decided):** mostly Dark and Poison, plus mean or evil-themed Pokemon, with a wide variety. Moves are
    proposed in three batches: early (Jubilife to Windworks), middle (Eterna to Iron Island), late (the rest).

  | Trainer (`galactic_grunt_...`) | Level | Pokemon |
  |---|---|---|
  | `jubilife_city_1` (applied) | 15 | Stunky, Rattata |
  | `jubilife_city_2` (applied) | 15 | Glameow, Poochyena |
  | `floaroma_meadow_1` (applied) | 16 | Ekans, Snubbull |
  | `floaroma_meadow_2` (applied) | 16 | Zubat, Spearow |
  | `valley_windworks_1` (applied) | 17 | Glameow, Nidorino |
  | `valley_windworks_2` (applied) | 17 | Koffing, Voltorb, Pineco |
  | `valley_windworks_3` (applied) | 17 | Grimer, Spinarak, Kakuna |
  | `eterna_building_1f_1` (applied) | 23 | Stunky, Vigoroth, Croagunk |
  | `eterna_building_1f_2` (applied) | 23 | Carvanha, Nidorina, Gulpin |
  | `eterna_building_2f_1` (applied) | 23 | Grimer, Mankey, Murkrow |
  | `eterna_building_2f_2` (applied) | 23 | Weepinbell, Cacnea, Venonat |
  | `eterna_building_3f` (applied) | 24 | Skorupi, Meowth, Houndour |
  | `veilstone_city_1` (applied) | 38 | Crobat, Sableye, Skuntank |
  | `veilstone_city_2` (applied) | 38 | Purugly, Toxicroak, Sharpedo |
  | `valor_lakefront` (applied) | 41 | Houndoom, Cacturne, Swalot |
  | `celestic_town` (applied) | 42 | Crobat, Hypno, Nuzleaf |
  | `iron_island_1` (applied) | 46 | Muk, Marowak, Mightyena |
  | `iron_island_2` (applied) | 46 | Aggron, Skuntank, Drapion |
  | `lake_valor_1` (applied) | 49 | Sharpedo, Arbok, Gyarados |
  | `lake_valor_2` (applied) | 49 | Weezing, Primeape, Houndoom, Crobat |
  | `lake_valor_3` (applied) | 49 | Honchkrow, Purugly, Venomoth |
  | `lake_verity_1` (applied) | 49 | Toxicroak, Scyther, Absol |
  | `lake_verity_2` (applied) | 49 | Persian, Nidoqueen, Granbull |
  | `lake_verity_3` (applied) | 49 | Seviper, Zangoose, Skuntank |
  | `lake_verity_4` (applied) | 49 | Jynx, Weavile, Ariados |
  | `galactic_hq_1f` (applied) | 53 | Banette, Muk, Raticate |
  | `galactic_hq_2f_1` (applied) | 53 | Shiftry, Gengar, Slaking |
  | `galactic_hq_2f_2` (applied) | 53 | Nidoking, Fearow, Mightyena |
  | `galactic_hq_2f_3` (applied) | 53 | Houndoom, Victreebel, Mawile |
  | `galactic_hq_3f_1` (applied) | 53 | Skuntank, Hypno, Carnivine |
  | `galactic_hq_3f_2` (applied) | 53 | Honchkrow, Swalot, Pinsir |
  | `galactic_hq_3f_3` (applied) | 53 | Toxicroak, Exploud, Weezing |
  | `galactic_hq_3f_4` (applied) | 53 | Venomoth, Sableye, Bronzong |
  | `galactic_hq_b2f_1` (applied) | 53 | Spiritomb, Dusclops, Crobat |
  | `galactic_hq_b2f_2` (applied) | 53 | Gliscor, Arbok, Mightyena |
  | `mt_coronet_tunnel_room_1` (applied) | 55 | Aggron, Tyranitar, Marowak |
  | `mt_coronet_tunnel_room_2` (applied) | 55 | Beedrill, Drapion, Primeape |
  | `mt_coronet_tunnel_room_3` (applied) | 55 | Mismagius, Purugly, Skuntank |
  | `mt_coronet_3f_1` (applied) | 55 | Houndoom, Gengar, Machamp |
  | `mt_coronet_3f_2` (applied) | 55 | Weavile, Glalie, Muk |
  | `mt_coronet_4f_1` (applied) | 55 | Absol, Crobat, Claydol |
  | `mt_coronet_4f_2` (applied) | 55 | Vileplume, Shiftry, Umbreon |
  | `mt_coronet_5f_1` (applied) | 55 | Jynx, Mightyena, Granbull |
  | `mt_coronet_5f_2` (applied) | 55 | Spiritomb, Nidoqueen, Banette |
  | `mt_coronet_6f` (applied) | 55 | Honchkrow, Sharpedo, Toxicroak |
  | `spear_pillar_1` (applied) | 56 | Toxicroak, Gyarados, Dusknoir |
  | `spear_pillar_2` (applied) | 56 | Skuntank, Purugly, Houndoom |
  | `scientist_travon` (applied) | 23 | Magnemite, Kadabra |
  | `scientist_fredrick` (applied) | 53 | Magnezone, Alakazam, Castform |
  | `scientist_darrius` (applied) | 53 | Porygon2, Electrode, Ditto |

### 4. Regular trainers, in batches per badge
Gym trainers, routes, caves and Galactic grunts between two badges form one batch, reviewed as one table.

#### Before Roark (cap 17, applied, not tested in game)

- Two Pokemon each, three for Kaitlin (she had four) and the gym trainers. Levels follow RP, from 7 on Route 202 to 13-14 in the gym.
- Rosters start from ours, then RP's, then Pokemon no trainer used yet. Dialogue is respected: Michael keeps Kricketot and Zubat, Dallas keeps Shinx,
  Tyler keeps Magikarp, and Samantha's Pokemon hold no Berry.
- Smogon's Gen 4 Little Cup sets and usage stats (downloaded from `pkmn/smogon`) guided the moves. Their strongest moves, such as Earthquake and Close Combat, are left out
  this early, so `check.py --warnings` suggests stronger ones.
- Logan's Burmy became Weedle: Burmy only knows Protect before Lv10, and its Tackle was illegal.
- Wurmple, Silcoon and Cascoon are here because the next batch dropped them from their only trainers. They took one Bidoof, Shinx and Starly slot.
- Weedle and Magikarp have only two useful moves at this level, and Wurmple three. IVs run from 0 to 8, and 18-20 in the gym.

| Area | Trainer | Team |
|---|---|---|
| Route 202 | `lass_natalie` | **Wurmple** 7: Tackle, Poison Sting, String Shot<br>**Sentret** 7: Scratch, Quick Attack, Defense Curl, Charm |
| Route 202 | `youngster_logan` | **Weedle** 7: Poison Sting, String Shot<br>**Zigzagoon** 7: Tackle, Growl, Tail Whip, Pursuit |
| Route 202 | `youngster_tristan` | **Pidgey** 7: Tackle, Air Cutter, Pursuit, Foresight<br>**Starly** 7: Tackle, Quick Attack, Growl, Astonish |
| Trainers' School | `school_kid_harrison` | **Cascoon** 8: Tackle, Poison Sting, String Shot, Harden<br>**Teddiursa** 8: Scratch, Lick, Metal Claw, Fake Tears |
| Trainers' School | `school_kid_christine` | **Bidoof** 8: Tackle, Rollout, Defense Curl, Growl<br>**Staryu** 8: Water Gun, Icy Wind, Swift, Harden |
| Route 204 South | `lass_samantha` | **Budew** 9: Absorb, Growth, Swift, Cotton Spore<br>**Bellsprout** 9: Vine Whip, Growth, Leech Life, Tickle |
| Route 204 South | `lass_sarah` | **Nidoran♀** 9: Scratch, Double Kick, Tail Whip, Charm<br>**Silcoon** 9: Tackle, Poison Sting, String Shot, Harden |
| Route 204 South | `youngster_tyler` | **Poliwag** 9: Bubble, Hypnosis, Mud Shot, Water Sport<br>**Magikarp** 11: Splash, Bounce |
| Route 203 | `lass_kaitlin` | **Cubone** 9: Bone Club, Double Kick, Growl, Tail Whip<br>**Ledyba** 9: Comet Punch, Bug Bite, Supersonic, Encore<br>**Abra** 9: Smelling Salt, Charge Beam, Encore, Barrier |
| Route 203 | `youngster_michael` | **Kricketot** 10: Uproar, Endeavor, Growl, Bide<br>**Zubat** 10: Leech Life, Gust, Astonish, Supersonic |
| Route 203 | `lass_madeline` | **Sunkern** 10: Mega Drain, Leech Seed, Growth, Encore<br>**Psyduck** 10: Water Gun, Confuse Ray, Scratch, Tail Whip |
| Route 203 | `youngster_dallas` | **Sandshrew** 10: Rapid Spin, Rollout, Defense Curl, Metal Claw<br>**Shinx** 10: Thunder Fang, Ice Fang, Quick Attack, Leer |
| Route 203 | `youngster_sebastian` | **Makuhita** 10: Arm Thrust, Vital Throw, Bullet Punch, Tackle<br>**Machop** 10: Karate Chop, Low Kick, Focus Energy, Leer |
| Oreburgh Gate | `camper_curtis` | **Seedot** 11: Bullet Seed, Quick Attack, Leech Seed, Growth<br>**Diglett** 12: Magnitude, Rock Tomb, Sucker Punch, Scratch |
| Oreburgh Gate | `picnicker_diana` | **Whismur** 11: Uproar, Astonish, Icy Wind, Pound<br>**Wooper** 11: Water Gun, Mud Shot, Double Kick, Tail Whip |
| Oreburgh Mine | `worker_colin` | **Geodude** 12: Rock Throw, Rollout, Defense Curl, Tackle<br>**Machop** 12: Karate Chop, Rock Tomb, Bullet Punch, Payback |
| Oreburgh Mine | `worker_mason` | **Phanpy** 12: Take Down, Rock Tomb, Ice Shard, Flail<br>**Aron** 12: Rock Tomb, Headbutt, Screech, Harden |
| Oreburgh Gym | `youngster_jonathon` | **Omanyte** 13 (Modest): Bubble Beam, Ancient Power, Icy Wind, Bite<br>**Kabuto** 13 (Hasty): Waterfall, Rock Tomb, Mud Shot, Knock Off<br>**Geodude** 13 (Adamant): Rock Tomb, Fire Punch, Mega Punch, Sucker Punch |
| Oreburgh Gym | `youngster_darius` | **Onix** 14 (Jolly): Stealth Rock, Rock Blast, Iron Head, Screech<br>**Solrock** 14 (Jolly): Rock Tomb, Smelling Salt, Fire Spin, Secret Power<br>**Rhyhorn** 14 (Jolly): Magnitude, Rock Tomb, Stomp, Fire Fang |

#### Between Roark and Gardenia (cap 26)

- **Roark to Gardenia (cap 26, applied, not tested in game).** Rosters start from RP's and keep each trainer's own Pokemon where
  it fits. Sets start from Smogon's Gen 4 sets, with weaker moves on the early routes. IVs are 4 on routes and 18-21 in the gym.
  Cheryl and Lucas/Dawn (Jubilife) are partners, so they have no moves that hit the player's Pokemon.
- The last 14 Pokemon without a trainer were added here as a third team member: 12 in the table below, and Pineco and Kakuna
  with the Valley Windworks grunts, as in RP. They are low evolution stages, so they fit best before Gardenia. Removing one leaves
  it without a trainer again (rule 11).

  | Trainer | Level | Pokemon |
  |---|---|---|
  | `bug_catcher_brandon` (applied) | 16 | Butterfree, Kricketune, Caterpie |
  | `aroma_lady_taylor` (applied) | 16 | Cherubi, Shroomish, Oddish |
  | `twins_liv_and_liz` (applied) | 16 | Plusle, Minun |
  | `camper_jacob` (applied) | 18 | Ponyta, Mareep, Charmander |
  | `picnicker_siena` (applied) | 17 | Pachirisu, Furret, Cyndaquil |
  | `hiker_daniel` (applied) | 17 | Geodude, Diglett, Numel |
  | `hiker_nicholas` (applied) | 18 | Onix, Shellos, Mudkip |
  | `battle_girl_kelsey` (applied) | 18 | Machop, Mankey, Torchic |
  | `aroma_lady_elizabeth` (applied) | 18 | Chikorita, Bulbasaur |
  | `camper_zackary` (applied) | 18 | Aipom, Slakoth, Nidoran♂ |
  | `picnicker_karina` (applied) | 18 | Piplup, Chimchar, Treecko |
  | `bug_catcher_jack` (applied) | 19 | Beautifly, Paras, Surskit |
  | `bug_catcher_phillip` (applied) | 19 | Dustox, Combee, Beedrill |
  | `bug_catcher_donald` (applied) | 19 | Nincada, Volbeat, Metapod |
  | `lass_briana` (applied) | 19 | Buneary, Marill, Lotad |
  | `psychic_elijah` (applied) | 19 | Baltoy, Spoink |
  | `psychic_lindsey` (applied) | 19 | Natu, Kadabra |
  | `psychic_kody` (applied) | 19 | Mime Jr, Meditite |
  | `psychic_rachael` (applied) | 19 | Chingling, Psyduck, Vulpix |
  | `cheryl_eterna_forest` (applied) | 20 | Chansey, Drifloon |
  | `fisherman_andrew` (applied) | 20 | Magikarp, Feebas, Magikarp |
  | `fisherman_joseph` (applied) | 20 | Goldeen, Poliwag, Corphish |
  | `fisherman_zachary` (applied) | 21 | Krabby, Finneon, Totodile |
  | `bird_keeper_alexandra` (applied) | 21 | Pidgeotto, Swablu, Noctowl |
  | `ninja_boy_zach` (applied) | 21 | Zubat, Skorupi, Zubat |
  | `hiker_louis` (applied) | 21 | Geodude, Slugma, Beldum |
  | `aroma_lady_jenna` (applied) | 22 | Gloom, Ivysaur, Weepinbell |
  | `lass_caroline` (applied) | 22 | Exeggcute, Lombre, Grovyle |
  | `aroma_lady_angela` (applied) | 22 | Skiploom, Bayleef, Roselia |
  | `beauty_lindsay` (applied) | 23 | Sunflora, Tangela, Roselia |
  | `lucas_jubilife_city_...`, `dawn_jubilife_city_...` (applied) | 15 | Turtwig, Chimchar or Piplup |

#### Between Gardenia and Fantina (applied, not tested in game)

52 trainers under the cap of 33. Routes and caves rise from about 25 to 29, and the gym is 29-30.

| Trainer | Pokemon |
|---|---|
| **Route 206** | |
| `cyclist_axel` | Elekid 25, Pikachu 26 |
| `cyclist_james` | Flaaffy 25, Ponyta 26 |
| `cyclist_john` | Staravia 25, Farfetchd 26 |
| `cyclist_ryan` | Growlithe 25, Luxio 26 |
| `cyclist_megan` | Staravia 25, Swellow 26 |
| `cyclist_nicole` | Pidgeotto 25, Doduo 25, Staravia 26 |
| `cyclist_kayla` | Voltorb 24, Electrike 25, Pikachu 26 |
| `cyclist_rachel` | Ponyta 25, Jolteon 26 |
| `hiker_theodore` | Numel 26, Onix 26 |
| **Route 207** | |
| `youngster_austin` | Luxio 26, Lombre 26, Gligar 27 |
| `camper_anthony` | Trapinch 26, Charmeleon 26, Monferno 27 |
| `picnicker_lauren` | Smoochum 26, Grovyle 26, Pachirisu 27 |
| `hiker_kevin` | Dunsparce 26, Graveler 27 |
| `hiker_justin` | Baltoy 26, Nosepass 26, Sandslash 27 |
| `battle_girl_helen` | Machop 26, Meditite 26, Hariyama 27 |
| **Wayward Cave** | |
| `camper_diego` | Nidorino 27, Aipom 28 |
| `camper_parker` | Volbeat 27, Linoone 27, Floatzel 28 |
| `collector_terry` | Larvitar 27, Bagon 27, Gabite 28 |
| `ruin_maniac_gerald` | Bronzor 27, Omanyte 27, Cubone 28 |
| `lass_cassidy` | Eevee 27, Lopunny 28 |
| `hiker_reginald` | Graveler 27, Dugtrio 28 |
| `hiker_lorenzo` | Aron 27, Rhyhorn 28 |
| `picnicker_tori` | Nidorina 27, Psyduck 28 |
| `picnicker_ana` | Furret 27, Illumise 27, Noctowl 28 |
| `youngster_wayne` | Staravia 27, Raticate 27, Shellos 28 |
| `mira_wayward_cave` | Togetic 27, Porygon2 27, Kadabra 28 |
| **Route 208** | |
| `hiker_robert` | Nosepass 27, Marowak 28 |
| `hiker_jonathan` | Hippopotas 28, Onix 28 |
| `black_belt_kyle` | Hitmonchan 28, Machoke 28 |
| `aroma_lady_hannah` | Sunflora 27, Vespiquen 27, Roselia 28 |
| `artist_william` | Smeargle 27, Mime Jr 27, Sudowoodo 28 |
| **Hearthome Gym** | |
| `youngster_donny` | Drifloon 29, Haunter 29 |
| `school_kid_mackenzie` | Shuppet 29, Drifloon 29 |
| `school_kid_chance` | Duskull 29, Marowak 29 |
| `lass_molly` | Duskull 29, Misdreavus 30 |
| `ace_trainer_allen` | Sableye 29, Shedinja 29, Haunter 30 |
| `ace_trainer_catherine` | Rotom 29, Misdreavus 29, Froslass 30 |
| **Route 212 North** | |
| `rich_boy_jason` | Azumarill 29, Prinplup 29 |
| `lady_melissa` | Jumpluff 28, Cherrim 29 |
| `gentleman_jeremy` | Stantler 28, Persian 29 |
| `socialite_reina` | Delcatty 29, Roselia 29 |
| `policeman_bobby` | Noctowl 28, Machoke 29 |
| `policeman_alex` | Machoke 28, Manectric 29 |
| `policeman_dylan` | Noctowl 28, Arcanine 29 |
| `policeman_caleb` | Machoke 28, Granbull 29 |
| **Pokemon Center daily trainers** | |
| `idol_grace` | Wigglytuff 27, Clefairy 27 |
| `reporter_kinsey` | Luxio 27, Drifloon 27 |
| `cameraman_tevin` | Machop 27, Mr Mime 27 |
| `clown_lee` | Mime Jr 27, Spinda 27 |
| `interviewers_roxy_and_oli` | Magnemite 27, Kirlia 27 |
| `guitarist_arturo` | Loudred 27, Kricketune 27 |
| `poke_kid_ariel` | Plusle 26, Minun 26, Pikachu 27 |

- Sets start from Smogon's Gen 4 sets and usage data, swapped for what each Pokemon can learn by its level here.
- `lady_melissa` is a sun team: Jumpluff sets up Sunny Day for Cherrim, so she has `AI_FLAG_WEATHER`.
- `mira_wayward_cave` is the player's partner, so she has no moves that hit the player's Pokemon.
- The Pokemon Center daily trainers are here because their first battle unlocks at Route 207.
- `camper_drew` and `picnicker_cheyenne` only stand in the unused Diamond/Pearl version of the gym, so they were left alone.

#### Between Fantina and Maylene (cap 39)

- **Trainers between Fantina and Maylene (proposed teams, applied, not tested in game):** 43 trainers. Route trainers are
  Lv32-35 with IVs of 10, aces and the mansion's hosts have IVs of 14-20, and gym trainers are Lv35-36 with IVs of 19-24 and chosen natures.
  - Heracross is gone from Collector Fernando and Black Belt Jeffery (rule 12).
  - Each of the mansion's five maids has one Pokemon with no healing or held item. The player must beat all five in exactly 5 to 9
    turns in total, so bigger teams would make that impossible.
  - Breeders Albert, Jennifer and Amber have four baby Pokemon each; everyone else keeps to the 1-3 above (rule 2).
  - Twins, couples and Belle & Pa stay at one Pokemon each, as in RP.

  | Area | Trainer | Level | Pokemon |
  |---|---|---|---|
  | Route 209 | `breeder_albert` | 32 | Tyrogue, Chingling, Mime Jr, Bonsly |
  | Route 209 | `breeder_jennifer` | 32 | Azurill, Budew, Igglybuff, Smoochum |
  | Route 209 | `poke_kid_danielle` | 33 | Pichu, Pikachu, Raichu |
  | Route 209 | `cowgirl_shelley` | 33 | Stantler, Ponyta |
  | Route 209 | `jogger_raul` | 33 | Staravia, Floatzel |
  | Route 209 | `jogger_richard` | 33 | Manectric, Dodrio |
  | Route 209 | `young_couple_ty_and_sue` | 33 | Volbeat, Illumise |
  | Route 209 | `twins_emma_and_lil` | 33 | Vaporeon, Flareon |
  | Lost Tower | `roughneck_kirby` | 33 | Clefable, Cubone |
  | Lost Tower | `pokefan_leonard` | 33 | Pachirisu, Minun, Plusle |
  | Lost Tower | `pokefan_rebekah` | 33 | Clefairy, Wailmer, Sudowoodo |
  | Lost Tower | `youngster_oliver` | 33 | Whiscash, Chatot, Mothim |
  | Lost Tower | `belle_and_pa_beth_and_bob` | 34 | Ponyta, Flaaffy |
  | Lost Tower | `young_couple_mike_and_nat` | 34 | Murkrow, Misdreavus |
  | Solaceon Ruins | `ruin_maniac_karl` | 34 | Baltoy, Unown, Graveler |
  | Route 210 South | `twins_teri_and_tia` | 34 | Furret, Linoone |
  | Route 210 South | `breeder_kahlil` | 34 | Riolu, Elekid, Munchlax |
  | Route 210 South | `breeder_amber` | 34 | Mantyke, Magby, Togepi, Wynaut |
  | Route 210 South | `belle_and_pa_ava_and_matt` | 34 | Tauros, Miltank |
  | Route 210 South | `rancher_marco` | 34 | Donphan, Ponyta |
  | Route 210 South | `jogger_wyatt` | 34 | Ledian, Electrode |
  | Route 210 South | `collector_fernando` | 34 | Omanyte, Kecleon, Dragonair |
  | Route 210 South | `collector_edwin` | 34 | Vespiquen, Shelgon, Munchlax |
  | Route 210 South | `waitress_kati` | 34 | Clefable, Miltank |
  | Route 215 | `black_belt_gregory` | 35 | Primeape, Hitmonchan |
  | Route 215 | `black_belt_nathaniel` | 35 | Hitmontop, Croagunk, Machoke |
  | Route 215 | `black_belt_derek` | 35 | Combusken, Hitmonlee |
  | Route 215 | `jogger_scott` | 35 | Growlithe, Staraptor |
  | Route 215 | `jogger_craig` | 35 | Luxray, Swellow |
  | Route 215 | `ruin_maniac_calvin` | 35 | Kabuto, Marowak, Rampardos |
  | Route 215 | `ace_trainer_dennis` | 35 | Gligar, Gyarados, Drifblim |
  | Route 215 | `ace_trainer_maya` | 35 | Roserade, Lickitung, Gardevoir |
  | Veilstone Gym | `black_belt_colby` | 35 | Meditite, Croagunk, Machoke |
  | Veilstone Gym | `black_belt_darren` | 35 | Machoke, Breloom, Primeape |
  | Veilstone Gym | `black_belt_rafael` | 35 | Hitmontop, Hitmonlee, Hitmonchan |
  | Veilstone Gym | `black_belt_jeffery` | 36 | Hariyama, Poliwrath, Gallade |
  | Pokemon Mansion | `maid_belinda` | 33 | Clefairy |
  | Pokemon Mansion | `maid_sophie` | 33 | Jigglypuff |
  | Pokemon Mansion | `maid_emily` | 34 | Delcatty |
  | Pokemon Mansion | `maid_elena` | 34 | Togetic |
  | Pokemon Mansion | `maid_clare` | 35 | Clefable |
  | Pokemon Mansion | `rich_boy_liam` | 35 | Persian, Chansey |
  | Pokemon Mansion | `lady_celeste` | 35 | Milotic, Chansey |

#### Between Maylene and Wake (cap 44)

- **Trainers between Maylene and Wake (applied, not tested in game):** 54 trainers, plus Lucas or Dawn in Veilstone. Route trainers are Lv37-40 with IVs of 12-16,
  Rangers and Veteran Emanuel have IVs of 15-20, and gym trainers are Lv41 with IVs of 20-25 and chosen natures.
  - Rosters start from RP's and ours, and sets from Smogon's Gen 4 sets. Pokemon no trainer used yet fill the rest, mostly Water types.
  - Burmy is with Beauty Devon, next to one Wormadam of each cloak. Happiny and Ralts are with Breeder Kaylee. Both trainers have four Pokemon; everyone else keeps to 2-3.
  - The restaurant trainers fight in pairs, two against one. Their moves never hit their partner: no Surf, Earthquake or Explosion.
    Meredith's Discharge is the exception, because Esteban's Quagsire is immune to it and his Lanturn is healed by it.
  - Lucas or Dawn is the player's partner in Veilstone, so they have no moves that hit the player's Pokemon.
  - It rains on Route 212 South on 365 days of the year, and battles there start in rain. Its teams use that: Thunder instead of Thunderbolt, Swift Swim, and no Fire attacks.
  - Swimmers Sheltin, Evan, Haley and Mary and Sailor Paul on Route 213 need Surf, which the player only gets after Wake. They are Lv45-46, under the cap of 53,
    and count as stage 5 in `areas.json`.

  | Area | Trainer | Level | Pokemon |
  |---|---|---|---|
  | Veilstone City | `lucas_veilstone_city_turtwig`, `dawn_veilstone_city_turtwig` | 38 | Clefable, Kadabra, Empoleon |
  | Veilstone City | `lucas_veilstone_city_chimchar`, `dawn_veilstone_city_chimchar` | 38 | Clefable, Kadabra, Torterra |
  | Veilstone City | `lucas_veilstone_city_piplup`, `dawn_veilstone_city_piplup` | 38 | Clefable, Kadabra, Infernape |
  | Route 214 | `psychic_abigail` | 37-39 | Kirlia, Chimecho, Girafarig |
  | Route 214 | `pi_carlos` | 38-39 | Seaking, Dugtrio |
  | Route 214 | `collector_brady` | 38 | Yanma, Tropius, Kangaskhan |
  | Route 214 | `beauty_devon` | 37-38 | Burmy, Wormadam (Plant), Wormadam (Sandy), Wormadam (Trash) |
  | Route 214 | `ruin_maniac_bryan` | 38 | Anorith, Lileep, Aerodactyl |
  | Route 214 | `psychic_mitchell` | 38-39 | Dusclops, Grumpig, Kadabra |
  | Route 214 | `collector_jamal` | 39 | Porygon, Lapras |
  | Route 214 | `ruin_maniac_ronald` | 39 | Bastiodon, Relicanth |
  | Route 214 | `collector_douglas` | 38 | Jolteon, Vaporeon, Flareon |
  | Seven Stars Restaurant | `artist_ismael` | 39 | Smeargle, Kricketune |
  | Seven Stars Restaurant | `beauty_harley` | 39 | Golduck, Starmie |
  | Seven Stars Restaurant | `rich_boy_roman` | 39 | Arcanine, Lickilicky |
  | Seven Stars Restaurant | `lady_kylie` | 39 | Vileplume, Clefable |
  | Seven Stars Restaurant | `gentleman_leonardo` | 39 | Chatot, Slowking |
  | Seven Stars Restaurant | `socialite_rebecca` | 39 | Purugly, Persian |
  | Seven Stars Restaurant | `collector_eugene` | 39 | Corsola, Milotic |
  | Seven Stars Restaurant | `aroma_lady_alison` | 39 | Meganium, Roserade |
  | Seven Stars Restaurant | `school_kid_esteban` | 39 | Quagsire, Lanturn |
  | Seven Stars Restaurant | `pokefan_meredith` | 39 | Pachirisu, Raichu |
  | Seven Stars Restaurant | `veteran_emanuel` | 39 | Blaziken, Bronzong |
  | Seven Stars Restaurant | `lass_blythe` | 39 | Lopunny, Chimecho |
  | Seven Stars Restaurant | `cameraman_darryl` | 39 | Magneton, Mr Mime |
  | Seven Stars Restaurant | `reporter_valerie` | 39 | Loudred, Gardevoir |
  | Seven Stars Restaurant | `pi_kendrick` | 39 | Rhyhorn, Ditto |
  | Seven Stars Restaurant | `beauty_gabriella` | 39 | Lumineon, Gorebyss |
  | Seven Stars Restaurant | `scientist_emilio` | 39 | Kadabra, Electrode |
  | Seven Stars Restaurant | `breeder_kaylee` | 39 | Happiny, Cleffa, Ralts, Azumarill |
  | Route 213 | `beauty_cyndy` | 39-40 | Delcatty, Persian, Purugly |
  | Route 213 | `tuber_jared` | 39-40 | Chinchou, Squirtle, Gastrodon |
  | Route 213 | `tuber_chelsea` | 39-40 | Horsea, Seel, Azumarill |
  | Route 213 | `fisherman_kenneth` | 39-40 | Octillery, Sharpedo, Gyarados |
  | Route 213 | `swimmer_sheltin` | 45-46 | Gyarados, Gyarados, Gyarados |
  | Route 213 | `swimmer_evan` | 45-46 | Dewgong, Sharpedo, Golduck |
  | Route 213 | `swimmer_haley` | 45-46 | Corsola, Mantine, Azumarill |
  | Route 213 | `swimmer_mary` | 45-46 | Pelipper, Lumineon, Wailord |
  | Route 213 | `sailor_paul` | 45-46 | Politoed, Tentacruel, Machamp |
  | Route 212 South | `scientist_shaun` | 40 | Magneton, Omastar, Porygon2 |
  | Route 212 South | `parasol_lady_sabrina` | 40 | Castform, Masquerain, Quagsire |
  | Route 212 South | `parasol_lady_alexa` | 39-40 | Politoed, Huntail, Ludicolo |
  | Route 212 South | `fisherman_juan` | 39-40 | Cloyster, Clamperl, Gyarados |
  | Route 212 South | `fisherman_josh` | 39-40 | Luvdisc, Seaking, Octillery |
  | Route 212 South | `fisherman_travis` | 39-40 | Qwilfish, Whiscash, Gyarados |
  | Route 212 South | `collector_dean` | 40 | Umbreon, Espeon, Glaceon |
  | Route 212 South | `policeman_danny` | 39-40 | Noctowl, Mightyena, Machoke |
  | Route 212 South | `scientist_stefano` | 39-40 | Weezing, Kadabra, Muk |
  | Route 212 South | `ranger_taylor` | 40 | Kecleon, Carnivine, Luxray |
  | Route 212 South | `ranger_allison` | 40 | Leafeon, Jynx, Milotic |
  | Route 212 South | `ranger_jeffrey` | 40 | Manectric, Nidoking, Infernape |
  | Pastoria Gym | `tuber_jacky` | 41 | Bibarel, Wartortle, Sealeo |
  | Pastoria Gym | `tuber_caitlyn` | 41 | Dewgong, Marshtomp, Azumarill |
  | Pastoria Gym | `sailor_damian` | 41 | Pelipper, Golduck, Croconaw |
  | Pastoria Gym | `fisherman_erick` | 41 | Lumineon, Kingler, Gyarados |
  | Pastoria Gym | `fisherman_walter` | 41 | Seaking, Lanturn, Whiscash |
  | Pastoria Gym | `sailor_samson` | 41 | Mantine, Gastrodon, Slowbro |

#### Between Wake and Byron (cap 53, applied, not tested in game)

61 trainers: Routes 210 North, 211 East, 218-221, Fuego Ironworks, Iron Island and the Canalave Gym, plus the later-stage trainers
on Route 208, Route 210 South and in Oreburgh Gate. Levels rise from 43-45 on the first routes to 47-48 on Iron Island and 49-50 in the gym.

- Sets start from Renegade Platinum's rosters and Smogon's Gen 4 sets, swapped for what each Pokemon can learn by its level here.
- Three Pokemon each, four for most Ace Trainers and for Zac & Jen's double battle. `fisherman_luc` keeps five ("strength in numbers"),
  and `worker_gary` has five unevolved Steel types, as in RP.
- IVs are about 13 on routes, 18 for Ace Trainers and veterans, and 20-26 with chosen natures in the gym.
- Rain teams with `AI_FLAG_WEATHER`: `fisherman_miguel`, `sailor_skyler`, `tuber_mariel` and `swimmer_jessica`.
  Pelipper and Politoed bring rain with Drizzle, and Ninetales and Torkoal bring sun with Drought.
- `riley_iron_island` is the player's partner, so he has no moves that hit the player's Pokemon.
- Rematches are in phase 5.

| Trainer | Pokemon |
|---|---|
| **Oreburgh Gate** | |
| `veteran_grant` | Golem 44, Staraptor 44, Lucario 44 |
| **Route 208** | |
| `fisherman_cody` | Barboach 44, Whiscash 44, Gyarados 44 |
| **Route 210 South** | |
| `ninja_boy_brennan` | Crobat 43, Ninjask 43, Drapion 43 |
| `ninja_boy_bruce` | Sableye 43, Shiftry 43, Skuntank 43 |
| `ninja_boy_fabian` | Ariados 43, Scyther 43, Toxicroak 43 |
| **Route 210 North** | |
| `ace_trainer_alyssa` | Ambipom 44, Girafarig 44, Starmie 44, Torterra 44 |
| `ace_trainer_ernest` | Probopass 44, Xatu 44, Scyther 44, Luxray 44 |
| `bird_keeper_brianna` | Skarmory 43, Pidgeot 43, Noctowl 44 |
| `black_belt_adam` | Ursaring 44, Blaziken 44, Machamp 44 |
| `double_team_zac_and_jen` | Raichu 44, Gyarados 44, Typhlosion 44, Victreebel 44 |
| `dragon_tamer_patrick` | Altaria 43, Vibrava 43, Dragonair 43, Gabite 44 |
| `ninja_boy_davido` | Ninetales 43, Mothim 43, Kecleon 43 |
| `ninja_boy_joel` | Spinda 43, Golbat 43, Drapion 43 |
| `ninja_boy_nathan` | Dustox 43, Swalot 43, Skuntank 43 |
| `veteran_brian` | Tangrowth 44, Rapidash 44, Floatzel 44 |
| **Route 211 East** | |
| `bird_keeper_katherine` | Fearow 44, Dodrio 44, Noctowl 45 |
| `black_belt_sean` | Medicham 44, Primeape 44, Toxicroak 44 |
| `ninja_boy_nick` | Yanmega 44, Ninjask 44, Toxicroak 44 |
| `ruin_maniac_harry` | Bronzong 44, Aerodactyl 44, Cradily 44 |
| **Route 218** | |
| `fisherman_luc` | Remoraid 44, Remoraid 44, Octillery 45, Crawdaunt 45, Gyarados 45 |
| `fisherman_miguel` | Clamperl 45, Huntail 45, Gorebyss 45 |
| `guitarist_tony` | Kricketune 45, Magneton 45, Exploud 45 |
| `sailor_skyler` | Mantine 45, Omastar 45, Kabutops 45 |
| **Fuego Ironworks** | |
| `worker_conrad` | Magcargo 45, Rapidash 45, Magmortar 46 |
| `worker_dillan` | Magmar 45, Machoke 45, Machamp 46 |
| `worker_holden` | Torkoal 45, Magneton 45, Steelix 46 |
| **Route 219** | |
| `tuber_mariel` | Horsea 45, Buizel 45, Azumarill 45 |
| `tuber_trenton` | Chinchou 45, Gastrodon 45, Tentacruel 45 |
| **Route 220** | |
| `swimmer_adrian` | Tentacruel 46, Octillery 46, Slowking 46 |
| `swimmer_claire` | Dewgong 46, Floatzel 46, Blastoise 46 |
| `swimmer_erica` | Cloyster 46, Lumineon 46, Corsola 46 |
| `swimmer_erik` | Politoed 46, Lanturn 46, Tentacruel 46 |
| `swimmer_jessica` | Luvdisc 46, Seadra 46, Seaking 46 |
| `swimmer_katelyn` | Seaking 46, Medicham 46, Starmie 46 |
| `swimmer_vincent` | Pelipper 46, Gastrodon 46, Wailord 46 |
| **Route 221** | |
| `ace_trainer_jake` | Claydol 47, Girafarig 47, Charizard 47, Absol 47 |
| `ace_trainer_shannon` | Lopunny 47, Vileplume 47, Azumarill 47, Nidoqueen 47 |
| `collector_ivan` | Kangaskhan 47, Blissey 47, Togekiss 47 |
| `fisherman_cory` | Qwilfish 47, Lumineon 47, Kingler 47 |
| `swimmer_dillon` | Floatzel 47, Lapras 47, Swampert 47 |
| `swimmer_vanessa` | Ludicolo 47, Golduck 47, Feraligatr 47, Milotic 47 |
| **Iron Island** | |
| `ace_trainer_brenda` | Lopunny 48, Leafeon 48, Medicham 48, Gardevoir 48 |
| `ace_trainer_jonah` | Hippowdon 48, Armaldo 48, Cradily 48, Quagsire 48 |
| `battle_girl_tyler` | Hitmontop 48, Primeape 48, Medicham 48 |
| `black_belt_kendal` | Hariyama 48, Poliwrath 48, Toxicroak 48 |
| `camper_lawrence` | Ambipom 47, Quilava 47, Floatzel 47 |
| `hiker_damon` | Probopass 47, Pupitar 47, Steelix 48 |
| `hiker_maurice` | Sandslash 47, Golem 47, Rhydon 48 |
| `picnicker_summer` | Fearow 47, Meganium 47, Raichu 47 |
| `riley_iron_island` | Lucario 49, Absol 48, Metagross 48 |
| `worker_braden` | Camerupt 47, Electivire 47, Steelix 48 |
| `worker_brendon` | Graveler 47, Magneton 47, Machamp 47 |
| `worker_noel` | Metang 47, Donphan 47, Magnezone 48 |
| `worker_quentin` | Golem 47, Machoke 47, Lairon 47 |
| **Canalave Gym** | |
| `ace_trainer_breanna` | Skarmory 50, Bronzong 50, Wormadam (Trash) 50, Mawile 50 |
| `ace_trainer_cesar` | Empoleon 50, Scizor 50, Metagross 50 |
| `black_belt_david` | Steelix 50, Machamp 50, Lucario 50 |
| `black_belt_ricky` | Bastiodon 50, Aggron 50, Steelix 50 |
| `worker_gary` | Bronzor 49, Shieldon 49, Magnemite 49, Aron 49, Beldum 49 |
| `worker_gerardo` | Forretress 49, Probopass 49, Magnezone 49 |
| `worker_jackson` | Magneton 49, Lairon 49, Metang 49 |

#### Between Byron and Candice (cap 56, applied, not tested in game)

24 trainers. Route trainers are Lv50-52 with IVs of 12-20, and gym trainers are Lv52-53 with IVs of 18-26 and chosen natures.
The Galactic fights at Lakes Valor and Verity in the same stretch were done in phase 3.

- **It hails in every outdoor battle here**, because Routes 216 and 217 have snowy weather. Blizzard never misses, Ice types get 50% more
  Defence, and everyone else loses HP each turn. Pokemon that aren't Ice types carry no Focus Sash on these routes, since hail breaks it.
  `check.py --warnings` doesn't know about route weather, so it suggests Ice Beam over Blizzard for three of them.
- The gym has no weather of its own. Its Blizzard users have a teammate, or themselves, with Snow Warning (Abomasnow, Froslass, Jynx).
- Rosters keep each trainer's own Pokemon where it fits, then take RP's. Sets start from Smogon's Gen 4 sets.
- Dialogue is respected: Blake, whose nemesis is the cold, has a Flygon with a Yache Berry; Dalton's burning heart is Magmortar;
  Edward asks if you're a novice, midlevel or an expert, and has Swinub, Piloswine and Weavile.
- Seel and Quilava had no trainer before this, and Swinub and Snover would have lost theirs. They stay unevolved, so they are the weak
  spots on their teams.

| Area | Trainer | Level | Pokemon |
|---|---|---|---|
| Route 216 | `skier_bradley` | 50 | Castform, Piloswine, Glalie |
| Route 216 | `skier_edward` | 50 | Swinub, Piloswine, Weavile |
| Route 216 | `skier_kaitlyn` | 50 | Abomasnow, Delibird, Lapras |
| Route 216 | `skier_andrea` | 50 | Abomasnow, Cloyster, Froslass |
| Route 216 | `black_belt_philip` | 51 | Hariyama, Poliwrath, Machamp |
| Route 216 | `ace_trainer_blake` | 51 | Ambipom, Porygon2, Flygon |
| Route 216 | `ace_trainer_garrett` | 51 | Dusclops, Mr Mime, Shiftry, Scizor |
| Route 216 | `ace_trainer_laura` | 51 | Tropius, Swellow, Togekiss |
| Route 216 | `ace_trainer_maria` | 51 | Sudowoodo, Quilava, Golduck |
| Route 217 | `skier_shawn` | 51 | Snover, Walrein, Abomasnow |
| Route 217 | `skier_lexie` | 51 | Dewgong, Piloswine, Glaceon |
| Route 217 | `skier_madison` | 51 | Froslass, Glaceon, Jynx |
| Route 217 | `skier_bjorn` | 51-52 | Donphan, Weavile, Mamoswine |
| Route 217 | `ninja_boy_matthew` | 51 | Ninjask, Kecleon, Crobat |
| Route 217 | `ninja_boy_ethan` | 51 | Venomoth, Crobat, Drapion |
| Route 217 | `black_belt_luke` | 51-52 | Toxicroak, Machamp, Lucario |
| Route 217 | `ace_trainer_dalton` | 52 | Venusaur, Electivire, Kingdra, Magmortar |
| Route 217 | `ace_trainer_olivia` | 52 | Lopunny, Seaking, Altaria, Gardevoir |
| Snowpoint Gym | `ace_trainer_brenna` | 52-53 | Abomasnow, Cloyster, Lapras |
| Snowpoint Gym | `ace_trainer_savannah` | 52-53 | Jynx, Seel, Dewgong, Glalie |
| Snowpoint Gym | `ace_trainer_sergio` | 52-53 | Abomasnow, Mamoswine, Weavile |
| Snowpoint Gym | `ace_trainer_alicia` | 52-53 | Sealeo, Weavile, Walrein |
| Snowpoint Gym | `ace_trainer_anton` | 52-53 | Froslass, Piloswine, Glalie |
| Snowpoint Gym | `ace_trainer_isaiah` | 52-53 | Abomasnow, Delibird, Glaceon, Mamoswine |

#### Between Candice and Volkner (cap 62)

- **Trainers between Candice and Volkner (applied, not tested in game):** 21 trainers. Route trainers are Lv57-58 with IVs of 15,
  and gym trainers are Lv58-59 with IVs of 20-25 and chosen natures. The Galactic fights in this part were already done.
  - Rosters start from RP's and keep each trainer's own Pokemon where it fits. Sets start from Smogon's Gen 4 sets and usage data.
  - Fisherman Alec and Ace Trainer Zachery are rain teams: their lead sets up Rain Dance, so they have `AI_FLAG_WEATHER`.
    Sailor Luther's Pelipper brings rain with Drizzle.
  - Only Electric types in the gym, like Volkner. Several hold a Shuca Berry against Ground moves.
  - Hiker Alexander stands on Route 208, but `areas.json` counts him as met after Candice (his old team was Lv38-40).
  - Janet's Ditto knows only Transform.

  | Area | Trainer | Level | Pokemon |
  |---|---|---|---|
  | Route 208 | `hiker_alexander` | 57 | Golem, Exploud, Magcargo, Probopass |
  | Route 222 | `fisherman_brett` | 57 | Qwilfish, Lumineon, Milotic |
  | Route 222 | `fisherman_alec` | 57 | Gorebyss, Huntail, Gyarados |
  | Route 222 | `fisherman_george` | 57 | Cloyster, Relicanth, Gyarados |
  | Route 222 | `fisherman_cole` | 58 | Seaking, Sharpedo, Kingdra |
  | Route 222 | `sailor_luther` | 57 | Pelipper, Kingler, Poliwrath, Gastrodon |
  | Route 222 | `sailor_marc` | 58 | Mantine, Machamp, Lapras |
  | Route 222 | `tuber_conner` | 57 | Omastar, Octillery, Starmie |
  | Route 222 | `tuber_holly` | 57 | Dewgong, Floatzel, Azumarill |
  | Route 222 | `beauty_nicola` | 57 | Meganium, Lopunny, Flareon |
  | Route 222 | `rich_boy_trey` | 58 | Luxray, Linoone, Sceptile |
  | Route 222 | `policeman_thomas` | 58 | Noctowl, Machamp, Arcanine |
  | Route 222 | `poke_kid_janet` | 57 | Ditto, Raichu, Pikachu |
  | Sunyshore Gym | `school_kid_tiera` | 58 | Pachirisu, Minun, Plusle |
  | Sunyshore Gym | `poke_kid_meghan` | 58 | Pichu, Raichu, Pikachu |
  | Sunyshore Gym | `school_kid_forrest` | 58 | Magneton, Rotom, Electabuzz |
  | Sunyshore Gym | `guitarist_jerry` | 58 | Luxray, Electabuzz, Ampharos |
  | Sunyshore Gym | `guitarist_preston` | 58 | Luxray, Manectric, Magnezone |
  | Sunyshore Gym | `guitarist_lonnie` | 58 | Electrode, Raichu, Electabuzz |
  | Sunyshore Gym | `ace_trainer_zachery` | 59 | Electrode, Manectric, Ampharos, Magnezone |
  | Sunyshore Gym | `ace_trainer_destiny` | 59 | Raichu, Lanturn, Luxray, Jolteon |

#### Between Volkner and the League (cap 72, applied, not tested in game)

27 trainers: Route 223 and Victory Road, up to the League entrance. The eastern part of Victory Road opens after the first League
win, so it belongs to the post-game group. The rival's fight before the Elite Four was done in phase 3.

- Route 223 is Lv63-64 with IVs of 15-17, and Victory Road is Lv66-68 with IVs of 18-21. Within those ranges, the IV that gives the
  most useful nature was picked.
- Rosters start from Renegade Platinum's and keep our Pokemon or their evolutions where they fit. Sets start from Smogon's Gen 4 sets
  and usage data. RP has one Lv61 Pokemon for Cassandra, Ricardo and Troy; here they have full teams.
- Three Pokemon each on Route 223, four for Zachariah, Ricardo and Colton. Four each on Victory Road, where RP uses four or five.
- Tentacool (Ricardo) and Wingull (Colton) would have lost their only trainer. They stay unevolved as extra fourth members, so they
  are the weak spots on their teams.
- Neither area has weather. Lumineon sets up rain for Miranda (`AI_FLAG_WEATHER`), Pelipper brings it with Drizzle for Colton and
  Zachariah, and Ninetales brings sun with Drought for Jo & Pat.
- Paige and Colton face each other across the same row, so they can battle together. Neither has a move that hits a partner, and the
  same goes for the two double teams.
- Dialogue is respected: Bryce sees the future, so his Espeon has Future Sight. Ondrej wonders how to teach the strongest Dragon move,
  so none of his Pokemon knows Draco Meteor.

| Area | Trainer | Level | Pokemon |
|---|---|---|---|
| Route 223 | `swimmer_wesley` | 63 | Floatzel, Sharpedo, Tentacruel |
| Route 223 | `swimmer_ricardo` | 64 | Tentacruel, Swampert, Dewgong, Tentacool |
| Route 223 | `swimmer_francisco` | 63 | Relicanth, Golduck, Poliwrath |
| Route 223 | `swimmer_colton` | 64 | Pelipper, Octillery, Feraligatr, Wingull |
| Route 223 | `swimmer_troy` | 64 | Gyarados, Walrein, Crawdaunt |
| Route 223 | `swimmer_oscar` | 63 | Mantine, Blastoise, Whiscash |
| Route 223 | `swimmer_miranda` | 64 | Lumineon, Cloyster, Kingdra |
| Route 223 | `swimmer_aubree` | 63 | Bibarel, Azumarill, Quagsire |
| Route 223 | `swimmer_paige` | 63 | Azumarill, Slowbro, Gorebyss |
| Route 223 | `swimmer_crystal` | 63 | Seaking, Wailord, Corsola |
| Route 223 | `swimmer_cassandra` | 64 | Lumineon, Vaporeon, Milotic |
| Route 223 | `swimmer_gabrielle` | 63 | Golduck, Lapras, Starmie |
| Route 223 | `sailor_zachariah` | 64 | Pelipper, Machamp, Gastrodon, Kingler |
| Victory Road | `psychic_bryce` | 66 | Gengar, Gardevoir, Exeggutor, Espeon |
| Victory Road | `psychic_valencia` | 66 | Dusknoir, Chimecho, Grumpig, Absol |
| Victory Road | `veteran_edgar` | 68 | Tangrowth, Porygon-Z, Typhlosion, Empoleon |
| Victory Road | `veteran_clayton` | 68 | Staraptor, Pinsir, Electivire, Lickilicky |
| Victory Road | `dragon_tamer_ondrej` | 67 | Altaria, Kingdra, Charizard, Salamence |
| Victory Road | `dragon_tamer_clinton` | 67 | Aerodactyl, Flygon, Gyarados, Dragonite |
| Victory Road | `bird_keeper_hana` | 66 | Noctowl, Dodrio, Pidgeot, Togekiss |
| Victory Road | `ace_trainer_henry` | 67 | Honchkrow, Carnivine, Slowking, Rhyperior |
| Victory Road | `ace_trainer_mariah` | 67 | Glalie, Magnezone, Blissey, Mismagius |
| Victory Road | `ace_trainer_omar` | 67 | Mamoswine, Mothim, Rapidash, Rampardos |
| Victory Road | `ace_trainer_sydney` | 67 | Clefable, Tauros, Starmie, Torterra |
| Victory Road | `black_belt_miles` | 66 | Hitmonlee, Hitmonchan, Poliwrath, Machamp |
| Victory Road | `double_team_al_and_kay` | 68 | Ambipom, Staraptor, Venusaur, Umbreon |
| Victory Road | `double_team_jo_and_pat` | 68 | Ninetales, Victreebel, Medicham, Rapidash |

### 5. Rematches and post-game (applied, not tested in game)
Vs. Seeker teams unlock in five steps: Route 207, Celestic Town, Spear Pillar, Champion, Stark Mountain.
Their levels follow the cap at that point. Post-game trainers run from about 74 to 84
up to Stark Mountain. The Battleground and the rival at the Survival Area come after it, under the caps of 90 and 95.
- **Gym Leader rematches (decided):** aces at 90. Beating all eight unlocks the 95 cap and the League rematch.
  - Leaders can be rematched **in their own gyms** once Charon is arrested, as well as at the Battleground. All eight are
    always in their gyms by then: Wake and Maylene leave during the story, but required events bring them back.
  - Talking to a leader offers the rematch after any TM they still owe the player. Both places use the same team.
  - A win in either place counts, and is recorded permanently with the leader's rematch trainer flag.
    `CommonScript_CheckBeatAllGymLeaderRematches` then sets the flag that unlocks the League rematch. The Battleground's daily flags are shared, so each leader fights once a day.
  - The Battleground's random line-up stays as it is, since the gyms make every leader available.
- **The rival's team grows through the whole game (decided).** His two partners are the types his starter doesn't cover.

  | Fight | Level | Team |
  |---|---|---|
  | Route 201 | 5 | Starter |
  | Route 203 (applied) | 10-11 | Starly, Shinx, starter |
  | Route 209, after Fantina (applied) | 33 | Staravia, Luxray, Munchlax, first partner, starter |
  | Pastoria, before Wake (applied) | 42 | Staraptor, Luxray, Snorlax, both partners, starter |
  | Canalave, before Byron (applied) | 49 | Same six, better items and moves |
  | Spear Pillar (the player's partner, applied) | 59 | Same six, moves that help the player |
  | Before the Elite Four (applied) | 70 | Same six, full competitive sets |
  | Fight Area (the player's partner, applied) | 75 | Same six, light update |
  | Survival Area | 90 | Team 1 is the main team; teams 2 and 3 are new |

  - Partners, first then second: Chimchar has Gloom (later Vileplume), then Floatzel. Piplup has Ponyta (later Rapidash),
    then Vileplume. Turtwig has Ponyta (later Rapidash), then Floatzel.
  - Survival Area rosters, all Lv90, with his starter on every team:

    | Starter | Team 2 | Team 3 |
    |---|---|---|
    | Infernape | Weezing, Dragonite, Heracross, Venusaur, Feraligatr | Nidoqueen, Porygon-Z, Honchkrow, Meganium, Blastoise |
    | Empoleon | Weezing, Dragonite, Heracross, Typhlosion, Venusaur | Nidoqueen, Porygon-Z, Honchkrow, Charizard, Sceptile |
    | Torterra | Weezing, Dragonite, Heracross, Typhlosion, Blastoise | Nidoqueen, Porygon-Z, Honchkrow, Charizard, Feraligatr |

    All three teams are applied. Heracross is only on Team 2.
  - Pick the nature first, then the highest IV that gives it. Naive, Hasty and Mild are only for sets that use both
    physical and special moves.
  - As the player's partner he has no moves that hit the player's Pokemon (Earthquake, Surf, Discharge).
- **The rival rotates teams (decided)** instead of having a final one, all with aces at 90. The 20 League wins
  check is gone.
  - He has three Survival Area teams per starter (`rival_survival_area_1` to `_3`; the third used to be unused). He uses
    them in order and moves to the next each time he loses, tracked in `VAR_SURVIVAL_AREA_RIVAL_TEAM`.

#### Post-game first fights (applied, not tested in game)

83 trainers: every ordinary trainer after the first League win (cap 84), the Volkner and Flint double battle, the partners Marley and
Buck, and the five partners at the Battleground (cap 90).

- Levels rise from 74-75 in Victory Road East to 78-79 at Stark Mountain, next to Mars and Jupiter's 78, and one ace is 80.
  Volkner and Flint are 76, one above the rival who fights beside the player. The Battleground is 90, like the Gym Leader rematches.
- Rosters start from Renegade Platinum's and keep each trainer's own Pokemon where it fits. Sets start from Smogon's Gen 4 sets, adapted to
  this hack's moves, abilities and stats.
- Four Pokemon each, or five where the fifth is an unevolved Pokemon that would otherwise have no trainer (Slowpoke, Drowzee, Dratini, Taillow, Spheal,
  Poliwhirl and Gible). In Victory Road East and inside Stark Mountain it is three each, because trainers there stand in pairs and fight together.
  Ace Trainer Saul also has three, led by the Tauros he calls his partner.
- IVs are 20 for ordinary trainers. Ace Trainers, veterans, Marley and Buck have 18-25 with chosen natures. Volkner, Flint and the Battleground
  have 27-31.
- Trainers who fight in pairs have no moves that hit their partner (Earthquake, Surf, Explosion, Discharge). Marley and Buck have none either,
  so they never hit the player's Pokemon.
- **Volkner and Flint** have six Pokemon each. Flint's Ninetales brings sun with Drought. It powers up Fire moves and lets his team, and none of
  Volkner's, use Solar Beam at once against the Ground, Rock and Water types that beat them.
- **Route 228 always has a sandstorm in battle.** None of its trainers use a Pokemon with Sand Veil, because it makes the player miss (rule 10).
- **Victory Road East no longer has fog.** Fog was removed from every map later, so battles there run at normal accuracy. The teams were built while
  fog still cut accuracy to 60%, so they avoid Hi Jump Kick, which hurts the user when it misses.
- Heracross is gone from Black Belt Willie (rule 12).
- Dialogue is respected: Dwayne talks about Pickup, Audrey is from Hoenn, Graham has Pokemon that evolve through friendship, Griffin trained under a waterfall,
  and Monique, who runs out of items, has only berries.

  | Area | Trainer | Level | Pokemon |
  |---|---|---|---|
  | Victory Road East | `ace_trainer_arthur` | 75 | Gastrodon, Beedrill, Ampharos |
  | Victory Road East | `ace_trainer_brandi` | 75 | Jynx, Marowak, Kangaskhan |
  | Victory Road East | `ace_trainer_clarice` | 75 | Swalot, Ninetales, Magnezone |
  | Victory Road East | `ace_trainer_micah` | 75 | Ludicolo, Blaziken, Metagross |
  | Victory Road East | `bird_keeper_autumn` | 74 | Xatu, Pelipper, Honchkrow |
  | Victory Road East | `black_belt_eddie` | 74 | Hitmonlee, Primeape, Infernape |
  | Victory Road East | `black_belt_willie` | 74 | Toxicroak, Poliwrath, Machamp |
  | Victory Road East | `dragon_tamer_joe` | 75 | Kingdra, Salamence, Dragonite |
  | Victory Road East | `psychic_deandre` | 74 | Sableye, Grumpig, Dusknoir |
  | Victory Road East | `psychic_desiree` | 74 | Mr Mime, Hypno, Mismagius |
  | Victory Road East | `psychic_kendra` | 74 | Chimecho, Wobbuffet, Gengar |
  | Victory Road East | `psychic_landon` | 74 | Banette, Girafarig, Alakazam |
  | Victory Road East | `veteran_brenden` | 75 | Forretress, Gyarados, Kabutops |
  | Victory Road East | `veteran_terrell` | 75 | Parasect, Magmortar, Rhyperior |
  | Victory Road East | `marley_victory_road` | 75 | Crobat, Weavile, Arcanine |
  | Route 224 | `psychic_maxwell` | 76 | Mismagius, Solrock, Slowbro, Gengar |
  | Route 224 | `dragon_tamer_hayden` | 76 | Altaria, Kingdra, Salamence, Dragonite |
  | Route 224 | `veteran_armando` | 77 | Swampert, Muk, Mightyena, Lickilicky |
  | Route 224 | `ace_trainer_ruben` | 76 | Politoed, Manectric, Shiftry, Gyarados |
  | Route 224 | `psychic_brittney` | 76 | Drowzee, Hypno, Medicham, Lunatone, Alakazam |
  | Route 224 | `ruin_maniac_larry` | 76 | Aerodactyl, Armaldo, Cradily, Relicanth |
  | Route 224 | `black_belt_carl` | 76 | Hitmontop, Hitmonchan, Hariyama, Hitmonlee |
  | Route 224 | `ace_trainer_jamie` | 77 | Dugtrio, Roserade, Vaporeon, Metagross |
  | Fight Area | `leader_volkner_fight_area` | 76 | Raichu, Luxray, Rotom (Mow), Ampharos, Jolteon, Electivire |
  | Fight Area | `elite_four_flint_fight_area` | 76 | Ninetales, Arcanine, Flareon, Houndoom, Rapidash, Magmortar |
  | Route 225 | `ranger_dwayne` | 77 | Skarmory, Ambipom, Golduck, Donphan |
  | Route 225 | `bird_keeper_audrey` | 77 | Taillow, Pelipper, Farfetchd, Swellow, Pidgeot |
  | Route 225 | `dragon_tamer_geoffrey` | 77 | Gible, Altaria, Flygon, Charizard, Garchomp |
  | Route 225 | `ranger_ashlee` | 77 | Butterfree, Linoone, Breloom, Arbok |
  | Route 225 | `ace_trainer_deanna` | 77 | Miltank, Tropius, Lapras, Ampharos |
  | Route 225 | `ace_trainer_quinn` | 77 | Golem, Lanturn, Exploud, Pinsir |
  | Route 225 | `ace_trainer_rodolfo` | 77 | Arcanine, Sceptile, Scizor, Starmie |
  | Route 225 | `psychic_daisy` | 77 | Slowpoke, Exeggutor, Slowbro, Gardevoir, Slowking |
  | Route 226 | `ace_trainer_graham` | 78 | Crobat, Umbreon, Hitmonchan, Togekiss |
  | Route 226 | `bird_keeper_geneva` | 78 | Noctowl, Fearow, Xatu, Staraptor |
  | Route 226 | `dragon_tamer_stanley` | 78 | Dratini, Tropius, Altaria, Dragonite, Kingdra |
  | Route 226 | `swimmer_lydia` | 78 | Spheal, Dewgong, Wailord, Walrein, Azumarill |
  | Route 226 | `swimmer_wade` | 78 | Whiscash, Poliwrath, Crawdaunt, Sharpedo |
  | Route 227 | `ace_trainer_mikayla` | 78 | Seviper, Zangoose, Persian, Absol |
  | Route 227 | `black_belt_griffin` | 78 | Poliwrath, Breloom, Medicham, Lucario |
  | Route 227 | `ranger_felicia` | 78 | Camerupt, Jumpluff, Raticate, Lopunny |
  | Route 227 | `ace_trainer_saul` | 79-80 | Miltank, Rapidash, Tauros |
  | Route 228 | `psychic_corbin` | 79 | Bronzong, Hypno, Xatu, Gallade |
  | Route 228 | `ace_trainer_jose` | 79 | Sandslash, Porygon2, Golduck, Manectric |
  | Route 228 | `ace_trainer_moira` | 79 | Hippowdon, Gastrodon, Claydol, Rhyperior |
  | Route 228 | `black_belt_davon` | 79 | Hitmontop, Primeape, Hariyama, Machamp |
  | Route 228 | `dragon_tamer_keegan` | 79 | Salamence, Dragonite, Tyranitar, Flygon |
  | Route 228 | `ranger_krista` | 79 | Probopass, Gliscor, Aggron, Marowak |
  | Route 228 | `ace_trainer_meagan` | 79 | Smeargle, Delcatty, Porygon Z, Abomasnow |
  | Route 228 | `ranger_kyler` | 79 | Exeggutor, Luxray, Zangoose, Empoleon |
  | Route 229 | `ace_trainer_sandra` | 78 | Ninetales, Vileplume, Raichu, Dugtrio |
  | Route 229 | `ranger_deshawn` | 78 | Spinda, Carnivine, Kecleon, Granbull |
  | Route 229 | `ace_trainer_dana` | 78 | Butterfree, Mightyena, Leafeon, Gardevoir |
  | Route 229 | `ace_trainer_felix` | 78 | Dusknoir, Milotic, Electivire, Salamence |
  | Route 230 | `swimmer_glenn` | 77 | Poliwhirl, Politoed, Octillery, Lapras, Kabutops |
  | Route 230 | `swimmer_sam` | 77 | Gastrodon, Seaking, Floatzel, Walrein |
  | Route 230 | `swimmer_sophia` | 77 | Delibird, Mantine, Vaporeon, Blastoise |
  | Route 230 | `swimmer_joanna` | 77 | Luvdisc, Corsola, Gorebyss, Lapras |
  | Route 230 | `swimmer_kurt` | 77 | Kingler, Feraligatr, Machamp, Crawdaunt |
  | Route 230 | `swimmer_mallory` | 77 | Masquerain, Ludicolo, Starmie, Milotic |
  | Stark Mountain | `dragon_tamer_darien` | 78-79 | Aerodactyl, Gyarados, Charizard, Dragonite |
  | Stark Mountain | `dragon_tamer_drake` | 78 | Charizard, Dragonite, Garchomp |
  | Stark Mountain | `dragon_tamer_kenny` | 78 | Kingdra, Flygon, Salamence |
  | Stark Mountain | `ace_trainer_monique` | 79 | Luxray, Gliscor, Ursaring |
  | Stark Mountain | `ace_trainer_natasha` | 79 | Wigglytuff, Medicham, Gardevoir |
  | Stark Mountain | `ace_trainer_skylar` | 79 | Pelipper, Exploud, Rampardos |
  | Stark Mountain | `ace_trainer_stefan` | 79 | Tyranitar, Aggron, Torterra |
  | Stark Mountain | `ace_trainer_abel` | 79 | Glalie, Crobat, Houndoom |
  | Stark Mountain | `ace_trainer_jasmin` | 79 | Magmortar, Starmie, Drapion |
  | Stark Mountain | `ace_trainer_kassandra` | 79 | Jumpluff, Steelix, Ampharos |
  | Stark Mountain | `ace_trainer_keenan` | 79 | Primeape, Banette, Electivire |
  | Stark Mountain | `bird_keeper_krystal` | 78 | Noctowl, Fearow, Staraptor |
  | Stark Mountain | `black_belt_jarrett` | 78 | Hitmonchan, Blaziken, Machamp |
  | Stark Mountain | `black_belt_ray` | 78 | Breloom, Hariyama, Toxicroak |
  | Stark Mountain | `psychic_chelsey` | 78 | Lunatone, Espeon, Gardevoir |
  | Stark Mountain | `psychic_sterling` | 78 | Bronzong, Solrock, Gallade |
  | Stark Mountain | `veteran_harlan` | 79 | Raticate, Drifblim, Shiftry |
  | Stark Mountain | `buck_stark_mountain` | 79 | Claydol, Torkoal, Dusknoir |
  | Battleground | `buck_battleground` | 90 | Torkoal, Shuckle, Umbreon, Cloyster, Dusknoir, Claydol |
  | Battleground | `cheryl_battleground` | 90 | Wobbuffet, Drifblim, Hariyama, Wailord, Snorlax, Blissey |
  | Battleground | `marley_battleground` | 90 | Electrode, Ninjask, Starmie, Crobat, Weavile, Arcanine |
  | Battleground | `mira_battleground` | 90 | Gengar, Exeggutor, Magnezone, Porygon Z, Togekiss, Alakazam |
  | Battleground | `riley_battleground` | 90 | Absol, Ursaring, Metagross, Slaking, Salamence, Lucario |

#### Rematches (applied, not tested in game)

All 190 rematches have new teams: 13 bosses and 177 others. The rival's Survival Area teams were already done.

- **Bosses:** six Pokemon each at one level, with IVs of 25-31 and chosen natures. Gym Leaders are Lv90, the Elite Four Lv95 and Cynthia Lv100.
  Rosters start from the old rematch, then the first fight and Renegade Platinum. RP's legendaries on Flint, Lucian and Cynthia are left out.
  - Pinsir replaces Heracross on Aaron's rematch (rule 12).
  - Gardenia leads with Sunny Day, Wake's Politoed brings rain with Drizzle, and Flint's Ninetales brings sun with Drought.
- **Everyone else** follows the cap at each Vs. Seeker step. The last Pokemon has the level below and the rest are one lower. IVs are 3 higher
  for Ace Trainers, Veterans, Rangers and Dragon Tamers.

  | Unlocked at | Cap | Level | IVs |
  |---|---|---|---|
  | Route 207 | 33 | 28 | 10 |
  | Celestic Town | 53 | 47 | 14 |
  | Spear Pillar | 62 | 58 | 16 |
  | Champion | 84 | 77 | 19 |
  | Stark Mountain | 90 | 86 | 20 |

- Teams grow with each rematch: the first fight's Pokemon evolve, and new ones join from RP's rematch rosters. Sets start from Smogon's Gen 4 sets.
- **No trainer here has Return.** The teams were built while trainers' Pokemon had only their species' starting friendship, usually 70,
  which gave Return 28 power. They now have full friendship, so Return has its full 102 power on the teams that use it.
- Weather is respected: Thunder and no Fire attacks in the rain on Route 212 South, Blizzard in the hail on Routes 216 and 217, and Focus Sash
  only on Pokemon that weather doesn't hurt.
- Gentleman Jeremy keeps a Chatot in his rematches, which all come after Fantina. He now has two or more other Pokemon beside it.
- Hoothoot, Hoppip, Skitty, Shellder, Sneasel, Snorunt, Bellossom and Exeggutor are only on rematch teams. Replacing one can leave it
  without a trainer (rule 11).

| Boss | Level | Pokemon |
|---|---|---|
| `leader_roark_rematch` | 90 | Aerodactyl, Probopass, Cradily, Golem, Tyranitar, Rampardos |
| `leader_gardenia_rematch` | 90 | Jumpluff, Cherrim, Bellossom, Breloom, Torterra, Roserade |
| `leader_fantina_rematch` | 90 | Spiritomb, Drifblim, Banette, Dusknoir, Gengar, Mismagius |
| `leader_maylene_rematch` | 90 | Hitmontop, Medicham, Toxicroak, Machamp, Gallade, Lucario |
| `leader_wake_rematch` | 90 | Politoed, Quagsire, Ludicolo, Gyarados, Kingdra, Floatzel |
| `leader_byron_rematch` | 90 | Skarmory, Bronzong, Magnezone, Steelix, Bastiodon, Aggron |
| `leader_candice_rematch` | 90 | Froslass, Walrein, Abomasnow, Mamoswine, Weavile, Glaceon |
| `leader_volkner_rematch` | 90 | Raichu, Lanturn, Rotom (Wash), Jolteon, Luxray, Electivire |
| `elite_four_aaron_rematch` | 95 | Armaldo, Vespiquen, Pinsir, Yanmega, Scizor, Drapion |
| `elite_four_bertha_rematch` | 95 | Hippowdon, Dugtrio, Swampert, Gliscor, Golem, Rhyperior |
| `elite_four_flint_rematch` | 95 | Ninetales, Rapidash, Flareon, Houndoom, Infernape, Magmortar |
| `elite_four_lucian_rematch` | 95 | Mr Mime, Slowbro, Espeon, Metagross, Alakazam, Gallade |
| `champion_cynthia_rematch` | 100 | Roserade, Spiritomb, Togekiss, Milotic, Lucario, Garchomp |

| Trainer | Level | Pokemon |
|---|---|---|
| `youngster_tristan` | 28<br>47<br>58 | Hoothoot, Pidgeotto, Staravia<br>Staraptor, Pidgeot, Noctowl<br>Staraptor, Pidgeot, Noctowl, Swellow |
| `lass_samantha` | 28<br>47<br>77 | Luxio, Roselia, Weepinbell<br>Luxray, Roserade, Victreebel<br>Luxray, Roserade, Victreebel, Beautifly |
| `lass_madeline` | 28<br>47<br>58 | Skitty, Psyduck, Sunflora, Buneary<br>Golduck, Sunflora, Lopunny<br>Golduck, Sunflora, Lopunny, Azumarill |
| `youngster_dallas` | 28<br>47<br>77 | Luxio, Sandslash, Bibarel<br>Luxray, Sandslash, Bibarel<br>Luxray, Sandslash, Bibarel, Golem |
| `bug_catcher_brandon` | 28<br>47<br>77 | Butterfree, Kricketune, Dustox<br>Butterfree, Kricketune, Scyther<br>Butterfree, Kricketune, Dustox, Scizor |
| `aroma_lady_elizabeth` | 28<br>47<br>77 | Hoppip, Bayleef, Ivysaur<br>Meganium, Venusaur, Roserade<br>Meganium, Venusaur, Roserade, Bellossom |
| `camper_zackary` | 28<br>47<br>77 | Aipom, Vigoroth, Nidorino<br>Ambipom, Slaking, Nidoking<br>Ambipom, Slaking, Nidoking, Swellow |
| `picnicker_karina` | 28<br>47<br>77 | Prinplup, Monferno, Grovyle<br>Empoleon, Infernape, Sceptile<br>Empoleon, Infernape, Sceptile, Torterra |
| `fisherman_joseph` | 47<br>77 | Shellder, Seaking, Politoed, Crawdaunt<br>Politoed, Seaking, Crawdaunt, Gyarados |
| `ninja_boy_zach` | 47<br>58<br>77 | Golbat, Drapion, Crobat<br>Crobat, Drapion, Crobat<br>Crobat, Drapion, Toxicroak, Crobat |
| `cyclist_john` | 47<br>58<br>86 | Farfetchd, Staraptor, Swellow<br>Farfetchd, Staraptor, Swellow, Dodrio<br>Farfetchd, Staraptor, Pidgeot, Dodrio |
| `cyclist_kayla` | 47<br>58<br>86 | Electrode, Manectric, Raichu<br>Electrode, Manectric, Raichu, Magneton<br>Electrode, Manectric, Raichu, Magnezone |
| `hiker_theodore` | 47<br>58<br>86 | Camerupt, Steelix, Golem<br>Camerupt, Steelix, Golem, Hippowdon<br>Camerupt, Steelix, Donphan, Rhyperior |
| `battle_girl_helen` | 47<br>58<br>86 | Medicham, Machamp, Hariyama<br>Hitmontop, Medicham, Machamp, Hariyama<br>Breloom, Medicham, Machamp, Hariyama |
| `artist_william` | 47<br>58<br>86 | Smeargle, Mr Mime, Sudowoodo<br>Smeargle, Mr Mime, Sudowoodo, Smeargle<br>Smeargle, Mr Mime, Sudowoodo, Smeargle |
| `gentleman_jeremy` | 47<br>58<br>86 | Stantler, Persian, Chatot<br>Stantler, Persian, Chatot, Arcanine<br>Stantler, Persian, Chatot, Arcanine, Honchkrow |
| `lady_melissa` | 47<br>58<br>86 | Jumpluff, Cherrim, Bellossom<br>Jumpluff, Cherrim, Bellossom, Sunflora<br>Ninetales, Cherrim, Jumpluff, Bellossom |
| `socialite_reina` | 58<br>86 | Delcatty, Roserade, Milotic<br>Delcatty, Roserade, Milotic, Gardevoir |
| `breeder_albert` | 47<br>58<br>77 | Hitmontop, Chimecho, Mr Mime, Sudowoodo<br>Hitmontop, Chimecho, Mr Mime, Sudowoodo, Electivire<br>Hitmontop, Chimecho, Mr Mime, Sudowoodo, Electivire, Magmortar |
| `breeder_jennifer` | 47<br>58<br>77 | Azumarill, Roserade, Wigglytuff, Jynx<br>Azumarill, Roserade, Wigglytuff, Jynx, Clefable<br>Azumarill, Roserade, Wigglytuff, Jynx, Clefable, Togekiss |
| `poke_kid_danielle` | 47<br>58<br>77 | Pikachu, Pikachu, Raichu<br>Pikachu, Raichu, Raichu<br>Pikachu, Raichu, Raichu, Raichu |
| `rancher_marco` | 58<br>86 | Rapidash, Tauros, Miltank<br>Donphan, Rapidash, Tauros, Miltank |
| `twins_teri_and_tia` | 58<br>86 | Furret, Linoone, Raichu, Clefable<br>Furret, Linoone, Ambipom, Lopunny, Raichu, Clefable |
| `ace_trainer_dennis` | 58<br>86 | Gliscor, Gyarados, Drifblim, Floatzel<br>Gliscor, Gyarados, Drifblim, Floatzel, Infernape |
| `ace_trainer_maya` | 58<br>86 | Roserade, Lickilicky, Gardevoir, Vaporeon<br>Roserade, Lickilicky, Gardevoir, Vaporeon, Weavile |
| `jogger_craig` | 58<br>86 | Luxray, Swellow, Luxray<br>Luxray, Swellow, Arcanine, Luxray |
| `pi_carlos` | 58<br>86 | Seaking, Dugtrio, Kingler<br>Seaking, Dugtrio, Kingler, Lapras |
| `psychic_abigail` | 58<br>86 | Chimecho, Girafarig, Gardevoir<br>Chimecho, Girafarig, Gardevoir, Drifblim |
| `psychic_mitchell` | 58<br>86 | Dusknoir, Grumpig, Alakazam<br>Hypno, Dusknoir, Grumpig, Alakazam |
| `beauty_cyndy` | 58<br>86 | Delcatty, Persian, Purugly<br>Delcatty, Persian, Purugly, Luxray |
| `tuber_chelsea` | 58<br>77 | Kingdra, Dewgong, Azumarill<br>Kingdra, Dewgong, Azumarill, Blastoise |
| `tuber_jared` | 47<br>77 | Lanturn, Blastoise, Gastrodon<br>Lanturn, Blastoise, Quagsire, Gastrodon |
| `parasol_lady_alexa` | 47<br>58<br>77 | Politoed, Golduck, Ludicolo<br>Politoed, Golduck, Kingdra, Ludicolo<br>Politoed, Huntail, Kingdra, Ludicolo |
| `policeman_danny` | 47<br>58<br>77 | Noctowl, Mightyena, Machoke<br>Noctowl, Mightyena, Machamp<br>Noctowl, Mightyena, Machamp, Manectric |
| `ranger_allison` | 47<br>58<br>86 | Leafeon, Jynx, Milotic<br>Leafeon, Jynx, Milotic, Azumarill<br>Leafeon, Jynx, Milotic, Azumarill, Swampert |
| `ranger_taylor` | 47<br>58<br>86 | Kecleon, Carnivine, Luxray<br>Kecleon, Carnivine, Luxray, Dewgong<br>Kecleon, Carnivine, Luxray, Dewgong, Toxicroak |
| `scientist_shaun` | 47<br>58<br>77 | Magneton, Omastar, Porygon2<br>Electrode, Magneton, Omastar, Porygon Z<br>Electrode, Magnezone, Omastar, Porygon Z |
| `bird_keeper_brianna` | 58<br>86 | Skarmory, Pidgeot, Noctowl<br>Skarmory, Dodrio, Pidgeot, Noctowl |
| `dragon_tamer_patrick` | 58<br>86 | Altaria, Flygon, Dragonite, Garchomp<br>Altaria, Flygon, Salamence, Dragonite, Garchomp |
| `veteran_brian` | 58<br>86 | Tangrowth, Rapidash, Floatzel, Golem<br>Tangrowth, Rapidash, Floatzel, Golem, Hariyama |
| `ruin_maniac_harry` | 58<br>77 | Bastiodon, Aerodactyl, Bronzong, Cradily<br>Aerodactyl, Bronzong, Cradily, Rampardos |
| `fisherman_miguel` | 77 | Huntail, Clamperl, Gorebyss, Gyarados |
| `guitarist_tony` | 77 | Kricketune, Magnezone, Exploud, Electivire |
| `ace_trainer_jake` | 77 | Claydol, Girafarig, Charizard, Exeggutor, Absol |
| `ace_trainer_shannon` | 77 | Lopunny, Vileplume, Azumarill, Gardevoir, Nidoqueen |
| `collector_ivan` | 77 | Kangaskhan, Blissey, Snorlax, Togekiss |
| `black_belt_philip` | 77 | Hariyama, Poliwrath, Lucario, Machamp |
| `skier_andrea` | 58<br>77 | Cloyster, Abomasnow, Froslass<br>Cloyster, Abomasnow, Glaceon, Froslass |
| `skier_edward` | 58<br>77 | Glalie, Mamoswine, Sneasel<br>Glalie, Abomasnow, Mamoswine, Weavile |
| `ace_trainer_dalton` | 77 | Venusaur, Electivire, Kingdra, Metagross, Magmortar |
| `ace_trainer_olivia` | 77 | Lopunny, Seaking, Altaria, Blissey, Gardevoir |
| `skier_bjorn` | 58<br>86 | Donphan, Weavile, Mamoswine<br>Donphan, Weavile, Walrein, Mamoswine |
| `skier_madison` | 58<br>77 | Snorunt, Froslass, Glaceon, Jynx<br>Froslass, Glaceon, Lapras, Jynx |
| `fisherman_alec` | 77 | Gorebyss, Huntail, Ludicolo, Gyarados |
| `rich_boy_trey` | 77<br>86 | Linoone, Sceptile, Milotic, Luxray<br>Linoone, Sceptile, Milotic, Arcanine, Luxray |
| `sailor_marc` | 77<br>86 | Mantine, Lapras, Lanturn, Machamp<br>Mantine, Lapras, Lanturn, Empoleon, Machamp |
| `sailor_zachariah` | 86 | Pelipper, Kingler, Gastrodon, Machamp |
| `swimmer_crystal` | 86 | Pelipper, Corsola, Wailord, Seaking |
| `swimmer_francisco` | 86 | Relicanth, Ludicolo, Tentacruel, Golduck |
| `swimmer_miranda` | 86 | Cloyster, Starmie, Milotic, Lumineon |
| `swimmer_wesley` | 86 | Qwilfish, Tentacruel, Sharpedo, Floatzel |
| `dragon_tamer_hayden` | 86 | Altaria, Kingdra, Salamence, Dragonite |
| `psychic_brittney` | 86 | Hypno, Starmie, Medicham, Alakazam |
| `psychic_maxwell` | 86 | Banette, Dusknoir, Mismagius, Gengar |
| `veteran_armando` | 86 | Muk, Mightyena, Ninjask, Lickilicky, Absol |
| `ace_trainer_deanna` | 86 | Miltank, Tropius, Lapras, Houndoom, Ampharos |
| `ace_trainer_rodolfo` | 86 | Ninetales, Scizor, Sceptile, Starmie, Flygon |
| `bird_keeper_audrey` | 86 | Farfetchd, Swellow, Honchkrow, Pidgeot |
| `dragon_tamer_geoffrey` | 86 | Altaria, Charizard, Flygon, Garchomp |
| `psychic_daisy` | 86 | Slowbro, Exeggutor, Espeon, Slowking |
| `ranger_ashlee` | 86 | Butterfree, Linoone, Ursaring, Arbok |
| `ace_trainer_saul` | 86 | Houndoom, Gyarados, Magnezone, Machamp, Tauros |
| `ace_trainer_moira` | 86 | Cacturne, Sandslash, Gastrodon, Steelix, Claydol |
| `black_belt_davon` | 86 | Hitmontop, Hariyama, Primeape, Machamp |
| `psychic_corbin` | 86 | Xatu, Hypno, Metagross, Gallade |
| `ranger_kyler` | 86 | Exeggutor, Zangoose, Poliwrath, Steelix, Empoleon |
| `swimmer_glenn` | 86 | Politoed, Swampert, Mantine, Octillery |
| `swimmer_joanna` | 86 | Luvdisc, Corsola, Vaporeon, Lapras |
| `cameraman_tevin` | 47<br>58<br>77<br>86 | Magneton, Mr Mime, Machoke<br>Magneton, Mr Mime, Machamp<br>Magnezone, Mr Mime, Porygon2, Machamp<br>Magnezone, Mr Mime, Porygon Z, Machamp |
| `clown_lee` | 47<br>58<br>77<br>86 | Mr Mime, Spinda, Kadabra<br>Mr Mime, Spinda, Alakazam<br>Mr Mime, Spinda, Ambipom, Alakazam<br>Mr Mime, Spinda, Ambipom, Wobbuffet, Alakazam |
| `guitarist_arturo` | 47<br>58<br>77<br>86 | Kricketune, Ludicolo, Exploud<br>Kricketune, Ludicolo, Electabuzz, Exploud<br>Kricketune, Ludicolo, Electivire, Exploud<br>Kricketune, Politoed, Ludicolo, Electivire, Exploud |
| `idol_grace` | 47<br>58<br>77<br>86 | Clefairy, Wigglytuff, Clefable<br>Clefable, Wigglytuff, Clefable<br>Clefable, Wigglytuff, Blissey, Clefable<br>Clefable, Wigglytuff, Blissey, Togekiss, Clefable |
| `interviewers_roxy_and_oli` | 47<br>58<br>77<br>86 | Magneton, Gardevoir, Electrode, Chimecho<br>Magnezone, Gardevoir, Electrode, Chimecho<br>Magnezone, Gardevoir, Porygon2, Espeon<br>Magnezone, Gardevoir, Porygon Z, Gallade |
| `poke_kid_ariel` | 47<br>58<br>77<br>86 | Plusle, Minun, Pikachu<br>Plusle, Minun, Raichu<br>Plusle, Minun, Pachirisu, Raichu<br>Plusle, Minun, Pachirisu, Pikachu, Raichu |
| `reporter_kinsey` | 47<br>58<br>77<br>86 | Drifblim, Ambipom, Luxray<br>Drifblim, Noctowl, Luxray<br>Drifblim, Noctowl, Purugly, Luxray<br>Drifblim, Noctowl, Gardevoir, Luxray |

### 6. Wild levels
Do this once the trainer curve is final. Set each map's average to about 3–5 below its route trainers,
keep each map's level spread, and recheck evolution stages. Regenerate `docs/encounters_by_level.md`.
Rod and surf levels are the same everywhere today, so decide whether they should scale by area.

## Testing

- After every batch: validator, `make`, then a playthrough of that badge section by the user.
- Judge each boss with a team at the cap, Set mode and no items. Record wins, losses and adjustments here.
- After Gardenia, stop and compare against the target before doing the rest.

## Open decisions

1. Gym Leaders with 6 Pokémon from Roark on, as in RP (recommended, since players can bring 6), or grow
   from 4 to 6?

## Appendix: ability swaps

51 lines, 92 species, judged on which ability is better for a trainer to have, not on who uses the species
today. The change shown is for the last species listed.

| Species | Slot 1 before → after |
|---|---|
| Azurill, Marill, Azumarill | Thick Fat → Huge Power |
| Cleffa, Clefairy, Clefable | Cute Charm → Magic Guard |
| Wigglytuff | Cute Charm → Magic Guard |
| Croagunk, Toxicroak | Anticipation → Dry Skin |
| Diglett, Dugtrio | Sand Veil → Arena Trap |
| Trapinch | Hyper Cutter → Arena Trap |
| Drifloon, Drifblim | Aftermath → Unburden |
| Eevee | Run Away → Adaptability |
| Electrike, Manectric | Static → Lightning Rod |
| Finneon, Lumineon | Swift Swim → Storm Drain |
| Shellos, Gastrodon | Sticky Hold → Storm Drain |
| Geodude, Graveler, Golem | Rock Head → Sturdy |
| Onix, Steelix | Rock Head → Sturdy |
| Skarmory | Keen Eye → Sturdy |
| Magnemite, Magneton, Magnezone | Magnet Pull → Sturdy |
| Girafarig | Inner Focus → Scrappy |
| Kangaskhan | Early Bird → Scrappy |
| Togepi, Togetic, Togekiss | Hustle → Serene Grace |
| Heracross | Swarm → Guts |
| Hoothoot, Noctowl | Insomnia → Tinted Lens |
| Houndour, Houndoom | Early Bird → Flash Fire |
| Ponyta, Rapidash | Run Away → Flash Fire |
| Illumise | Oblivious → Tinted Lens |
| Kricketune | Swarm → Technician |
| Beedrill | Swarm → Technician |
| Beautifly | Swarm → Tinted Lens |
| Mothim | Swarm → Tinted Lens |
| Wormadam | Anticipation → Filter |
| Machop, Machoke, Machamp | Guts → No Guard |
| Mantyke, Mantine | Swift Swim → Water Absorb |
| Relicanth | Swift Swim → Rock Head |
| Remoraid, Octillery | Suction Cups → Sniper |
| Meowth, Persian | Limber → Technician |
| Munchlax, Snorlax | Immunity → Thick Fat |
| Murkrow, Honchkrow | Insomnia → Super Luck |
| Pinsir | Hyper Cutter → Mold Breaker |
| Ralts, Kirlia, Gardevoir | Synchronize → Trace |
| Rhyhorn, Rhydon, Rhyperior | Lightning Rod → Solid Rock |
| Sandslash | Sand Veil → Rough Skin |
| Scyther, Scizor | Swarm → Technician |
| Shellder, Cloyster | Shell Armor → Skill Link |
| Shinx, Luxio, Luxray | Rivalry → Intimidate |
| Shroomish, Breloom | Effect Spore → Poison Heal |
| Skitty, Delcatty | Cute Charm → Normalize |
| Smeargle | Own Tempo → Technician |
| Spinda | Own Tempo → Iron Fist |
| Staryu, Starmie | Illuminate → Natural Cure |
| Stunky, Skuntank | Stench → Aftermath |
| Venonat, Venomoth | Shield Dust → Tinted Lens |
| Volbeat | Illuminate → Swarm |
| Wooper, Quagsire | Damp → Water Absorb |

The Swinub line also changed: Oblivious was replaced by **Thick Fat** in slot 1, with Snow Cloak kept in slot 2.

- **Sturdy** works as in Gen 5 here, so every full-HP Geodude, Onix and Magnemite line member survives one
  hit. Limit how many go on early teams. **No Guard** on Machamp also makes its opponents' moves always hit.
- **Need an item to work:** Drifblim (Unburden, a consumable), Breloom (Poison Heal, a Toxic Orb) and
  Swellow (Guts, a Flame or Toxic Orb).
- **Kept as they were:** Swellow (Guts), Miltank (Thick Fat), and Kingdra, Kabutops and Omastar (Swift Swim,
  so use them on rain teams). Unown keeps Levitate, so trainers never get Wonder Guard.
