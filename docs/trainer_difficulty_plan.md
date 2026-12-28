# Trainer difficulty: rules and decisions

Goal: raise enemy trainers to roughly Renegade Platinum's (RP) difficulty, within this hack's level caps, moves and types.

**Status:** every trainer is done, first fights and rematches, on `main`. **Nothing has been tested in game.** Wild levels
now follow them (see "Wild levels").

The teams themselves are only in `res/trainers/data/*.json`, so they are not listed here. `tools/trainers/compare.py` prints them
area by area in story order, next to RP's.

## What the engine allows

| Per Pokémon | Allowed | Notes |
|---|---|---|
| Species, form, level, moves, held item | Yes | Item and moves are all-or-nothing per party: the first member decides |
| IVs | One value for all six stats | `iv_scale` 0–255 maps to 0–31 |
| Nature | Indirectly | Follows from trainer ID, species, level, IVs and class, so changing any of them rerolls it |
| EVs | No | Always 0 |
| Ability | Slot 1, or slot 2 with `"second_ability": true` | The personality value is always even, so slot 1 is the default |

**Decision: no new engine support**, apart from `second_ability`. Pick the `iv_scale` that produces the
nature you want. With IVs of 28 or more, a boss Pokémon can reach about 14 of the 25 natures on average, and never fewer than 9.
Set natures last, because a later level or species change rerolls them.

## Design rules

`check.py` and `coverage.py` refer to these by number.

1. **Levels follow the caps** (see "Level caps").
   - **Bosses who set a level cap have their whole team at one level (decided):** the cap, or above it for Cynthia and
     the secret bosses. Otherwise players could outlevel most of the team. The ace is the Pokémon the rest of the
     team is built to support, not the one with the highest level.
   - Gym trainers = cap − 3 or − 4.
   - Route trainers rise from about the previous cap to the next cap − 4.
2. **Fewer trainers means better trainers, not extra ones.** Level caps and the 999 Rare Candies already
   cover missing EXP. Put the difficulty into party size, sets and AI.
   - Early routes: 2 Pokémon. From badge 2: 2–3. From badge 5: 3–4. Bosses: 6.
3. **Keep each trainer's identity.** Start from our roster, then fill slots from RP. Prefer Gen 4 Pokémon
   and ones buffed in the balance pass. Respect what the trainer says in dialogue.
4. **Translate RP sets, never copy them blindly.**
   - Eight RP moves don't exist here: Play Rough, Dazzling Gleam, Moonblast, Hurricane, Wild Charge,
     Scald, Drill Run and Bulldoze. Replace each with our closest move of a
     type that still helps the set.
   - Use Superpower wherever it's the best legal Fighting move, despite its stat drops. Don't pick Focus Punch just for its
     power (decided). Gardenia's Breloom keeps it for the Spore combo.
   - Icicle Crash is `MOVE_AVALANCHE` here. See [moves](features/moves.md) for all changed moves.
   - There is no Fairy type. Recheck coverage wherever RP relied on it, especially against Dragon and Dark.
   - RP retypes some Pokémon (such as Luxray, Electivire and Mismagius). Use **our** types, abilities,
     stats and move power (such as 1.5× Normalize and 110-power Attack Order).
5. **Sets must be legal** by our level-up, TM, tutor or egg data at that level, and evolutions must be
   possible at that level. Bosses may break this only when noted here and in `check.py` (`EARLY_MOVES`, `EARLY_EVOLUTIONS`):
   - Gardenia's Breloom has Spore at 26 (normally 45). Floaroma Mart sells Chesto and Lum Berries before her.
   - Maylene's Lucario has Extreme Speed at 39 (normally 51), as her ace's priority move after Swords Dance.
   - Mars's Purugly (normally 38) and Jupiter's Skuntank (normally 34) are evolved in their first fights, as in the
     original game.
6. **Natures** are chosen for bosses, rivals, commanders and gym trainers, through `iv_scale`. Everyone
   else keeps whatever they get. Pick the nature first, then the highest IV that gives it. Naive, Hasty and Mild are only
   for sets that use both physical and special moves.
7. **Pick the Ability with the set.** Slot 1 is the default. Use `"second_ability": true` where the set gains from slot 2, but not everywhere, so players can't guess
   every Ability. See the [0.12 rebalance](trainer_rebalance_plan.md). Adapt RP sets that rely on an Ability in neither slot.
8. **IVs:** 0–10 for early routes, rising to 20 late; gym trainers 20; bosses 28–31. Go a little lower when
   that is the only way to get a clearly better nature.
9. **AI flags:** all trainers get `BASIC` + `EVAL_ATTACK`. Gym trainers and bosses also get `EXPERT`.
   Others such as `SETUP_FIRST_TURN` go only on teams built for them. `WEATHER` makes the lead set up weather on the first
   turn, so it goes on weather teams whose lead knows the weather move.
