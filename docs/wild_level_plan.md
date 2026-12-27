# Wild level plan

**Status:** levels are applied, **not tested in game**. The Super Rod is still to do (see "Super Rod").

The targets are in `tools/encounters/levels.py`. Run it to check every map, or with `--apply --report` after changing a target.

Goal: make wild Pokémon keep up with the new trainer levels, so a fresh catch is nearly ready to use and routes feel consistent.

## The problem

Wild levels were left alone when the trainers were rebuilt, so the gap grew through the game.

| Part of the game | Wild Pokémon were below route trainers by about |
|---|---|
| Before Roark | 3–6 levels |
| Roark to Gardenia | 7 |
| Gardenia to Fantina | 6–9 |
| Fantina to Maylene | 13–14 |
| Maylene to Byron | 14–17 |
| Byron to Volkner | 17–18 |
| Victory Road | 25 |
| Post-game | 25–30 |

## Rules

1. **Target:** each map averages about 4 levels below its first-battle route trainers (3–5 allowed). Rematches are ignored.
2. **Before Roark, the gap is smaller at first.** Route 201 and the early Lake Verity map stay as they are.
3. **Move the whole map by one number,** so each map keeps its own spread and its rarer, higher-level slots.
4. **Never above the level cap** the player has on arrival. Every range below fits.
5. **Maps without trainers** follow the nearest route that opens at the same time.
6. **Maps that share an encounter table** get the same change.
7. The rules in [encounter_spread.md](encounter_spread.md) still apply.

## Targets: grass and caves

Averages are weighted by slot chance. Cap is the level cap on arrival.

| Map | Cap | Trainer average | Old wild average | New average | New range |
|---|---|---|---|---|---|
| Route 201 | 17 | 5 | 2.5 | **2.5** | 2–3 |
| Lake Verity (early map) | 17 | – | 3.3 | **3.3** | 2–5 |
| Route 202 | 17 | 7 | 3.1 | **4** | 3–5 |
| Route 204 South | 17 | 9.3 | 4.4 | **6** | 5–8 |
| Ravaged Path | 17 | – | 4.8 | **6.5** | 5–8 |
| Route 203 | 17 | 10 | 4.9 | **6.5** | 6–9 |
| Oreburgh Gate 1F | 17 | 11.2 | 6.1 | **7.5** | 6–9 |
| Oreburgh Gate B1F | 17 | 11.2 | 8.1 | **9** | 7–11 |
| Oreburgh Mine | 17 | 12 | 6.2–6.6 | **8.5** | 6–11 |
| Route 207 | 17 | 26.4 (needs the Bicycle) | 5.9 | **8.5** | 8–11 |
| Route 204 North | 26 | 16.4 | 9.4 | **12.5** | 11–14 |
| Valley Windworks | 26 | 17.7 | 10.2 | **13.5** | 12–15 |
| Route 205 South | 26 | 17.7 | 10.4 | **13.5** | 12–15 |
| Eterna Forest | 26 | 19.1 | 11.7 | **15** | 13–17 |
| Route 205 North | 26 | 20.3 | 13.2 | **16.5** | 15–18 |
| Route 211 West, Mt. Coronet 1F North Room 1 | 26 | 21 | 14.5 | **17** | 15–19 |
| Old Chateau | 33 | – | 15.8 | **21** | 19–22 |
| Route 206 | 33 | 25.4 | 17.3 | **21.5** | 20–23 |
| Wayward Cave | 33 | 27.4 | 18.4–18.8 | **23.5** | 22–25 |
| Route 208, Mt. Coronet 1F South | 33 | 27.6 | 18.5–18.6 | **23.5** | 22–25 |
| Route 212 North, Trophy Garden | 33 | 28.6 | 22.5–22.7 | **24.5** | 23–26 |
| Route 209 | 39 | 32.6 | 18.5 | **28.5** | 27–30 |
| Lost Tower | 39 | 33.3 | 18.5–20.5 | **29.5** | 28–31 |
| Solaceon Ruins | 39 | 34 | 24.6 | **29** | 24–34 |
| Route 210 South | 39 | 34 | 19.8 | **30** | 28–31 |
| Route 215 | 39 | 35 | 20.6 | **31** | 29–32 |
| Route 214, Ruin Maniac Cave, Maniac Tunnel | 44 | 38.2 | 22.7–24.7 | **34** | 32–35 |
| Valor Lakefront | 44 | 41 | 26.8 | **35** | 33–36 |
| Route 213 | 44 | 39.3 | 24.6 | **35** | 33–36 |
| Route 212 South | 44 | 39.7 | 24.4 | **35.5** | 34–37 |
| Great Marsh | 44 | – | 27.2–29.2 | **36** | 35–38 |
| Route 210 North | 53 | 43.6 | 28.3 | **39.5** | 38–41 |
| Route 211 East | 53 | 44.1 | 28.7 | **40** | 38–41 |
| Route 218 | 53 | 44.9 | 29.6 | **40.5** | 39–42 |
| Fuego Ironworks | 53 | 45.3 | 29.5 | **41** | 39–42 |
| Route 221 | 53 | 47 | 29.5 | **42.5** | 41–44 |
| Iron Island | 53 | 47.3 | 31.2–32.5 | **43** | 5, 41–45 |
| Route 216, Mt. Coronet B1F and 1F North Room 2 | 56 | 50.6 | 33.5 | **46.5** | 45–48 |
| Route 217, Acuity Lakefront | 56 | 51.3 | 33.5 | **47.5** | 46–49 |
| Lake Verity (late map) | 56 | 50.4 | 3.3 | **46.5** | 45–48 |
| Lake Acuity, Lake Valor | 62 | 50.5 (Lake Valor) | 39.5–39.7 | **50.5** | 49–52 |
| Mt. Coronet upper floors and outside | 62 | 55 | 37.5–38.4 | **51** | 49–54 |
| Sendoff Spring, Turnback Cave | 62 | 60 (Distortion World) | 16.7–38.4 | **54** | 52–56 |
| Route 222 | 62 | 57.3 | 39.5 | **53.5** | 52–55 |
| Victory Road | 72 | 67 | 41.5–42.7 | **63** | 61–65 |
| Victory Road East | 84 | 74.5 | 48.7–48.8 | **70.5** | 69–72 |
| Route 224 | 84 | 76.2 | 50.4 | **72** | 71–74 |
| Snowpoint Temple | 84 | – | 48.3–48.9 | **72** | 70–74 |
| Routes 225, 229 and 230 | 84 | 77–78 | 48.4–48.8 | **73** | 71–75 |
| Routes 226 to 228 | 84 | 78–79 | 48.6–52.2 | **74** | 72–76 |
| Stark Mountain | 84 | 78.5 | 52.2–53.4 | **75** | 74–77 |

