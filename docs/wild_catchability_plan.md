# Plan: Wild Catchability for the Last 35 Lines (applied in 0.3.0)

Plan for the 35 lines still open in [wild_catchability_todo.md](wild_catchability_todo.md). Each line gets one wild encounter slot on a pre-post-game map.

## Rules

- **Order:** lines are sorted by average base stat total (all members of the line, from `res/pokemon/*/data.json`).
  Areas are sorted by average land level ([encounters_by_level.md](encounters_by_level.md)).
  A line's rank among the 35 is matched to an area at the same position in the pre-post-game area list, so lower BST goes to lower-level areas.
- **Only non-unique slots are replaced:** the species being replaced must still be in another always-active slot on the same map
  (land) or the same water table, so no species leaves any map. *Left* = how many slots of it remain on that map after the change.
- **Land slots 4–11 only.** Slots 0–1 are overwritten by swarms and slots 2–3 by day/night (`src/overlay006/wild_encounters.c`),
  so a new species there would not always appear.
- **Same type where possible** (✔ = the new line shares a type with the species it replaces). Habitat beat type in three cases, marked —.
- **Water lines** may take surf or any rod slot. Rod levels are the same on every map (Old Rod Lv3–15, Good Rod Lv10–35, Super Rod Lv20–55),
  so the rod is chosen to fit the line's rank. Each slot keeps its existing level.
- Maps that share one encounter table (Lake Verity + Low Water, Lost Tower 1F/2F, Mt Coronet 1F North Room 2 + B1F) get the same edit on every map.

## Assignments