10. **Nothing that makes the player miss (decided)**, unless the user asks for it. `check.py` reports these as errors:
    - Accuracy drops: Sand-Attack, SmokeScreen, Flash, Kinesis, Mud-Slap, Mud Bomb, Muddy Water and Mirror Shot.
    - Allowed: Octazooka (a signature move) and Secret Power.
    - Evasion boosts: Double Team and Minimize.
    - Held items: BrightPowder and Lax Incense.
    - It also covers Pokémon with no set moves, which use their last four level-up moves.
11. **Every Pokémon gets used (goal, decided).** Each non-legendary, non-mythical Pokémon appears on at least one
    trainer's team, and two if possible. Evolution stages count separately. Every one has a trainer now, and many only one,
    often as an unevolved extra team member. Run `coverage.py` after replacing any Pokémon.
12. **Fewer Heracross (decided).** Only Aaron's first League fight and the rival's Survival Area Team 2 have it. Don't add it elsewhere.
13. **Check Smogon for each Pokémon (decided).** Take set ideas from downloaded Gen 4 sets and usage data (`pkmn/smogon`), not by
    browsing the web, before proposing a team. Then test the ideas with this hack's data, since stats, types, abilities and moves differ.
    A Pokémon with a boosting move such as Swords Dance usually wants a Speed nature like Jolly, not more Attack.
14. **Spread strong attacks around (decided)**, especially after the sixth badge, bosses first.
    - Make room with a weaker attack, never with a status move, Earthquake, Ice Beam, Thunderbolt or Surf. If all four moves are
      good, leave the Pokémon alone.
    - Don't add attacks that take two turns, need a recharge or hit a random target. Outrage and Draco Meteor are for bosses,
      sparingly, but trainers who already have Outrage keep it.
    - Any Dragon type can have Draco Meteor (Grandma Wilma on Route 210 teaches it).

### Teammates and partners

- **Two-against-one fights:** trainers who fight in pairs have no moves that hit their partner (Earthquake, Surf, Explosion, Discharge),
  unless the partner's Pokémon are immune. This covers the Seven Stars Restaurant, Paige and Colton on Route 223, Victory Road East,
  Stark Mountain, and all double battle trainers. Rematches included.
- **The player's partners** have no moves that hit the player's Pokémon: Lucas/Dawn, Cheryl, Mira, Riley, Marley, Buck, and the rival
  at Spear Pillar and in the Fight Area.
- **Pokemon Mansion's five maids** keep one Pokémon each, with no healing or held item. The player must beat all five in exactly
  5 to 9 turns in total, so bigger teams would make that impossible.

### Weather

Battles take the map's weather, which `check.py` doesn't know, so some of its "stronger move" warnings are wrong there.

- **Route 212 South** rains every day: use Thunder and Swift Swim, no Fire attacks and no extra rain setters.
- **Routes 216 and 217** hail: Blizzard never misses, and Pokémon that aren't Ice types carry no Focus Sash. Ice types get 50% more Defence.
- **Route 228** always has a sandstorm: no Sand Veil Pokémon, because it makes the player miss (rule 10).

Weather abilities in slot 1 are listed in `docs/balance_design.md`.

## Level caps (applied, not tested in game)

The caps are in `src/level_cap.c`. RP's teams on our trainers give about twice the EXP of the old ones (1.9 to 2.7 times), so the caps
follow RP's boss levels.

| Until you beat | Old cap | Cap |
|---|---|---|
| Roark | 17 | 17 |
| Gardenia | 24 | 26 |
| Fantina | 31 | 33 |
| Maylene | 36 | 39 |
| Wake | 42 | 44 |
| Byron | 48 | 53 |
| Candice | 53 | 56 |
| Volkner | 58 | 62 |
| Elite Four and Cynthia (flat) | 65 | 72 (Cynthia fights at 76) |
| Charon (arrested) | 80 | 84 |
| All eight Gym Leader rematches | 80 | 90 (shared by the rival) |
| League rematch (flat) | 80 | 95 (Cynthia fights at 100) |
| After Cynthia's rematch | none | none |

- **The League cap must stay flat (decided).** With a cap that rises per member, a player could beat one member, lose
  to the next, and come back levelled past the intended cap for the earlier members. They could also leave a Pokémon just
  below the cap so it evolves the moment the cap rises. The same goes for the rematches.
- **Cynthia is the exception and sits above the cap (decided).** Her rematch is the ultimate battle at Lv100. Her first fight is at 76
  (RP uses 78).
- **Secret bosses, planned in [their own draft](secret_bosses_plan.md), are all Lv100 (decided).** Beating Cynthia's rematch removes the cap, so any the
  player can reach before that are fought at 95 or lower.