- **Route 207** stays low: its grass can be reached before Roark, but its trainers need the Bicycle.
- **Lake Verity is two maps.** `lake_verity_low_water` is used until Saturn is beaten at Lake Valor, `lake_verity` after that. Only the
  late one goes up, starters included.
- **Valor Lakefront** has one trainer, at 41, so it follows Routes 213 and 214 instead.
- **Turnback Cave** went from 17, 27 and 37 (by pillars passed) to one level throughout, since it opens after the Distortion World.
- **Iron Island B3F** keeps its Lv5 Riolu, which is why the range starts at 5. The other slots there average 43.

## Surfing and fishing

**Decided:** Surf scales by area, and each rod by when the player gets it. A rod works on early and late maps alike, so its own level
matters more than the map's.

| Method | Available from | Before | New range |
|---|---|---|---|
| Old Rod | Jubilife's Route 218 gate, before Roark | 3–15 | 3–15 (no change) |
| Good Rod | Route 209, cap 39 | 10–35 | 25–32 |
| Surf, every area up to Iron Island | Wake's badge, cap 53 | 20–40 | 37–43 |
| Surf, Mt. Coronet B1F and late Lake Verity | cap 56 | 20–40 | 44–50 |
| Surf, Lake Acuity, Lake Valor, Mt. Coronet 4F, Sendoff Spring, Route 222, Sunyshore | cap 62 | 20–50 | 49–55 |
| Surf, Route 223, Victory Road, Pokémon League | cap 72 | 30–50 | 58–64 |
| Surf, post-game areas | cap 84 | 35–55 | 69–75 |
| Super Rod | See "Super Rod" | mostly 20–55 or 30–55 | Not changed yet |

Early ponds, such as Route 204's, have Lv37–43 Pokémon on Surf. They can't be reached before Wake's badge.

## Super Rod

**Decided: give it earlier.** Where is still open. Today the Fight Area fisherman gives it, which is post-game.

This also closes a gap. **Carvanha and Relicanth are only caught with the Super Rod**, so neither can be caught before the first
Elite 4, which is one of the project's goals. `encounter_spread.md` counted Super Rod spots as available before the post-game.
Carvanha is in the Great Marsh; Relicanth is at Route 222, Sunyshore, Lake Acuity and the Pokémon League, among others.

| Option | Who gives it | Cap | Super Rod levels |
|---|---|---|---|
| **A (recommended)** | The Old Rod fisherman in Jubilife's Route 218 gate, once you have Wake's badge | 53 | 40–48 |
| B | The fisherman on Route 213 | 44 | 32–39 |
| C | The fisherman on Route 222 | 62 | 48–56 |

- **Why A:** it arrives together with Surf, on the way to Canalave, from someone the player already knows. The three rods then come
  at caps 17, 39 and 53.
- **B** comes soon after the Good Rod, which would make the Good Rod nearly pointless.
- **C** is safe for the goal, but leaves little time to use it.
- With any option, the Fight Area fisherman still gives it to players who missed it. Both use `FLAG_RECEIVED_SUPER_ROD`.
- Resort Area's Super Rod Magikarp (Lv1–100) stay as they are.

## Evolution stages

Higher levels put more Pokémon past the level where they evolve. Counting each distinct encounter table once:

| | Land slots past their evolution level |
|---|---|
| Before | 250 of 1188 (21%) |
| With the new levels | 493 of 1188 (41%) |

**Decided: leave the species alone.** Many wild Pokémon are therefore past the level where they would evolve, and evolve on their next level-up.
Evolving them all would have removed 51 species from the wild, such as Ralts, Aron and Bagon.

## Other wild levels

| What | Before | Now |
|---|---|---|
| Honey trees | Lv5–15 everywhere, set in code | 6–12 below the current level cap (`CreateWildMon_HoneyTree`) |
| Giratina, Turnback Cave and Distortion World | 47 | 60, matching Cyrus |
| Heatran, Stark Mountain | 50 | 75, matching the cave |
| Uxie, Mesprit, Azelf | 50 | No change |
| Rotom (20), Spiritomb (25), Drifloon (15) | | No change |
| Other Legendary and Mythical Pokémon | 30–80 | No change; they were set recently |

## Left to do

1. Choose where the Super Rod comes from, then change its levels, the script and the dialogue.
2. Play each stretch. Check that new catches feel usable, and that wild battles aren't a chore.