| # | Line | Avg BST | Area | Area Avg Lv | Method | Slot | Lv | Replaces | Left | Type | Note |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1 | Spinarak | 320.0 | Route 204 South | 4.4 | Land | 4 | 4 | Budew | 1 | ✔ |  |
| 2 | Ledyba | 327.5 | Lake Verity / Lake Verity Low Water | 3.3 | Land | 4 | 3 | Starly | 4 | ✔ |  |
| 3 | Slugma | 330.0 | Route 207 | 5.9 | Land | 4 | 5 | Ponyta | 2 | ✔ |  |
| 4 | Rattata | 333.0 | Route 202 | 3.1 | Land | 5 | 3 | Bidoof | 2 | ✔ |  |
| 5 | Diglett | 335.0 | Oreburgh Mine B2F | 6.6 | Land | 4 | 5 | Geodude | 4 | ✔ |  |
| 6 | Surskit | 341.5 | Route 204 North | 9.4 | Old Rod | 1 | 3–7 | Magikarp | 4 | ✔ | Old Rod (Lv3–7) fits the area better than surf (Lv20–30) |
| 7 | Spearow | 352.0 | Route 205 North | 13.2 | Land | 6 | 13 | Bidoof | 2 | ✔ |  |
| 8 | Makuhita | 355.5 | Route 211 West | 14.5 | Land | 5 | 14 | Machop | 2 | ✔ |  |
| 9 | Pidgey | 356.3 | Route 209 | 18.5 | Land | 5 | 19 | Bibarel | 1 | ✔ | moved off Turnback Cave (a bird in a cave) |
| 10 | Spinda | 360.0 | Route 208 | 18.6 | Land | 5 | 18 | Bibarel | 1 | ✔ |  |
| 11 | Shuppet | 375.0 | Route 209 Lost Tower 1F / Route 209 Lost Tower 2F | 18.5 | Land | 5 | 17 | Gastly | 7 | ✔ |  |
| 12 | Venonat | 377.5 | Route 210 South | 19.8 | Land | 4 | 20 | Roselia | 1 | ✔ | moved off Lost Tower |
| 13 | Mankey | 380.0 | Route 206 | 17.3 | Land | 5 | 17 | Machop | 2 | ✔ |  |
| 14 | Corsola | 380.0 | Route 213 | 24.6 | Land | 4 | 25 | Wingull | 2 | ✔ | beach route instead of Route 215 |
| 15 | Smoochum | 380.0 | Route 212 North | 22.7 | Land | 6 | 24 | Kirlia | 2 | ✔ |  |
| 16 | Numel | 382.5 | Route 214 | 22.8 | Land | 4 | 23 | Houndour | 1 | ✔ |  |
| 17 | Trapinch | 383.3 | Route 214 | 22.8 | Land | 5 | 23 | Rhyhorn | 3 | ✔ | rocky Route 214 instead of the Route 212 marsh |
| 18 | Bellsprout | 390.0 | Route 212 North | 22.7 | Land | 4 | 22 | Roselia | 3 | ✔ | grass route instead of Turnback Cave |
| 19 | Natu | 395.0 | Valor Lakefront | 26.8 | Land | 4 | 27 | Staravia | 2 | ✔ |  |
| 20 | Seel | 400.0 | Route 218 | 29.6 | Land | 6 | 30 | Floatzel | 3 | ✔ | sea route instead of Great Marsh |
| 21 | Krabby | 400.0 | Great Marsh 3 | 28.2 | Land | 6 | 28 | Wooper | 2 | ✔ |  |
| 22 | Volbeat | 400.0 | Great Marsh 4 | 28.2 | Land | 8 | 29 | Yanma | 1 | ✔ |  |
| 23 | Illumise | 400.0 | Great Marsh 6 | 27.2 | Land | 4 | 27 | Yanma | 3 | ✔ |  |
| 24 | Cacnea | 405.0 | Route 221 | 29.5 | Land | 4 | 31 | Sudowoodo | 2 | — | no type match; your choice over Route 217 (a snow route) |
| 25 | Spheal | 410.0 | Acuity Lakefront | 33.5 | Land | 5 | 34 | Swinub | 2 | ✔ | snow instead of Route 218 |
| 26 | Koffing | 415.0 | Mt Coronet 1F North Room 2 / Mt Coronet B1F | 33.5 | Land | 8 | 34 | Golbat | 1 | ✔ |  |
| 27 | Oddish | 418.8 | Route 216 | 33.6 | Land | 6 | 34 | Snover | 4 | ✔ |  |
| 28 | Poliwag | 421.2 | Sendoff Spring | 38.4 | Surf | 2 | 20–40 | Golduck | 4 | ✔ | fresh water instead of the Sunyshore sea |
| 29 | Horsea | 425.0 | Sunyshore City | 37.0 | Super Rod | 1 | 30–40 | Octillery | 2 | ✔ | Super Rod (Lv30–40) fits its rank; the Good Rod is only Lv15–20 |
| 30 | Beldum | 440.0 | Mt Coronet 1F Tunnel Room | 37.5 | Land | 6 | 36 | Chingling | 1 | ✔ |  |
| 31 | Skarmory | 465.0 | Lake Valor | 39.7 | Land | 8 | 40 | Staravia | 2 | ✔ | moved off Turnback Cave |
| 32 | Torkoal | 470.0 | Fuego Ironworks Outside | 29.5 | Land | 6 | 28 | Magnemite | 2 | — | your choice: Fire-themed area (Magmar), below its rank |
| 33 | Relicanth | 485.0 | Route 222 | 39.5 | Super Rod | 1 | 30–40 | Octillery | 2 | ✔ | Super Rod in the sea |
| 34 | Pinsir | 500.0 | Route 210 North | 28.3 | Land | 5 | 28 | Machop | 1 | — | with Scyther (closest-level Scyther route), below its rank |
| 35 | Lapras | 535.0 | Victory Road B1F | 42.7 | Surf | 0 | 30–50 | Floatzel | 1 | ✔ |  |

## Double-check

Verified by script against the current `encounters.json` files:

- All 35 lines are covered once, and no member of any line is already catchable before the post-game.
- Every target map is pre-post-game, and the method's rate there is above 0.
- Every slot holds the species listed under *Replaces*. After all 35 edits, that species is still in another active slot on the same map.
- Land slots are all in 4–11. Dual-slot and radar tables are empty on every pre-post-game map, so slots 8–9 are not overwritten.
- The order is not perfectly monotonic: 37 of 595 pairs are swapped. Most come from two choices made on purpose:
  Torkoal (BST 470) at Fuego Ironworks, Lv28, and Pinsir (BST 500) on Route 210 North with Scyther, Lv28.
  The rest are small swaps between neighbours, within about 3 levels.

## Notes

- **Pinsir:** Scyther is on Routes 210 South (avg 19.8), 215 (20.6) and 210 North (28.3). Route 210 North is the closest in level and
  has a replaceable slot (Machop, also in slot 8). No Scyther area is near Pinsir's rank (~Lv40).
- **Surskit** moved from Route 204 North surf (Lv20–30) to its Old Rod (Lv3–7, 35% slot). **Horsea** moved from the Good Rod (Lv15–20) to the Sunyshore Super Rod (Lv30–40).

After applying: regenerate [wild_catchability_todo.md](wild_catchability_todo.md) and [encounters_by_level.md](encounters_by_level.md), and update the CHANGELOG.