- 84 and 90 are easy to change in `sLevelCapRules`.

## Tools

In `tools/trainers/`. Run `tools/balance/fetch_references.sh` once first; it also gets RP's trainer doc.

- `compare.py` writes `docs/reference/trainer_compare.md` (git-ignored): every area in story order, ours next
  to RP's. `compare.py --area "Oreburgh Gym"` prints one area with full sets, natures and abilities.
- `natures.py leader_roark --want 3=adamant,jolly` gives the `iv_scale` for a nature.
- `check.py` finds broken teams: levels over the cap, impossible evolutions, illegal moves, and items or
  moves the build would ignore. `--warnings` also lists where a trainer doesn't meet these rules, and any attack that has a
  stronger legal one of the same type and class. A warning is a prompt, not an error: a weaker move can be right for its effect
  or for an early trainer. Run it on a draft before proposing it.
- `coverage.py` lists the Pokémon no trainer uses, and those only one trainer uses.
- `areas.json` holds the story order and the stage (badges owned) of each area. Edit it if a stage is wrong.

## Bosses

Bosses are proposed **one at a time** for approval, like the balance pass. Rival teams need all three starter versions.

### Team Galactic

- **All Team Galactic fights are double battles (decided).** Their teams are mostly Poison and Dark types, plus mean or evil-themed
  Pokémon with a wide variety, and keep the iconic ones. The four leaders' styles:
  - Mars: Speed and Fake Out.
  - Jupiter: Poison, status and Intimidate.
  - Saturn: rain, which heals Toxicroak (Dry Skin).
  - Cyrus: Earthquake beside Flying partners.
- Stark Mountain: the script fully heals the player between Mars and Jupiter, since the two fights run back to back.
- If the player has only one healthy Pokémon, a double battle trainer fights a single battle instead (`Trainer_Encounter`).
- Grunts and Galactic scientists fight double battles alone. They approach and talk like single battle trainers
  (`Script_IsTrainerDoubleBattle`). Two who spot the player together are fought at once. Pairs started by a script
  (Jubilife, Veilstone, Iron Island, Spear Pillar) are already doubles, so they do not need `double_battle`.

### The rival (decided)

- **His team grows through the whole game.** From Fantina on he adds two partners, the types his starter doesn't cover, first then second:
  Chimchar has Gloom (later Vileplume), then Floatzel. Piplup has Ponyta (later Rapidash), then Vileplume. Turtwig has Ponyta
  (later Rapidash), then Floatzel.
- **In the Survival Area he rotates three teams** per starter instead of having a final one, all at Lv90 with his starter on every team
  (`rival_survival_area_1` to `_3`; Team 1 is the main team). He uses them in order and moves to the next each time he loses, tracked in
  `VAR_SURVIVAL_AREA_RIVAL_TEAM`. The 20 League wins check is gone.

### Gym Leader and League rematches (decided)

- Beating all eight leader rematches unlocks the 95 cap and the League rematch. All five League rooms check
  `FLAG_BEAT_ALL_GYM_LEADER_REMATCHES`. Until it is set, players get the first League teams.
- Leaders can be rematched **in their own gyms** once Charon is arrested, as well as at the Battleground, with the same team. All eight are
  always in their gyms by then: Wake and Maylene leave during the story, but required events bring them back.
- Talking to a leader offers the rematch after any TM they still owe the player.
- A win in either place counts, and is recorded permanently with the leader's rematch trainer flag.
  `CommonScript_CheckBeatAllGymLeaderRematches` then sets the flag that unlocks the League rematch. The Battleground's daily flags are
  shared, so each leader fights once a day.
- The Battleground's random line-up stays as it is, since the gyms make every leader available.
- RP's legendaries on Flint, Lucian and Cynthia are left out.

## Regular trainers

Levels and IVs per stretch:

| Stretch | Cap | Routes | Gym |
|---|---|---|---|
| Before Roark | 17 | Lv7–12, IVs 0–8 | Lv13–14, IVs 18–20 |
| Roark to Gardenia | 26 | Lv16–22, IVs 4 | Lv22–23, IVs 18–21 |
| Gardenia to Fantina | 33 | Lv24–29, IVs 6–9 | Lv29–30 |
| Fantina to Maylene | 39 | Lv32–35, IVs 10 (aces, mansion hosts 14–20) | Lv35–36, IVs 19–24 |
| Maylene to Wake | 44 | Lv37–40, IVs 12–16 (Rangers 15–20) | Lv41, IVs 20–25 |
| Wake to Byron | 53 | Lv43–49, IVs 13 (Ace Trainers, veterans 18) | Lv49–50, IVs 20–26 |
| Byron to Candice | 56 | Lv50–52, IVs 13–20 | Lv52–53, IVs 18–26 |
| Candice to Volkner | 62 | Lv57–58, IVs 15 | Lv58–59, IVs 20–25 |
| Volkner to the League | 72 | Route 223: Lv63–64, IVs 15–17 | Victory Road: Lv66–68, IVs 18–21 |
| Post-game | 84 | Lv74–80, IVs 20 (aces, veterans 18–25) | Battleground: Lv90, IVs 27–31 |

