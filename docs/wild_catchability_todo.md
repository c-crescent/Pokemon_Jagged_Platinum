# TODO: Wild Catchability (Regular Pokémon)

**Goal:** every Regular evolution line has a member catchable in the wild before the post-game.
Check off a line once a member of it is catchable in the wild before the post-game.

Legendary and Mythical Pokémon are excluded (per [pokemon_by_category.md](pokemon_by_category.md)).
**Done:** 167 lines already have a member catchable in the wild before the post-game (babies count),
so they and all their members are left out of this list.
**Done:** the 7 fossil lines (Omanyte, Kabuto, Aerodactyl, Lileep, Anorith, Cranidos, Shieldon) are also
left out: their fossils can be bought at the Canalave Mart.
**Done:** Spiritomb (the Odd Keystone can be bought) and Rotom (can be encountered again and again in the post-game)
are also left out.
**Done:** the Togepi line is also left out: Cynthia gives a Togepi Egg in Eterna City, and more can be bred from it.
Only the remaining lines are listed, each by its first stage (babies count as the first stage);
later stages are left out because they can be evolved.

- **Counted as wild:** land (grass/cave) slots, day/night slots, swarm slots (swarm routes only), surfing,
  Old/Good/Super Rod, and honey trees (`res/field/maps/encounters_honey_tree.json`; all honey trees are pre-post-game).
  A method only counts if its encounter rate on that map is above 0.
- **Not counted:** gifts, trades, eggs, fossils, static/scripted encounters, Trophy Garden and Great Marsh
  daily rotations (disabled), Poké Radar and dual-slot (both removed).
- **Post-game:** maps marked ✔ in [encounters_by_level.md](encounters_by_level.md).
- Generated from `res/field/maps/*/encounters.json`; evolution lines from `res/pokemon/*/data.json`
  (evolutions + baby/offspring links).

## Remaining first stages

| Generation | Post-game only | Not catchable | Total |
|---|---|---|---|
| I | 15 | 0 | 15 |
| II | 7 | 0 | 7 |
| III | 13 | 0 | 13 |
| IV | 0 | 0 | 0 |
| **All** | **35** | **0** | **35** |

## Evolution lines

35 of 212 Regular evolution lines remain. A line is done once any member is catchable in the wild before the post-game, its fossil can be bought, it has a repeatable special encounter, or it comes from a gift egg.

| Status | Lines |
|---|---|
| ✅ Done: catchable before post-game (removed from this list) | 167 |
| ✅ Done: fossil bought at Canalave (removed from this list) | 7 |
| ✅ Done: repeatable special encounter: Spiritomb, Rotom (removed from this list) | 2 |
| ✅ Done: gift egg: Togepi from Cynthia (removed from this list) | 1 |
| TODO: only catchable in post-game | 35 |
| TODO: no member catchable | 0 |

### TODO: lines with no wild member

None.

### TODO: lines only catchable in the post-game

- [ ] #016 Pidgey
- [ ] #019 Rattata
- [ ] #021 Spearow
- [ ] #043 Oddish
- [ ] #048 Venonat
- [ ] #050 Diglett
- [ ] #056 Mankey
- [ ] #060 Poliwag
- [ ] #069 Bellsprout
- [ ] #086 Seel
- [ ] #098 Krabby
- [ ] #109 Koffing
- [ ] #116 Horsea
- [ ] #127 Pinsir
- [ ] #131 Lapras
- [ ] #165 Ledyba
- [ ] #167 Spinarak
- [ ] #177 Natu
- [ ] #218 Slugma
- [ ] #222 Corsola
- [ ] #227 Skarmory
- [ ] #238 Smoochum
- [ ] #283 Surskit
- [ ] #296 Makuhita
- [ ] #313 Volbeat
- [ ] #314 Illumise
- [ ] #322 Numel
- [ ] #324 Torkoal
- [ ] #327 Spinda
- [ ] #328 Trapinch
- [ ] #331 Cacnea
- [ ] #353 Shuppet
- [ ] #363 Spheal
- [ ] #369 Relicanth
- [ ] #374 Beldum

## Catchable only in post-game

Not found on any pre-post-game map or honey tree. Locations are sorted by the map's average level (lowest first); at most three are shown.

### Generation I (15)

| # | Pokémon | Earliest locations |
|---|---|---|
| #016 | Pidgey | Route 229 (day, land) |
| #019 | Rattata | Route 226 (land) |
| #021 | Spearow | Route 225 (land) |
| #043 | Oddish | Route 230 (night); Route 224 (night) |
| #048 | Venonat | Route 229 (land) |
| #050 | Diglett | Route 228 (land) |
| #056 | Mankey | Route 225 (land) |
| #060 | Poliwag | Route 228 (surf); Route 227 (surf) |
| #069 | Bellsprout | Route 230 (day, land); Route 224 (day, land) |
| #086 | Seel | Victory Road 1F Room 2 (land) |
| #098 | Krabby | Route 226 (land, swarm) |
| #109 | Koffing | Stark Mountain Room 2 (land) |
| #116 | Horsea | Route 226 (Good Rod) |
| #127 | Pinsir | Route 229 (land, swarm) |
| #131 | Lapras | Victory Road 1F Room 2 (surf) |

### Generation II (7)

| # | Pokémon | Earliest locations |
|---|---|---|
| #165 | Ledyba | Route 229 (land) |
| #167 | Spinarak | Route 229 (land) |
| #177 | Natu | Route 224 (land, swarm) |
| #218 | Slugma | Stark Mountain Room 1 (land); Stark Mountain Room 2 (land) |
| #222 | Corsola | Route 230 (land, swarm) |
| #227 | Skarmory | Route 227 (land); Stark Mountain Outside (land) |
| #238 | Smoochum | Snowpoint Temple 1F (land) |

### Generation III (13)

| # | Pokémon | Earliest locations |
|---|---|---|
| #283 | Surskit | Route 229 (surf) |
| #296 | Makuhita | Route 225 (land, swarm) |
| #313 | Volbeat | Route 229 (land) |
| #314 | Illumise | Route 229 (land) |
| #322 | Numel | Route 227 (land); Stark Mountain Outside (land) |
| #324 | Torkoal | Route 227 (land) |
| #327 | Spinda | Route 227 (land, swarm) |
| #328 | Trapinch | Route 228 (land) |
| #331 | Cacnea | Route 228 (land) |
| #353 | Shuppet | Route 225 (land) |
| #363 | Spheal | Route 230 (land) |
| #369 | Relicanth | Route 226 (Super Rod) |
| #374 | Beldum | Route 228 (land, swarm) |

### Generation IV (0)

None.

## Not catchable in the wild

Not found on any wild encounter table.

### Generation I (0)

None.

### Generation II (0)

None.

### Generation III (0)

None.

### Generation IV (0)

None.