Exceptions and things to keep when changing a team:

- **Before Roark:** the strongest legal moves, such as Earthquake and Close Combat, are left out this early.
- **Dialogue:** Michael keeps Kricketot and Zubat, Dallas keeps Shinx, Tyler keeps Magikarp, and Samantha's Pokémon hold no Berry.
  Luc keeps five ("strength in numbers"). Blake, whose nemesis is the cold, has a Flygon with a Yache Berry. Dalton's burning heart is
  Magmortar. Edward asks if you're a novice, midlevel or an expert, and has Swinub, Piloswine and Weavile. Bryce sees the future, so his
  Espeon has Future Sight. Ondrej wonders how to teach the strongest Dragon move, so none of his Pokémon knows Draco Meteor. Dwayne
  talks about Pickup, Audrey is from Hoenn, Graham has Pokémon that evolve through friendship, Griffin trained under a waterfall,
  Saul calls Tauros his partner, and Monique, who runs out of items, has only berries.
- **Chatot** has the 200-power Chatter, so nobody uses it before Fantina (decided). Gentleman Jeremy has it only in his rematches,
  and Youngster Oliver, who comes after her, keeps his.
- **Bigger or smaller teams on purpose:** Breeders Albert, Jennifer, Amber and Kaylee have four Pokémon, `worker_gary` has five unevolved Steel types as in RP, and
  twins, couples and Belle & Pa may have one Pokémon each.
- **Met later than their area:** five Route 213 trainers need Surf, so they are Lv45–46 and count as stage 5. These and similar cases are the
  `stage_overrides` in `areas.json`. The seven Pokemon Center daily trainers unlock at Route 207. Victory Road East opens after the
  first League win.
- **Sunyshore Gym** has only Electric types, like Volkner. Several hold a Shuca Berry against Ground moves.
- **Volkner and Flint's double battle:** Flint's Ninetales brings sun with Drought. It powers up Fire moves and lets his team, and none of
  Volkner's, use Solar Beam at once against the Ground, Rock and Water types that beat them.
- **Victory Road East:** its teams were built while fog still cut accuracy to 60%, so they avoid Hi Jump Kick. The fog is gone.
- `camper_drew` and `picnicker_cheyenne` only stand in the unused Diamond/Pearl version of Hearthome Gym, so they were left alone.

### Rematches

Vs. Seeker teams unlock in five steps. The last Pokémon has the level below and the rest are one lower. IVs are 3 higher
for Ace Trainers, Veterans, Rangers and Dragon Tamers.

| Unlocked at | Cap | Level | IVs |
|---|---|---|---|
| Route 207 | 33 | 28 | 10 |
| Celestic Town | 53 | 47 | 14 |
| Spear Pillar | 62 | 58 | 16 |
| Champion | 84 | 77 | 19 |
| Stark Mountain | 90 | 86 | 20 |

- Teams grow with each rematch: the first fight's Pokémon evolve, and new ones join from RP's rematch rosters. Changing a first fight
  doesn't update the rematches.
- No rematch team has Return, because they were built before trainers' Pokémon got full friendship. Return now has its full 102 power, so
  it is fine to use.

## Slot 1 abilities

The slots of 51 lines (92 species) were swapped so that trainers get the better ability. Whole lines swapped together, so evolving keeps the
matching ability. Wild and gift Pokémon roll either slot 50/50, so the player's odds don't change. In existing saves, a Pokémon that already
has one of these abilities can switch to the other when it evolves.

- **Sturdy** works as in Gen 5 here, so every full-HP Geodude, Onix and Magnemite line member survives one
  hit. Limit how many go on early teams. **No Guard** on Machamp also makes its opponents' moves always hit.
- **Need an item to work:** Drifblim (Unburden, a consumable), Breloom (Poison Heal, a Toxic Orb) and
  Swellow (Guts, a Flame or Toxic Orb).
- **Deliberately not swapped:** Swellow (Guts), Miltank (Thick Fat), and Kingdra, Kabutops and Omastar (Swift Swim,
  so use them on rain teams). Unown keeps Levitate, so trainers never get Wonder Guard.

## Wild levels

Applied, not tested in game. Maps average about 4 levels below their route trainers. See [the plan](wild_level_plan.md).

## Testing

- After every batch of changes: `check.py`, `make`, then a playthrough of that section by the user.
- Judge each boss with a team at the cap, Set mode and no items. Record wins, losses and adjustments here.
