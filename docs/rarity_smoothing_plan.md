# Plan: Smoothing Pre-Post-Game Encounter Rarity (applied)

Follow-up to [encounter_spread.md](encounter_spread.md). Lines with only **one** pre-post-game location get one or two more.
The slots are taken mostly from the lines that fill the most slots, so the common lines shrink in slots (and a few in locations),
and most lines end up with 2–3 locations instead of 1.

## Rules

- **Who gets more locations:** every Regular line with exactly 1 location, except the starters, lines found only in Trophy Garden
  (Pikachu, Jigglypuff, Meowth, Ditto, Eevee, Porygon, Plusle, Minun, Castform) and Unown. That is 95 lines.
  Each gets up to 2 new locations (3 in total).
- **Who gives slots:** lines that are not being boosted, and not Unown (the ruins need its slots for its forms). Donors are
  preferred by **how many slots they fill** across all locations (each land slot 0, 1, 4–11 and each surf/rod slot counts as one),
  then by location count. A slot is either a duplicate (the species stays on that map), or the donor's last slot at that
  location, which is only allowed while the donor still has 10+ locations.
- **Type:** the new Pokémon always shares a type with the one it replaces.
- **Level:** the new area's average is within 10 levels of the line's existing location (14 in a last pass for lines still at 1).
  The slot keeps its level, and the line member placed is the stage it would be at that level (e.g. Lairon at Lv33).
- **Habitat:** caves take no Grass lines, and no Bug/Flying lines unless they are also Rock/Ground/Steel/Ghost/Dark.
  Lost Tower and Old Chateau take only Ghost/Psychic/Dark. Snow areas take only Ice/Water. Lines found only on water stay on water.
  Only Water lines go into surf or rod slots, with at most 2 new species per water table per location.
- **Spread:** at most 2 new lines per location (3 in the last pass). Land slots 4–11 only.
- Locations are counted as in [encounter_spread.md](encounter_spread.md): identical tables count once, and the edit is applied to every map in the location.

## Result: locations per line (after both passes)

| Locations | Lines before | Lines after |
|---|---|---|
| 0 | 17 | 17 |
| 1 | 117 | 22 |
| 2 | 23 | 4 |
| 3 | 11 | 13 |
| 4 | 10 | 28 |
| 5 | 0 | 82 |
| 6 | 5 | 7 |
| 7 | 2 | 10 |
| 8 | 1 | 3 |
| 9 | 3 | 2 |
| 10 | 4 | 6 |
| 11 | 2 | 5 |
| 12 | 1 | 2 |
| 13 | 3 | 2 |
| 14 | 2 | 1 |
| 15 | 0 | 2 |
| 16 | 3 | 1 |
| 17 | 1 | 1 |
| 18 | 1 | 0 |
| 19 | 1 | 1 |
| 20 | 1 | 0 |
| 23 | 1 | 1 |
| 27 | 0 | 1 |
| 33 | 1 | 0 |
| 44 | 1 | 1 |
| 46 | 1 | 0 |

## Result: most common lines (after both passes)

| Line | Slots before | Slots after | Locations before | Locations after |
|---|---|---|---|---|
| Magikarp | 375 | 312 | 44 | 44 |
| Psyduck | 96 | 77 | 19 | 19 |
| Geodude | 89 | 45 | 33 | 23 |
| Zubat | 81 | 45 | 46 | 27 |
| Goldeen | 77 | 76 | 13 | 13 |
| Barboach | 70 | 65 | 14 | 14 |
| Wooper | 57 | 56 | 7 | 7 |
| Finneon | 54 | 54 | 9 | 9 |
| Chingling | 42 | 38 | 20 | 17 |
| Tentacool | 39 | 36 | 16 | 15 |
| Remoraid | 38 | 38 | 7 | 7 |
| Bidoof | 34 | 20 | 23 | 11 |
| Shellos | 34 | 33 | 8 | 8 |
| Gastly | 33 | 29 | 9 | 9 |
| Onix | 28 | 25 | 11 | 11 |

**Hand-picked (16):** the automatic pass left Pidgey, Spinda, Dunsparce, Zigzagoon, Slugma, Tauros, Lickitung, Taillow, Farfetchd, Bagon, Magby, Torkoal, Poochyena, Elekid, Teddiursa, Dratini at 1 location. Each was placed by hand on a free slot near its level. Five share a type with what they replace; the rest were chosen for habitat (marked in the *Hand-picked* column). No boosted line is left at 1 location.

## Water and cave pass

A second pass of 102 edits, run after the edits above. It shrinks the biggest *slot* holders and gives those slots to lines with few slots. Lines with fewer slots gain more, so the curve keeps its shape.

- **Water** (55 edits): only Water lines (plus Dratini) with ≤25 slots and <10 locations. Taken only from duplicate Magikarp/Psyduck/Barboach-line surf and rod slots (Gyarados, Golduck and Whiscash included). Floors: Magikarp ≥240 slots, Psyduck ≥70, Barboach ≥50.
  Lines with ≤8 slots may gain 4, others 2. Sea lines (Staryu, Chinchou, Horsea, Qwilfish, Corsola, Clamperl, Shellder, Luvdisc, Relicanth, Krabby, Seel, Spheal, Carvanha) only go to sea tables, and freshwater lines (Poliwag, Surskit, Lotad, Corphish, Feebas, Slowpoke, Azurill, Lapras, Dratini) only to fresh ones.
  The slot level must be within 12 of the line's average location level. At most 2 new species per water table.
- **Caves** (47 edits): only cave-suited lines (Rock/Ground/Steel/Poison/Ghost/Dark/Psychic/Fighting/Dragon/Ice, no Water or Grass, no Bug unless also Rock/Ground) with ≤6 slots and <10 locations. Each may gain 2.
  Taken only from Zubat- and Geodude-line slots 4–11. A slot can go if the line keeps another slot or a day/night slot on that map. If it would be the line's last slot there, it can only go while the line still has 30+ locations. Floors: 45 slots each.
  The area is within 10 levels of the line's average, the slot within 11, and at most 5 new species per cave in total.

| Line | Slots before | Slots after | Locations before | Locations after |
|---|---|---|---|---|
| Magikarp | 344 | 312 | 44 | 44 |
| Psyduck | 95 | 77 | 19 | 19 |
| Barboach | 70 | 65 | 14 | 14 |
| Zubat | 68 | 45 | 45 | 27 |
| Geodude | 69 | 45 | 31 | 23 |

Gained slots: Snorunt 0→2, Absol 2→4, Croagunk 2→4, Drifloon 2→4, Houndour 2→4, Koffing 2→4, Nidoran F 2→3, Nidoran M 2→4, Poochyena 2→4, Sableye 2→4, Sandshrew 2→3, Seviper 2→4, Slugma 2→3, Staryu 2→4, Aron 3→4, Baltoy 3→4, Beldum 3→4, Bonsly 3→4, Chinchou 3→5, Clamperl 3→5, Corsola 3→7, Cubone 3→4, Diglett 3→4, Drowzee 3→4, Ekans 3→4, Gligar 3→4, Grimer 3→4, Gulpin 3→4, Krabby 3→4, Lapras 3→7, Larvitar 3→4, Makuhita 3→4, Mankey 3→4, Mawile 3→4, Mime Jr 3→4, Misdreavus 3→4, Murkrow 3→4, Nincada 3→4, Numel 3→4, Phanpy 3→4, Poliwag 3→7, Qwilfish 3→4, Riolu 3→4, Seel 3→4, Shellder 3→7, Slowpoke 3→7, Smoochum 3→4, Stunky 3→4, Surskit 3→7, Corphish 4→8, Dratini 4→8, Lotad 4→8, Feebas 7→11, Azurill 8→12, Buizel 17→19.

No water slot was free within range for: Carvanha, Relicanth, Wailmer, Spheal, Luvdisc, Mantyke, Horsea. Same in caves for: Abra, Shuppet, Magnemite, Tyrogue, Girafarig, Ralts, Swinub, Trapinch, Spoink, Rhyhorn, Wynaut.

## Third pass: at least 5 slots

A third pass of 216 edits gets every non-special line to **at least 5 slots**. Non-special means a Regular line that is catchable, and not a starter, Trophy Garden-only (Pichu, Igglybuff, Meowth, Ditto, Eevee, Porygon, Plusle, Minun, Castform) or Unown. Here a slot is any land slot 0–11, day/night slot, surf slot or rod slot, counted once per location. Swarms are ignored throughout this plan.

- **Who gains:** 104 lines that had fewer than 5 slots, lowest first, one slot at a time until each has 5.
- **Who gives:** lines with 15+ slots, down to at most half of their slots (min 10). The donor's line must stay at that location, or still have 10+ locations if it would leave.
- **Which slots:** land slots 0–11 and the day/night slots (slots 0–1 are fine, since swarms are ignored). Water slots go only to Water lines (with sea/fresh matching).
- Same level, habitat and evolution-stage rules as before. The type should match where possible (it does in 134 of 216). A line may get extra slots at a location it is already in. At most 4 new species per location in this pass.
- The last 7 slots (Spinarak, Stantler, Sunkern, Vulpix, Weedle, Zangoose, Zigzagoon) were hand-picked, 6 of them with a type match.

| Slots | Lines (after) |
|---|---|
| 5 | 113 |
| 6 | 6 |
| 7 | 7 |
| 8 | 6 |
| 9 | 2 |
| 10+ | 39 |

Donors (slots before → after): Magikarp 312→303, Zubat 138→102, Geodude 86→66, Psyduck 86→83, Gastly 57→52, Wooper 56→43, Finneon 54→52, Meditite 51→38, Shellos 44→29, Bidoof 39→20, Chingling 38→33, Starly 37→15, Buizel 35→25, Snover 28→26, Wingull 22→20, Hoothoot 21→10, Bronzor 20→17, Budew 20→13, Azurill 19→15, Kricketot 19→12, Wurmple 15→8.

## Edits

460 edits, by line.

| Line | Places | Location | Avg Lv | Method | Slot | Lv | Replaces | Donor loses location | Pass | Note |
|---|---|---|---|---|---|---|---|---|---|---|
| Abra | Kadabra | Turnback Cave Entrance (+6 same-table maps) | 16.7 | Land | 7 | 16 | Chingling |  | 5-slot |  |
| Absol | Absol | Mt Coronet 1F Tunnel Room | 37.5 | Land | 8 | 38 | Golbat |  | cave |  |
| Absol | Absol | Mt Coronet 5F | 37.7 | Night | 0 | 37 | Golbat | yes (Zubat) | 5-slot | no type match |
| Absol | Absol | Mt Coronet 6F | 38.0 | Land | 8 | 38 | Golbat |  | cave |  |
| Aron | Lairon | Iron Island B3F | 31.2 | Land | 4 | 33 | Graveler |  | locations |  |
| Aron | Lairon | Iron Island B1F Left Room (+1 same-table maps) | 31.4 | Land | 4 | 32 | Graveler |  | locations |  |
| Aron | Aron | Iron Island 1F | 31.4 | Land | 0 | 31 | Geodude |  | 5-slot |  |
| Aron | Lairon | Mt Coronet 1F North Room 2 | 33.5 | Land | 10 | 34 | Golbat |  | cave |  |
| Azurill | Azumarill | Mt Coronet 1F South | 18.5 | Super Rod | 1 | 30–40 | Whiscash |  | water |  |
| Azurill | Azumarill | Route 214 | 22.8 | Surf | 3 | 20–40 | Golduck |  | water |  |
| Azurill | Azumarill | Sendoff Spring | 38.4 | Surf | 0 | 20–40 | Golduck |  | water |  |
| Azurill | Azumarill | Lake Acuity | 39.5 | Surf | 0 | 20–30 | Psyduck |  | water |  |
| Bagon | Bagon | Great Marsh 4 | 28.2 | Land | 5 | 29 | Quagsire |  | 5-slot | no type match |
| Bagon | Shelgon | Route 211 East | 28.7 | Land | 8 | 30 | Machoke |  | hand-picked | no type match; mountain route |
| Bagon | Bagon | Route 211 East | 28.7 | Night | 0 | 28 | Zubat | yes (Zubat) | 5-slot | no type match |
| Bagon | Shelgon | Fuego Ironworks Outside | 29.5 | Land | 5 | 30 | Gastrodon |  | 5-slot | no type match |
| Baltoy | Baltoy | Wayward Cave 1F | 18.4 | Land | 6 | 19 | Geodude |  | cave |  |
| Baltoy | Baltoy | Ruin Maniac Cave Short | 22.7 | Day | 0 | 21 | Geodude |  | 5-slot |  |
| Baltoy | Baltoy | Ruin Maniac Cave Long | 23.7 | Land | 4 | 24 | Geodude |  | locations |  |
| Baltoy | Baltoy | Maniac Tunnel | 24.7 | Land | 6 | 25 | Geodude |  | locations |  |
| Beldum | Metang | Turnback Cave Pillar 3 Room 1 (+6 same-table maps) | 36.7 | Land | 6 | 38 | Golbat |  | cave |  |
| Beldum | Metang | Mt Coronet 2F (+1 same-table maps) | 37.5 | Land | 10 | 38 | Solrock | yes (Solrock) | locations |  |
| Beldum | Metang | Mt Coronet 4F Rooms 1 And 2 | 37.5 | Land | 10 | 38 | Solrock | yes (Solrock) | locations |  |
| Beldum | Metang | Mt Coronet 4F Room 3 | 37.6 | Day | 0 | 37 | Medicham |  | 5-slot |  |
| Bellsprout | Bellsprout | Eterna Forest | 11.7 | Land | 11 | 14 | Dustox |  | 5-slot |  |
| Bellsprout | Bellsprout | Route 209 | 18.5 | Land | 7 | 20 | Roselia |  | locations |  |
| Bellsprout | Bellsprout | Route 208 | 18.6 | Night | 0 | 19 | Zubat | yes (Zubat) | 5-slot |  |
| Bellsprout | Bellsprout | Route 210 South | 19.8 | Land | 1 | 18 | Geodude | yes (Geodude) | 5-slot | no type match |
| Bonsly | Sudowoodo | Maniac Tunnel | 24.7 | Day | 0 | 23 | Geodude |  | 5-slot |  |
| Bonsly | Sudowoodo | Iron Island B1F Left Room (+1 same-table maps) | 31.4 | Land | 5 | 33 | Graveler |  | cave |  |
| Buizel | Buizel | Route 212 North | 22.7 | Surf | 0 | 20–30 | Psyduck |  | water |  |
| Buizel | Buizel | Celestic Town | 27.0 | Surf | 0 | 20–30 | Psyduck |  | water |  |
| Buneary | Buneary | Route 201 | 2.5 | Land | 7 | 3 | Bidoof |  | locations |  |
| Buneary | Buneary | Route 202 | 3.1 | Day | 0 | 4 | Starly |  | 5-slot |  |
| Buneary | Buneary | Route 203 | 4.9 | Day | 0 | 5 | Starly |  | 5-slot |  |
| Buneary | Buneary | Route 207 | 5.9 | Land | 1 | 5 | Geodude | yes (Geodude) | 5-slot | no type match |
| Cacnea | Cacnea | Route 212 North | 22.7 | Land | 8 | 24 | Roselia |  | locations |  |
| Cacnea | Cacnea | Route 214 | 22.8 | Night | 1 | 22 | Zubat | yes (Zubat) | 5-slot | no type match |
| Cacnea | Cacnea | Route 212 South | 24.4 | Day | 1 | 24 | Shellos |  | 5-slot | no type match |
| Cacnea | Cacnea | Route 213 | 24.6 | Land | 0 | 24 | Shellos |  | 5-slot | no type match |
| Carnivine | Carnivine | Great Marsh 4 | 28.2 | Land | 4 | 28 | Tangela |  | locations |  |
| Carnivine | Carnivine | Route 211 East | 28.7 | Day | 0 | 28 | Meditite |  | 5-slot | no type match |
| Carnivine | Carnivine | Route 221 | 29.5 | Day | 0 | 28 | Roselia |  | 5-slot |  |
| Carnivine | Carnivine | Route 218 | 29.6 | Land | 9 | 30 | Gastrodon |  | 5-slot | no type match |
| Caterpie | Metapod | Route 204 North | 9.4 | Night | 0 | 9 | Kricketot |  | 5-slot |  |
| Caterpie | Butterfree | Route 205 North | 13.2 | Night | 1 | 12 | Hoothoot | yes (Hoothoot) | 5-slot |  |
| Caterpie | Butterfree | Route 211 West | 14.5 | Night | 0 | 14 | Zubat | yes (Zubat) | 5-slot |  |
| Chinchou | Lanturn | Route 213 | 24.6 | Super Rod | 0 | 30–40 | Gyarados |  | water |  |
| Chinchou | Chinchou | Celestic Town | 27.0 | Good Rod | 0 | 15–20 | Magikarp |  | locations |  |
| Chinchou | Chinchou | Eterna City | 27.0 | Good Rod | 0 | 15–20 | Magikarp |  | locations |  |
| Chinchou | Chinchou | Route 223 | 38.0 | Good Rod | 0 | 15–20 | Magikarp |  | water |  |
| Clamperl | Clamperl | Route 213 | 24.6 | Good Rod | 0 | 15–20 | Magikarp |  | water |  |
| Clamperl | Clamperl | Great Marsh 1 | 29.2 | Good Rod | 0 | 15–20 | Magikarp |  | locations |  |
| Clamperl | Clamperl | Fuego Ironworks Outside | 29.5 | Good Rod | 0 | 15–20 | Magikarp |  | locations |  |
| Clamperl | Clamperl | Route 222 | 39.5 | Good Rod | 0 | 15–20 | Magikarp |  | water |  |
| Corphish | Corphish | Oreburgh Gate B1F | 8.1 | Good Rod | 0 | 15–20 | Magikarp |  | water |  |
| Corphish | Corphish | Route 204 North | 9.4 | Surf | 0 | 20–30 | Psyduck |  | water |  |
| Corphish | Corphish | Route 205 North | 13.2 | Surf | 0 | 20–30 | Psyduck |  | water |  |
| Corphish | Corphish | Route 209 | 18.5 | Surf | 0 | 20–30 | Psyduck |  | water |  |
| Corphish | Corphish | Iron Island | 27.0 | Good Rod | 0 | 15–20 | Magikarp |  | locations |  |
| Corphish | Corphish | Twinleaf Town | 27.0 | Good Rod | 0 | 15–20 | Magikarp |  | locations |  |
| Corsola | Corsola | Valley Windworks Outside | 10.2 | Old Rod | 4 | 5–15 | Magikarp |  | water |  |
| Corsola | Corsola | Route 205 South | 10.4 | Good Rod | 0 | 15–20 | Magikarp |  | water |  |
| Corsola | Corsola | Route 214 | 22.8 | Good Rod | 0 | 15–20 | Magikarp |  | locations |  |
| Corsola | Corsola | Route 212 South | 24.4 | Good Rod | 0 | 15–20 | Magikarp |  | locations |  |
| Corsola | Corsola | Pastoria City | 26.5 | Old Rod | 4 | 5–15 | Magikarp |  | water |  |
| Corsola | Corsola | Canalave City | 27.0 | Old Rod | 4 | 5–15 | Magikarp |  | water |  |
| Croagunk | Croagunk | Turnback Cave Pillar 2 Room 1 | 26.4 | Day | 1 | 27 | Golbat |  | 5-slot |  |
| Croagunk | Croagunk | Turnback Cave Pillar 2 Room 2 (+4 same-table maps) | 26.7 | Land | 5 | 27 | Golbat |  | cave |  |
| Croagunk | Croagunk | Iron Island B3F | 31.2 | Land | 8 | 31 | Graveler |  | cave |  |
| Cubone | Cubone | Ravaged Path | 4.8 | Land | 5 | 3 | Zubat |  | cave |  |
| Cubone | Cubone | Route 207 | 5.9 | Land | 7 | 6 | Geodude |  | locations |  |
| Cubone | Cubone | Oreburgh Mine B1F | 6.2 | Land | 0 | 5 | Geodude |  | 5-slot |  |
| Cubone | Cubone | Oreburgh Gate B1F | 8.1 | Land | 7 | 8 | Geodude | yes (Geodude) | locations |  |
| Delibird | Delibird | Acuity Lakefront | 33.5 | Land | 6 | 34 | Snover |  | locations |  |
| Delibird | Delibird | Acuity Lakefront | 33.5 | Day | 1 | 32 | Snover |  | 5-slot |  |
| Delibird | Delibird | Route 216 | 33.6 | Land | 9 | 35 | Snover |  | locations |  |
| Delibird | Delibird | Route 216 | 33.6 | Night | 0 | 32 | Zubat | yes (Zubat) | 5-slot |  |
| Diglett | Diglett | Ravaged Path | 4.8 | Land | 7 | 6 | Zubat |  | cave |  |
| Diglett | Diglett | Oreburgh Gate 1F | 6.1 | Land | 7 | 7 | Geodude | yes (Geodude) | locations |  |
| Diglett | Diglett | Oreburgh Mine B1F | 6.2 | Land | 4 | 4 | Geodude |  | locations |  |
| Diglett | Diglett | Oreburgh Mine B2F | 6.6 | Land | 0 | 6 | Geodude |  | 5-slot |  |
| Doduo | Doduo | Route 202 | 3.1 | Day | 1 | 3 | Bidoof |  | 5-slot |  |
| Doduo | Doduo | Lake Verity (+1 same-table maps) | 3.3 | Land | 5 | 3 | Bidoof |  | locations |  |
| Doduo | Doduo | Route 204 South | 4.4 | Night | 1 | 3 | Zubat | yes (Zubat) | 5-slot |  |
| Doduo | Doduo | Eterna Forest | 11.7 | Land | 10 | 14 | Beautifly |  | 5-slot |  |
| Dratini | Dragonair | Route 208 | 18.6 | Surf | 2 | 20–40 | Golduck |  | water |  |
| Dratini | Dragonair | Route 214 | 22.8 | Super Rod | 0 | 30–40 | Gyarados |  | water |  |
| Dratini | Dragonair | Route 210 North | 28.3 | Good Rod | 3 | 25–35 | Whiscash |  | water |  |
| Dratini | Dragonair | Mt Coronet B1F | 33.5 | Super Rod | 1 | 30–40 | Whiscash |  | water |  |
| Dratini | Dragonair | Sendoff Spring | 38.4 | Super Rod | 1 | 30–40 | Seaking |  | hand-picked | Super Rod in a spring |
| Drifloon | Drifloon | Ravaged Path | 4.8 | Land | 4 | 3 | Zubat |  | locations |  |
| Drifloon | Drifloon | Oreburgh Gate 1F | 6.1 | Land | 5 | 5 | Zubat |  | cave |  |
| Drifloon | Drifloon | Oreburgh Mine B1F | 6.2 | Land | 9 | 7 | Zubat |  | locations |  |
| Drifloon | Drifloon | Oreburgh Gate B1F | 8.1 | Land | 5 | 8 | Zubat |  | cave |  |
| Drowzee | Drowzee | Turnback Cave Entrance (+6 same-table maps) | 16.7 | Land | 11 | 18 | Lunatone | yes (Lunatone) | locations |  |
| Drowzee | Drowzee | Wayward Cave 1F | 18.4 | Land | 7 | 20 | Geodude |  | cave |  |
| Drowzee | Drowzee | Mt Coronet 1F South | 18.5 | Day | 0 | 18 | Meditite |  | 5-slot |  |
| Drowzee | Drowzee | Wayward Cave B1F | 18.8 | Land | 4 | 20 | Bronzor |  | locations |  |
| Dunsparce | Dunsparce | Route 209 | 18.5 | Land | 1 | 18 | Bibarel | yes (Bidoof) | 5-slot |  |
| Dunsparce | Dunsparce | Route 210 South | 19.8 | Night | 0 | 21 | Noctowl |  | 5-slot |  |
| Dunsparce | Dunsparce | Route 212 North | 22.7 | Land | 5 | 21 | Staravia |  | hand-picked | Normal match |
| Dunsparce | Dunsparce | Route 214 | 22.8 | Land | 1 | 21 | Geodude |  | 5-slot | no type match |
| Ekans | Ekans | Mt Coronet 1F North Room 1 | 14.5 | Land | 8 | 15 | Zubat |  | locations |  |
| Ekans | Ekans | Turnback Cave Entrance (+6 same-table maps) | 16.7 | Land | 5 | 17 | Golbat |  | locations |  |
| Ekans | Ekans | Wayward Cave 1F | 18.4 | Day | 1 | 19 | Zubat |  | 5-slot |  |
| Ekans | Ekans | Mt Coronet 1F South | 18.5 | Land | 10 | 19 | Zubat |  | cave |  |
| Electrike | Electrike | Route 204 North | 9.4 | Night | 1 | 8 | Zubat | yes (Zubat) | 5-slot | no type match |
| Electrike | Electrike | Route 205 South | 10.4 | Land | 6 | 9 | Pachirisu |  | locations |  |
| Electrike | Electrike | Route 205 South | 10.4 | Day | 0 | 10 | Buizel |  | 5-slot | no type match |
| Electrike | Electrike | Eterna Forest | 11.7 | Day | 0 | 10 | Wurmple |  | 5-slot | no type match |
| Elekid | Electabuzz | Mt Coronet Outside South | 38.4 | Land | 4 | 40 | Machoke | yes (Machop) | hand-picked | no type match; mountain |
| Elekid | Electabuzz | Lake Valor | 39.7 | Land | 4 | 40 | Golduck |  | 5-slot | no type match |
| Exeggcute | Exeggcute | Route 209 Lost Tower 1F (+1 same-table maps) | 18.5 | Day | 0 | 19 | Gastly |  | 5-slot | no type match |
| Exeggcute | Exeggcute | Route 209 Lost Tower 5F | 20.5 | Land | 6 | 21 | Zubat |  | 5-slot | no type match |
| Exeggcute | Exeggcute | Route 215 | 20.6 | Land | 7 | 21 | Kadabra |  | locations |  |
| Exeggcute | Exeggcute | Route 211 East | 28.7 | Land | 4 | 28 | Chingling |  | locations |  |
| Farfetchd | Farfetchd | Great Marsh 3 | 28.2 | Night | 0 | 28 | Noctowl |  | 5-slot |  |
| Farfetchd | Farfetchd | Great Marsh 1 | 29.2 | Land | 4 | 29 | Wooper |  | hand-picked | no type match; marsh reeds |
| Farfetchd | Farfetchd | Great Marsh 1 | 29.2 | Land | 1 | 28 | Bibarel | yes (Bidoof) | 5-slot |  |
| Farfetchd | Farfetchd | Great Marsh 2 | 29.2 | Land | 1 | 28 | Bibarel | yes (Bidoof) | 5-slot |  |
| Feebas | Milotic | Route 209 | 18.5 | Surf | 2 | 20–40 | Golduck |  | water |  |
| Feebas | Milotic | Route 208 | 18.6 | Surf | 3 | 20–40 | Golduck |  | water |  |
| Feebas | Feebas | Canalave City | 27.0 | Good Rod | 0 | 15–20 | Magikarp |  | locations |  |
| Feebas | Feebas | Route 220 | 27.0 | Good Rod | 0 | 15–20 | Magikarp |  | locations |  |
| Feebas | Milotic | Route 210 North | 28.3 | Surf | 0 | 20–30 | Psyduck |  | water |  |
| Feebas | Milotic | Lake Valor | 39.7 | Surf | 0 | 20–30 | Psyduck |  | water |  |
| Girafarig | Girafarig | Turnback Cave Pillar 2 Room 2 (+4 same-table maps) | 26.7 | Land | 7 | 26 | Chingling |  | 5-slot |  |
| Glameow | Purugly | Sendoff Spring | 38.4 | Day | 1 | 38 | Staravia |  | 5-slot |  |
| Glameow | Purugly | Mt Coronet Outside North | 38.4 | Night | 1 | 39 | Noctowl | yes (Hoothoot) | 5-slot |  |
| Glameow | Purugly | Mt Coronet Outside South | 38.4 | Day | 0 | 38 | Medicham |  | 5-slot | no type match |
| Gligar | Gligar | Mt Coronet 1F South | 18.5 | Land | 8 | 19 | Zubat |  | locations |  |
| Gligar | Gligar | Ruin Maniac Cave Short | 22.7 | Land | 7 | 23 | Geodude |  | cave |  |
| Gligar | Gligar | Ruin Maniac Cave Long | 23.7 | Land | 5 | 24 | Geodude |  | locations |  |
| Grimer | Grimer | Wayward Cave 1F | 18.4 | Land | 8 | 17 | Zubat |  | locations |  |
| Grimer | Grimer | Ruin Maniac Cave Long | 23.7 | Land | 8 | 24 | Geodude |  | cave |  |
| Grimer | Grimer | Turnback Cave Pillar 2 Room 1 | 26.4 | Land | 4 | 27 | Haunter |  | locations |  |
| Grimer | Grimer | Turnback Cave Pillar 2 Room 2 (+4 same-table maps) | 26.7 | Day | 1 | 27 | Golbat |  | 5-slot |  |
| Growlithe | Growlithe | Route 203 | 4.9 | Night | 0 | 5 | Kricketot |  | 5-slot | no type match |
| Growlithe | Growlithe | Route 207 | 5.9 | Night | 1 | 5 | Zubat | yes (Zubat) | 5-slot | no type match |
| Growlithe | Growlithe | Valley Windworks Outside | 10.2 | Day | 1 | 10 | Shellos |  | 5-slot | no type match |
| Gulpin | Swalot | Turnback Cave Pillar 2 Room 2 (+4 same-table maps) | 26.7 | Land | 4 | 27 | Haunter |  | locations |  |
| Gulpin | Swalot | Iron Island B3F | 31.2 | Day | 0 | 31 | Golbat |  | 5-slot |  |
| Gulpin | Swalot | Iron Island 1F | 31.4 | Land | 8 | 30 | Geodude |  | cave |  |
| Gulpin | Swalot | Turnback Cave Giratina Room | 36.5 | Land | 5 | 37 | Golbat |  | locations |  |
| Happiny | Chansey | Route 215 | 20.6 | Land | 0 | 19 | Staravia |  | 5-slot |  |
| Happiny | Chansey | Route 212 North | 22.7 | Land | 9 | 23 | Marill |  | 5-slot | no type match |
| Hoppip | Hoppip | Route 201 | 2.5 | Land | 4 | 3 | Starly |  | locations |  |
| Hoppip | Hoppip | Route 204 South | 4.4 | Day | 1 | 3 | Budew |  | 5-slot |  |
| Hoppip | Hoppip | Route 203 | 4.9 | Night | 1 | 4 | Zubat | yes (Zubat) | 5-slot |  |
| Hoppip | Hoppip | Route 205 North | 13.2 | Land | 10 | 15 | Beautifly |  | 5-slot |  |
| Horsea | Seadra | Eterna City | 27.0 | Super Rod | 0 | 30–40 | Gyarados |  | locations |  |
| Horsea | Seadra | Route 219 | 27.0 | Super Rod | 0 | 30–40 | Gyarados |  | locations |  |
| Horsea | Seadra | Canalave City | 27.0 | Super Rod | 1 | 30–40 | Lumineon |  | 5-slot |  |
| Horsea | Horsea | Route 220 | 27.0 | Good Rod | 2 | 10–25 | Magikarp |  | 5-slot |  |
| Houndour | Houndoom | Maniac Tunnel | 24.7 | Land | 8 | 25 | Geodude |  | cave |  |
| Houndour | Houndoom | Iron Island B1F Left Room (+1 same-table maps) | 31.4 | Land | 8 | 30 | Graveler |  | cave |  |
| Illumise | Illumise | Valor Lakefront | 26.8 | Night | 0 | 26 | Kricketune |  | 5-slot |  |
| Illumise | Illumise | Great Marsh 5 | 27.2 | Land | 4 | 27 | Yanma |  | locations |  |
| Illumise | Illumise | Great Marsh 3 | 28.2 | Land | 0 | 27 | Wooper |  | 5-slot | no type match |
| Illumise | Illumise | Fuego Ironworks Outside | 29.5 | Land | 9 | 31 | Gastrodon |  | 5-slot | no type match |
| Kangaskhan | Kangaskhan | Valor Lakefront | 26.8 | Land | 7 | 26 | Bibarel |  | locations |  |
| Kangaskhan | Kangaskhan | Great Marsh 5 | 27.2 | Day | 0 | 27 | Bibarel |  | 5-slot |  |
| Kangaskhan | Kangaskhan | Great Marsh 6 | 27.2 | Day | 0 | 27 | Bibarel |  | 5-slot |  |
| Kangaskhan | Kangaskhan | Great Marsh 1 | 29.2 | Night | 0 | 28 | Noctowl |  | 5-slot |  |
| Kecleon | Kecleon | Valor Lakefront | 26.8 | Land | 9 | 27 | Bibarel |  | locations |  |
| Kecleon | Kecleon | Great Marsh 3 | 28.2 | Day | 0 | 28 | Bibarel |  | 5-slot |  |
| Kecleon | Kecleon | Great Marsh 4 | 28.2 | Night | 0 | 28 | Noctowl |  | 5-slot |  |
| Kecleon | Kecleon | Route 218 | 29.6 | Land | 8 | 31 | Floatzel |  | 5-slot | no type match |
| Koffing | Koffing | Iron Island B1F Left Room (+1 same-table maps) | 31.4 | Day | 0 | 30 | Golbat |  | 5-slot |  |
| Koffing | Koffing | Iron Island B2F Left Room (+1 same-table maps) | 32.5 | Land | 4 | 33 | Graveler |  | cave |  |
| Koffing | Weezing | Turnback Cave Giratina Room | 36.5 | Land | 6 | 38 | Golbat |  | cave |  |
| Krabby | Krabby | Pastoria City | 26.5 | Good Rod | 0 | 15–20 | Magikarp |  | water |  |
| Krabby | Krabby | Route 219 | 27.0 | Good Rod | 2 | 10–25 | Magikarp |  | 5-slot |  |
| Krabby | Krabby | Great Marsh 4 | 28.2 | Good Rod | 0 | 15–20 | Magikarp |  | locations |  |
| Krabby | Krabby | Great Marsh 2 | 29.2 | Good Rod | 0 | 15–20 | Magikarp |  | locations |  |
| Lapras | Lapras | Route 212 North | 22.7 | Surf | 2 | 20–40 | Golduck |  | water |  |
| Lapras | Lapras | Eterna City | 27.0 | Super Rod | 1 | 30–40 | Whiscash |  | water |  |
| Lapras | Lapras | Celestic Town | 27.0 | Surf | 2 | 20–40 | Golduck |  | water |  |
| Lapras | Lapras | Twinleaf Town | 27.0 | Surf | 2 | 20–40 | Golduck |  | water |  |
| Lapras | Lapras | Route 223 | 38.0 | Surf | 0 | 30–50 | Tentacruel | yes (Tentacool) | locations |  |
| Lapras | Lapras | Lake Valor | 39.7 | Super Rod | 0 | 30–40 | Gyarados |  | locations |  |
| Larvitar | Larvitar | Wayward Cave 1F | 18.4 | Land | 10 | 17 | Zubat |  | cave |  |
| Larvitar | Larvitar | Mt Coronet 1F South | 18.5 | Land | 1 | 19 | Geodude | yes (Geodude) | 5-slot |  |
| Larvitar | Larvitar | Wayward Cave B1F | 18.8 | Land | 7 | 20 | Geodude |  | locations |  |
| Larvitar | Larvitar | Ruin Maniac Cave Short | 22.7 | Land | 4 | 23 | Geodude |  | locations |  |
| Ledyba | Ledyba | Route 201 | 2.5 | Day | 0 | 3 | Starly |  | 5-slot |  |
| Ledyba | Ledyba | Route 202 | 3.1 | Land | 6 | 4 | Starly |  | locations |  |
| Ledyba | Ledyba | Route 207 | 5.9 | Night | 0 | 6 | Kricketot |  | 5-slot |  |
| Ledyba | Ledyba | Valley Windworks Outside | 10.2 | Land | 5 | 11 | Shellos |  | 5-slot | no type match |
| Lickitung | Lickitung | Route 206 | 17.3 | Land | 9 | 18 | Geodude | yes (Geodude) | 5-slot | no type match |
| Lickitung | Lickitung | Route 209 | 18.5 | Land | 6 | 18 | Ralts |  | hand-picked | no type match; grass route |
| Lickitung | Lickitung | Route 208 | 18.6 | Land | 1 | 18 | Bidoof | yes (Bidoof) | 5-slot |  |
| Lickitung | Lickitung | Route 210 South | 19.8 | Land | 0 | 19 | Staravia | yes (Starly) | 5-slot |  |
| Lotad | Lotad | Ravaged Path | 4.8 | Old Rod | 4 | 5–15 | Magikarp |  | water |  |
| Lotad | Lotad | Route 205 North | 13.2 | Old Rod | 4 | 5–15 | Magikarp |  | water |  |
| Lotad | Lotad | Route 209 | 18.5 | Old Rod | 4 | 5–15 | Magikarp |  | water |  |
| Lotad | Lotad | Route 214 | 22.8 | Old Rod | 4 | 5–15 | Magikarp |  | water |  |
| Luvdisc | Luvdisc | Mt Coronet B1F | 33.5 | Super Rod | 0 | 30–40 | Gyarados |  | locations |  |
| Luvdisc | Luvdisc | Sunyshore City | 37.0 | Surf | 2 | 30–50 | Tentacruel |  | locations |  |
| Luvdisc | Luvdisc | Route 223 | 38.0 | Super Rod | 0 | 30–55 | Gyarados |  | 5-slot |  |
| Luvdisc | Luvdisc | Route 222 | 39.5 | Super Rod | 2 | 40–55 | Gyarados |  | 5-slot |  |
| Magby | Magby | Route 210 North | 28.3 | Land | 4 | 29 | Meditite |  | hand-picked | no type match; no free Fire slot nearby |
| Makuhita | Makuhita | Oreburgh Mine B1F | 6.2 | Land | 8 | 8 | Geodude |  | cave |  |
| Makuhita | Makuhita | Oreburgh Gate B1F | 8.1 | Day | 0 | 7 | Zubat |  | 5-slot | no type match |
| Makuhita | Makuhita | Mt Coronet 1F North Room 1 | 14.5 | Land | 4 | 16 | Machop | yes (Machop) | locations |  |
| Makuhita | Makuhita | Route 206 | 17.3 | Land | 8 | 19 | Machop | yes (Machop) | locations |  |
| Mankey | Mankey | Route 211 West | 14.5 | Land | 8 | 15 | Machop |  | locations |  |
| Mankey | Mankey | Mt Coronet 1F South | 18.5 | Land | 4 | 20 | Machop | yes (Machop) | locations |  |
| Mankey | Mankey | Wayward Cave B1F | 18.8 | Night | 1 | 19 | Zubat |  | 5-slot | no type match |
| Mankey | Mankey | Maniac Tunnel | 24.7 | Land | 10 | 25 | Geodude |  | cave |  |
| Mantyke | Mantyke | Mt Coronet 4F Rooms 1 And 2 | 37.5 | Surf | 2 | 20–40 | Golbat |  | locations |  |
| Mantyke | Mantyke | Sendoff Spring | 38.4 | Super Rod | 0 | 30–40 | Gyarados |  | locations |  |
| Mareep | Flaaffy | Route 214 | 22.8 | Day | 0 | 22 | Graveler |  | 5-slot | no type match |
| Mareep | Flaaffy | Route 212 South | 24.4 | Land | 1 | 24 | Quagsire |  | 5-slot | no type match |
| Mareep | Flaaffy | Route 213 | 24.6 | Land | 1 | 23 | Buizel |  | 5-slot | no type match |
| Mawile | Mawile | Mt Coronet B1F | 33.5 | Land | 10 | 34 | Golbat |  | cave |  |
| Mawile | Mawile | Mt Coronet 1F North Room 2 | 33.5 | Land | 0 | 33 | Bronzor | yes (Bronzor) | 5-slot |  |
| Miltank | Miltank | Route 212 North | 22.7 | Day | 0 | 23 | Staravia |  | 5-slot |  |
| Miltank | Miltank | Route 212 South | 24.4 | Land | 0 | 23 | Shellos |  | 5-slot | no type match |
| Miltank | Miltank | Valor Lakefront | 26.8 | Land | 11 | 27 | Bibarel |  | locations |  |
| Miltank | Miltank | Great Marsh 5 | 27.2 | Night | 0 | 27 | Hoothoot |  | 5-slot |  |
| Mime Jr | Mr Mime | Iron Island B2F Left Room (+1 same-table maps) | 32.5 | Land | 5 | 34 | Graveler |  | cave |  |
| Misdreavus | Misdreavus | Ruin Maniac Cave Short | 22.7 | Land | 8 | 23 | Geodude |  | cave |  |
| Murkrow | Murkrow | Ruin Maniac Cave Long | 23.7 | Land | 10 | 24 | Geodude |  | cave |  |
| Natu | Natu | Route 209 Lost Tower 1F (+1 same-table maps) | 18.5 | Land | 6 | 19 | Zubat | yes (Zubat) | locations |  |
| Natu | Natu | Route 209 Lost Tower 3F (+1 same-table maps) | 19.5 | Land | 4 | 19 | Zubat |  | 5-slot |  |
| Natu | Natu | Route 209 Lost Tower 5F | 20.5 | Land | 4 | 20 | Zubat |  | locations |  |
| Natu | Natu | Route 209 Lost Tower 5F | 20.5 | Land | 9 | 22 | Golbat |  | 5-slot |  |
| Nidoran F | Nidoran F | Mt Coronet 1F North Room 1 | 14.5 | Night | 0 | 14 | Zubat | yes (Zubat) | 5-slot |  |
| Nidoran F | Nidorina | Turnback Cave Entrance (+6 same-table maps) | 16.7 | Land | 6 | 18 | Golbat |  | cave |  |
| Nidoran F | Nidorina | Wayward Cave 1F | 18.4 | Night | 1 | 19 | Zubat |  | 5-slot |  |
| Nidoran M | Nidoran M | Oreburgh Gate 1F | 6.1 | Land | 8 | 7 | Zubat |  | cave |  |
| Nidoran M | Nidoran M | Oreburgh Gate B1F | 8.1 | Land | 0 | 6 | Zubat |  | 5-slot |  |
| Nidoran M | Nidoran M | Mt Coronet 1F North Room 1 | 14.5 | Land | 10 | 15 | Zubat |  | cave |  |
| Nincada | Nincada | Oreburgh Mine B1F | 6.2 | Land | 11 | 7 | Zubat |  | cave |  |
| Nincada | Nincada | Oreburgh Mine B2F | 6.6 | Land | 8 | 9 | Geodude |  | locations |  |
| Nincada | Nincada | Oreburgh Mine B2F | 6.6 | Land | 1 | 7 | Geodude | yes (Geodude) | 5-slot |  |
| Nincada | Nincada | Oreburgh Gate B1F | 8.1 | Land | 4 | 6 | Geodude |  | locations |  |
| Numel | Numel | Ruin Maniac Cave Short | 22.7 | Land | 5 | 23 | Geodude |  | locations |  |
| Numel | Numel | Maniac Tunnel | 24.7 | Day | 1 | 25 | Geodude |  | 5-slot |  |
| Numel | Camerupt | Iron Island B3F | 31.2 | Land | 5 | 34 | Graveler |  | locations |  |
| Numel | Numel | Iron Island 1F | 31.4 | Land | 9 | 31 | Graveler |  | cave |  |
| Oddish | Gloom | Great Marsh 3 | 28.2 | Land | 4 | 28 | Tangela |  | locations |  |
| Oddish | Gloom | Mt Coronet Outside North | 38.4 | Night | 0 | 38 | Golbat | yes (Zubat) | 5-slot |  |
| Oddish | Gloom | Mt Coronet Outside South | 38.4 | Night | 0 | 38 | Golbat | yes (Zubat) | 5-slot |  |
| Oddish | Gloom | Sendoff Spring | 38.4 | Night | 1 | 38 | Golbat | yes (Zubat) | 5-slot |  |
| Pachirisu | Pachirisu | Eterna Forest | 11.7 | Land | 6 | 12 | Silcoon |  | 5-slot | no type match |
| Pachirisu | Pachirisu | Route 211 West | 14.5 | Day | 1 | 15 | Meditite |  | 5-slot | no type match |
| Paras | Parasect | Route 212 North | 22.7 | Land | 10 | 24 | Roselia |  | locations |  |
| Paras | Parasect | Great Marsh 5 | 27.2 | Land | 0 | 26 | Wooper |  | 5-slot | no type match |
| Paras | Parasect | Great Marsh 1 | 29.2 | Land | 0 | 28 | Wooper |  | 5-slot | no type match |
| Paras | Parasect | Route 221 | 29.5 | Day | 1 | 29 | Roselia |  | 5-slot |  |
| Phanpy | Phanpy | Ravaged Path | 4.8 | Land | 8 | 6 | Zubat |  | cave |  |
| Phanpy | Phanpy | Oreburgh Gate 1F | 6.1 | Land | 4 | 5 | Geodude |  | locations |  |
| Phanpy | Phanpy | Oreburgh Mine B1F | 6.2 | Land | 1 | 6 | Geodude | yes (Geodude) | 5-slot |  |
| Phanpy | Phanpy | Oreburgh Mine B2F | 6.6 | Land | 5 | 8 | Geodude |  | locations |  |
| Pidgey | Pidgey | Route 206 | 17.3 | Night | 1 | 17 | Zubat | yes (Zubat) | 5-slot |  |
| Pidgey | Pidgeotto | Route 208 | 18.6 | Land | 7 | 19 | Bibarel |  | hand-picked | Normal match |
| Pidgey | Pidgeotto | Route 215 | 20.6 | Land | 1 | 20 | Marill |  | 5-slot | no type match |
| Pidgey | Pidgeotto | Route 213 | 24.6 | Land | 7 | 26 | Wingull |  | 5-slot |  |
| Pineco | Pineco | Ravaged Path | 4.8 | Day | 1 | 5 | Psyduck |  | 5-slot | no type match |
| Pinsir | Pinsir | Great Marsh 6 | 27.2 | Land | 8 | 28 | Yanma |  | locations |  |
| Pinsir | Pinsir | Great Marsh 4 | 28.2 | Land | 0 | 27 | Wooper |  | 5-slot | no type match |
| Pinsir | Pinsir | Route 211 East | 28.7 | Day | 1 | 29 | Meditite |  | 5-slot | no type match |
| Pinsir | Pinsir | Fuego Ironworks Outside | 29.5 | Day | 1 | 29 | Floatzel |  | 5-slot | no type match |
| Poliwag | Poliwhirl | Route 212 North | 22.7 | Super Rod | 0 | 30–40 | Gyarados |  | water |  |
| Poliwag | Poliwhirl | Route 214 | 22.8 | Surf | 2 | 20–40 | Golduck |  | water |  |
| Poliwag | Poliwhirl | Eterna City | 27.0 | Surf | 2 | 20–40 | Golduck |  | water |  |
| Poliwag | Poliwhirl | Route 210 North | 28.3 | Super Rod | 1 | 30–40 | Whiscash |  | water |  |
| Poliwag | Poliwhirl | Pokemon League | 38.0 | Surf | 3 | 30–50 | Tentacruel |  | locations |  |
| Poliwag | Poliwhirl | Route 222 | 39.5 | Super Rod | 0 | 30–40 | Gyarados |  | locations |  |
| Poochyena | Mightyena | Ruin Maniac Cave Short | 22.7 | Land | 6 | 23 | Geodude |  | cave |  |
| Poochyena | Mightyena | Route 212 South | 24.4 | Land | 5 | 25 | Shellos |  | hand-picked | no type match; no free Dark slot nearby |
| Poochyena | Mightyena | Turnback Cave Pillar 2 Room 1 | 26.4 | Night | 1 | 27 | Golbat |  | 5-slot | no type match |
| Poochyena | Mightyena | Iron Island B3F | 31.2 | Land | 9 | 32 | Graveler |  | cave |  |
| Qwilfish | Qwilfish | Pastoria City | 26.5 | Good Rod | 2 | 10–25 | Magikarp |  | 5-slot |  |
| Qwilfish | Qwilfish | Route 219 | 27.0 | Good Rod | 0 | 15–20 | Magikarp |  | locations |  |
| Qwilfish | Qwilfish | Great Marsh 6 | 27.2 | Good Rod | 0 | 15–20 | Magikarp |  | locations |  |
| Qwilfish | Qwilfish | Route 221 | 29.5 | Good Rod | 0 | 15–20 | Magikarp |  | water |  |
| Rattata | Rattata | Route 201 | 2.5 | Land | 5 | 3 | Bidoof |  | locations |  |
| Rattata | Rattata | Lake Verity (+1 same-table maps) | 3.3 | Day | 1 | 3 | Bidoof |  | 5-slot |  |
| Rattata | Rattata | Route 203 | 4.9 | Land | 0 | 4 | Starly |  | 5-slot |  |
| Rattata | Rattata | Route 205 South | 10.4 | Land | 0 | 10 | Shellos |  | 5-slot | no type match |
| Relicanth | Relicanth | Sunyshore City | 37.0 | Super Rod | 0 | 30–55 | Gyarados |  | 5-slot |  |
| Relicanth | Relicanth | Pokemon League | 38.0 | Super Rod | 0 | 30–55 | Gyarados |  | 5-slot |  |
| Relicanth | Relicanth | Lake Acuity | 39.5 | Super Rod | 0 | 30–40 | Gyarados |  | locations |  |
| Relicanth | Relicanth | Victory Road B1F | 42.7 | Super Rod | 1 | 30–40 | Gyarados |  | locations |  |
| Riolu | Lucario | Iron Island B2F Left Room (+1 same-table maps) | 32.5 | Land | 6 | 33 | Steelix |  | locations |  |
| Riolu | Lucario | Mt Coronet 1F North Room 2 | 33.5 | Land | 4 | 35 | Machoke | yes (Machop) | locations |  |
| Riolu | Lucario | Mt Coronet B1F | 33.5 | Day | 0 | 33 | Meditite |  | 5-slot |  |
| Riolu | Lucario | Mt Coronet 2F (+1 same-table maps) | 37.5 | Land | 8 | 38 | Golbat |  | cave |  |
| Sableye | Sableye | Iron Island 1F | 31.4 | Land | 5 | 33 | Graveler |  | cave |  |
| Sableye | Sableye | Turnback Cave Giratina Room | 36.5 | Day | 0 | 36 | Haunter |  | 5-slot |  |
| Sableye | Sableye | Mt Coronet 4F Rooms 1 And 2 | 37.5 | Land | 8 | 38 | Golbat |  | cave |  |
| Sandshrew | Sandshrew | Mt Coronet 1F South | 18.5 | Day | 1 | 17 | Geodude |  | 5-slot |  |
| Sandshrew | Sandslash | Ruin Maniac Cave Short | 22.7 | Day | 1 | 23 | Geodude |  | 5-slot |  |
| Sandshrew | Sandslash | Ruin Maniac Cave Long | 23.7 | Land | 6 | 24 | Geodude |  | cave |  |
| Seedot | Nuzleaf | Old Chateau (+8 same-table maps) | 15.8 | Day | 0 | 14 | Gastly |  | 5-slot | no type match |
| Seel | Dewgong | Twinleaf Town | 27.0 | Super Rod | 0 | 30–40 | Gyarados |  | locations |  |
| Seel | Dewgong | Route 210 North | 28.3 | Super Rod | 0 | 30–40 | Gyarados |  | locations |  |
| Seel | Dewgong | Route 217 | 33.5 | Land | 6 | 34 | Snover |  | 5-slot |  |
| Seel | Seel | Sunyshore City | 37.0 | Good Rod | 0 | 15–20 | Magikarp |  | water |  |
| Sentret | Sentret | Route 201 | 2.5 | Day | 1 | 3 | Bidoof |  | 5-slot |  |
| Sentret | Sentret | Lake Verity (+1 same-table maps) | 3.3 | Land | 7 | 4 | Bidoof |  | locations |  |
| Sentret | Sentret | Route 204 South | 4.4 | Land | 1 | 4 | Bidoof | yes (Bidoof) | 5-slot |  |
| Sentret | Sentret | Valley Windworks Outside | 10.2 | Day | 0 | 9 | Buizel |  | 5-slot | no type match |
| Seviper | Seviper | Turnback Cave Pillar 2 Room 1 | 26.4 | Land | 5 | 27 | Golbat |  | cave |  |
| Seviper | Seviper | Turnback Cave Pillar 2 Room 2 (+4 same-table maps) | 26.7 | Night | 1 | 27 | Golbat |  | 5-slot |  |
| Seviper | Seviper | Iron Island B1F Left Room (+1 same-table maps) | 31.4 | Land | 9 | 31 | Graveler |  | cave |  |
| Shellder | Shellder | Route 212 South | 24.4 | Old Rod | 4 | 5–15 | Magikarp |  | water |  |
| Shellder | Shellder | Route 213 | 24.6 | Old Rod | 4 | 5–15 | Magikarp |  | water |  |
| Shellder | Shellder | Iron Island | 27.0 | Old Rod | 4 | 5–15 | Magikarp |  | water |  |
| Shellder | Shellder | Route 218 | 29.6 | Good Rod | 0 | 15–20 | Magikarp |  | water |  |
| Shroomish | Breloom | Route 210 North | 28.3 | Day | 1 | 27 | Meditite |  | 5-slot |  |
| Shroomish | Breloom | Route 211 East | 28.7 | Land | 5 | 29 | Machoke |  | locations |  |
| Shroomish | Breloom | Route 221 | 29.5 | Night | 1 | 29 | Roselia |  | 5-slot |  |
| Shroomish | Breloom | Mt Coronet Outside North | 38.4 | Day | 0 | 38 | Medicham |  | 5-slot |  |
| Shuppet | Shuppet | Old Chateau (+8 same-table maps) | 15.8 | Land | 4 | 16 | Gastly |  | locations |  |
| Shuppet | Shuppet | Turnback Cave Entrance (+6 same-table maps) | 16.7 | Day | 0 | 16 | Gastly |  | 5-slot |  |
| Shuppet | Shuppet | Route 209 Lost Tower 3F (+1 same-table maps) | 19.5 | Land | 5 | 18 | Gastly |  | locations |  |
| Shuppet | Shuppet | Route 209 Lost Tower 5F | 20.5 | Day | 0 | 21 | Gastly |  | 5-slot |  |
| Skarmory | Skarmory | Turnback Cave Pillar 3 Room 1 (+6 same-table maps) | 36.7 | Land | 5 | 37 | Golbat |  | locations |  |
| Skarmory | Skarmory | Mt Coronet 1F Tunnel Room | 37.5 | Night | 0 | 37 | Golbat | yes (Zubat) | 5-slot |  |
| Skarmory | Skarmory | Mt Coronet 6F | 38.0 | Night | 0 | 37 | Golbat | yes (Zubat) | 5-slot |  |
| Skarmory | Skarmory | Victory Road 1F | 41.5 | Land | 8 | 42 | Steelix |  | locations |  |
| Skitty | Skitty | Sendoff Spring | 38.4 | Land | 4 | 38 | Bibarel |  | locations |  |
| Skitty | Skitty | Mt Coronet Outside South | 38.4 | Land | 6 | 37 | Chingling |  | 5-slot | no type match |
| Skitty | Skitty | Lake Valor | 39.7 | Day | 0 | 40 | Staravia |  | 5-slot |  |
| Skitty | Skitty | Lake Valor | 39.7 | Land | 0 | 38 | Staravia |  | 5-slot |  |
| Skorupi | Skorupi | Route 209 Lost Tower 1F (+1 same-table maps) | 18.5 | Land | 4 | 18 | Zubat |  | locations |  |
| Skorupi | Skorupi | Wayward Cave B1F | 18.8 | Day | 1 | 19 | Zubat |  | 5-slot |  |
| Skorupi | Skorupi | Route 209 Lost Tower 3F (+1 same-table maps) | 19.5 | Land | 6 | 20 | Zubat |  | 5-slot |  |
| Skorupi | Skorupi | Route 209 Lost Tower 5F | 20.5 | Land | 7 | 22 | Golbat |  | locations |  |
| Slakoth | Slakoth | Route 202 | 3.1 | Land | 7 | 4 | Bidoof |  | locations |  |
| Slakoth | Slakoth | Lake Verity (+1 same-table maps) | 3.3 | Day | 0 | 3 | Starly |  | 5-slot |  |
| Slakoth | Slakoth | Route 204 North | 9.4 | Land | 0 | 9 | Starly | yes (Starly) | 5-slot |  |
| Slakoth | Slakoth | Route 205 South | 10.4 | Land | 1 | 11 | Shellos |  | 5-slot | no type match |
| Slowpoke | Slowpoke | Lake Verity (+1 same-table maps) | 3.3 | Old Rod | 4 | 5–15 | Magikarp |  | water |  |
| Slowpoke | Slowpoke | Route 204 South | 4.4 | Good Rod | 0 | 15–20 | Magikarp |  | locations |  |
| Slowpoke | Slowpoke | Route 203 | 4.9 | Old Rod | 4 | 5–15 | Magikarp |  | water |  |
| Slowpoke | Slowpoke | Route 204 North | 9.4 | Old Rod | 4 | 5–15 | Magikarp |  | water |  |
| Slowpoke | Slowpoke | Route 208 | 18.6 | Good Rod | 0 | 15–20 | Magikarp |  | locations |  |
| Slowpoke | Slowpoke | Route 212 North | 22.7 | Old Rod | 4 | 5–15 | Magikarp |  | water |  |
| Slugma | Slugma | Ravaged Path | 4.8 | Land | 1 | 4 | Psyduck |  | 5-slot | no type match |
| Slugma | Slugma | Oreburgh Gate 1F | 6.1 | Day | 0 | 6 | Zubat |  | 5-slot | no type match |
| Slugma | Slugma | Oreburgh Mine B1F | 6.2 | Land | 6 | 6 | Onix |  | hand-picked | Rock match, mine |
| Slugma | Slugma | Oreburgh Mine B1F | 6.2 | Land | 5 | 7 | Geodude |  | cave |  |
| Smeargle | Smeargle | Route 205 North | 13.2 | Land | 7 | 14 | Bidoof |  | locations |  |
| Smeargle | Smeargle | Route 211 West | 14.5 | Land | 1 | 14 | Bidoof | yes (Bidoof) | 5-slot |  |
| Smeargle | Smeargle | Route 209 | 18.5 | Day | 0 | 19 | Staravia |  | 5-slot |  |
| Smeargle | Smeargle | Route 212 North | 22.7 | Land | 11 | 23 | Marill |  | 5-slot | no type match |
| Smoochum | Smoochum | Wayward Cave 1F | 18.4 | Land | 4 | 20 | Bronzor |  | locations |  |
| Smoochum | Smoochum | Turnback Cave Pillar 2 Room 1 | 26.4 | Land | 6 | 25 | Solrock | yes (Solrock) | locations |  |
| Smoochum | Smoochum | Turnback Cave Pillar 2 Room 2 (+4 same-table maps) | 26.7 | Land | 11 | 28 | Chimecho | yes (Chingling) | 5-slot |  |
| Smoochum | Jynx | Iron Island B2F Left Room (+1 same-table maps) | 32.5 | Land | 8 | 31 | Graveler |  | cave |  |
| Snorunt | Snorunt | Mt Coronet 4F Room 3 | 37.6 | Land | 8 | 38 | Golbat |  | cave |  |
| Snorunt | Snorunt | Mt Coronet 5F | 37.7 | Land | 8 | 38 | Golbat |  | cave |  |
| Snubbull | Snubbull | Route 204 North | 9.4 | Land | 1 | 9 | Bidoof | yes (Bidoof) | 5-slot |  |
| Snubbull | Snubbull | Route 205 South | 10.4 | Land | 4 | 10 | Bidoof | yes (Bidoof) | locations |  |
| Snubbull | Snubbull | Route 205 North | 13.2 | Land | 0 | 12 | Bidoof | yes (Bidoof) | 5-slot |  |
| Snubbull | Snubbull | Route 208 | 18.6 | Land | 0 | 18 | Budew |  | 5-slot | no type match |
| Spearow | Spearow | Eterna Forest | 11.7 | Land | 5 | 12 | Bidoof | yes (Bidoof) | locations |  |
| Spearow | Spearow | Route 211 West | 14.5 | Day | 0 | 14 | Meditite |  | 5-slot | no type match |
| Spearow | Spearow | Route 209 | 18.5 | Night | 0 | 19 | Zubat | yes (Zubat) | 5-slot |  |
| Spearow | Fearow | Route 212 South | 24.4 | Day | 0 | 25 | Buizel |  | 5-slot | no type match |
| Spheal | Sealeo | Pastoria City | 26.5 | Super Rod | 0 | 30–40 | Gyarados |  | locations |  |
| Spheal | Sealeo | Iron Island | 27.0 | Super Rod | 1 | 30–40 | Lumineon |  | 5-slot |  |
| Spheal | Spheal | Canalave City | 27.0 | Good Rod | 2 | 10–25 | Magikarp |  | 5-slot |  |
| Spheal | Sealeo | Route 218 | 29.6 | Super Rod | 0 | 30–40 | Gyarados |  | locations |  |
| Spinarak | Spinarak | Route 201 | 2.5 | Night | 0 | 3 | Kricketot |  | 5-slot |  |
| Spinarak | Spinarak | Route 202 | 3.1 | Night | 0 | 4 | Kricketot |  | 5-slot |  |
| Spinarak | Spinarak | Route 204 South | 4.4 | Day | 0 | 4 | Wurmple |  | 5-slot (hand-picked) | Bug match |
| Spinarak | Spinarak | Route 204 North | 9.4 | Land | 4 | 9 | Budew |  | locations |  |
| Spinda | Spinda | Route 209 | 18.5 | Land | 4 | 18 | Staravia |  | hand-picked | Normal match |
| Spinda | Spinda | Route 215 | 20.6 | Day | 0 | 22 | Staravia |  | 5-slot |  |
| Spinda | Spinda | Route 213 | 24.6 | Land | 5 | 25 | Shellos |  | 5-slot | no type match |
| Spinda | Spinda | Route 210 North | 28.3 | Night | 0 | 27 | Noctowl |  | 5-slot |  |
| Spoink | Spoink | Route 211 West | 14.5 | Land | 4 | 14 | Chingling |  | locations |  |
| Spoink | Spoink | Wayward Cave 1F | 18.4 | Land | 0 | 18 | Bronzor | yes (Bronzor) | 5-slot |  |
| Spoink | Spoink | Wayward Cave B1F | 18.8 | Land | 0 | 18 | Bronzor | yes (Bronzor) | 5-slot |  |
| Spoink | Spoink | Turnback Cave Pillar 2 Room 2 (+4 same-table maps) | 26.7 | Land | 6 | 28 | Solrock | yes (Solrock) | locations |  |
| Stantler | Stantler | Route 202 | 3.1 | Land | 1 | 3 | Bidoof |  | 5-slot |  |
| Stantler | Stantler | Lake Verity (+1 same-table maps) | 3.3 | Land | 6 | 4 | Starly |  | locations |  |
| Stantler | Stantler | Lake Verity (+1 same-table maps) | 3.3 | Land | 8 | 4 | Starly |  | 5-slot (hand-picked) | Normal match |
| Stantler | Stantler | Route 204 South | 4.4 | Land | 0 | 4 | Starly | yes (Starly) | 5-slot |  |
| Staryu | Staryu | Route 212 South | 24.4 | Super Rod | 0 | 30–40 | Gyarados |  | water |  |
| Staryu | Staryu | Iron Island | 27.0 | Super Rod | 0 | 30–55 | Gyarados |  | 5-slot |  |
| Staryu | Staryu | Pokemon League | 38.0 | Good Rod | 0 | 15–20 | Magikarp |  | water |  |
| Stunky | Stunky | Iron Island 1F | 31.4 | Land | 10 | 30 | Geodude |  | cave |  |
| Stunky | Stunky | Iron Island B2F Left Room (+1 same-table maps) | 32.5 | Day | 0 | 31 | Golbat |  | 5-slot |  |
| Sunkern | Sunkern | Valley Windworks Outside | 10.2 | Land | 0 | 9 | Shellos |  | 5-slot | no type match |
| Sunkern | Sunkern | Route 205 South | 10.4 | Day | 1 | 9 | Shellos |  | 5-slot | no type match |
| Sunkern | Sunkern | Route 205 South | 10.4 | Land | 9 | 12 | Shellos |  | 5-slot (hand-picked) | no type match |
| Sunkern | Sunkern | Route 205 North | 13.2 | Land | 8 | 13 | Budew |  | locations |  |
| Surskit | Surskit | Route 204 South | 4.4 | Old Rod | 2 | 5–10 | Magikarp |  | water |  |
| Surskit | Surskit | Route 203 | 4.9 | Good Rod | 0 | 15–20 | Magikarp |  | locations |  |
| Surskit | Surskit | Oreburgh Gate B1F | 8.1 | Old Rod | 2 | 5–10 | Magikarp |  | water |  |
| Surskit | Surskit | Valley Windworks Outside | 10.2 | Good Rod | 0 | 15–20 | Magikarp |  | locations |  |
| Surskit | Surskit | Mt Coronet 1F South | 18.5 | Old Rod | 2 | 5–10 | Magikarp |  | water |  |
| Surskit | Surskit | Route 208 | 18.6 | Old Rod | 4 | 5–15 | Magikarp |  | water |  |
| Swablu | Swablu | Route 213 | 24.6 | Land | 6 | 24 | Wingull |  | locations |  |
| Swablu | Swablu | Valor Lakefront | 26.8 | Day | 0 | 26 | Staravia |  | 5-slot |  |
| Swablu | Swablu | Great Marsh 6 | 27.2 | Land | 5 | 28 | Quagsire |  | 5-slot | no type match |
| Taillow | Swellow | Route 214 | 22.8 | Land | 6 | 24 | Graveler |  | hand-picked | no type match; open route |
| Taillow | Swellow | Great Marsh 6 | 27.2 | Night | 0 | 27 | Hoothoot |  | 5-slot |  |
| Taillow | Swellow | Great Marsh 4 | 28.2 | Land | 6 | 28 | Wooper |  | 5-slot | no type match |
| Tauros | Tauros | Route 215 | 20.6 | Day | 1 | 21 | Staravia |  | 5-slot |  |
| Tauros | Tauros | Route 214 | 22.8 | Land | 7 | 21 | Rhyhorn |  | hand-picked | no type match; open rocky grassland |
| Tauros | Tauros | Great Marsh 5 | 27.2 | Land | 1 | 26 | Bibarel |  | 5-slot |  |
| Tauros | Tauros | Great Marsh 2 | 29.2 | Land | 4 | 29 | Wooper |  | 5-slot | no type match |
| Teddiursa | Ursaring | Mt Coronet Outside North | 38.4 | Land | 4 | 40 | Machoke | yes (Machop) | hand-picked | no type match; mountain |
| Teddiursa | Ursaring | Mt Coronet Outside South | 38.4 | Night | 1 | 39 | Noctowl | yes (Hoothoot) | 5-slot |  |
| Teddiursa | Ursaring | Sendoff Spring | 38.4 | Land | 5 | 40 | Staravia |  | 5-slot |  |
| Teddiursa | Ursaring | Route 222 | 39.5 | Land | 1 | 40 | Floatzel |  | 5-slot | no type match |
| Torkoal | Torkoal | Route 211 East | 28.7 | Land | 7 | 29 | Bronzor |  | hand-picked | no type match; no free Fire slot nearby |
| Torkoal | Torkoal | Great Marsh 2 | 29.2 | Land | 0 | 28 | Wooper |  | 5-slot | no type match |
| Torkoal | Torkoal | Route 221 | 29.5 | Land | 8 | 31 | Floatzel |  | 5-slot | no type match |
| Torkoal | Torkoal | Route 218 | 29.6 | Land | 1 | 29 | Floatzel |  | 5-slot | no type match |
| Trapinch | Trapinch | Ruin Maniac Cave Long | 23.7 | Day | 0 | 22 | Geodude |  | 5-slot |  |
| Trapinch | Trapinch | Maniac Tunnel | 24.7 | Land | 4 | 25 | Geodude |  | locations |  |
| Trapinch | Trapinch | Iron Island B3F | 31.2 | Land | 1 | 33 | Graveler | yes (Geodude) | 5-slot |  |
| Trapinch | Trapinch | Iron Island 1F | 31.4 | Land | 4 | 32 | Geodude |  | locations |  |
| Tyrogue | Tyrogue | Route 207 | 5.9 | Land | 5 | 6 | Machop |  | locations |  |
| Tyrogue | Tyrogue | Mt Coronet 1F North Room 1 | 14.5 | Day | 0 | 14 | Meditite |  | 5-slot |  |
| Tyrogue | Tyrogue | Mt Coronet 1F North Room 1 | 14.5 | Land | 5 | 16 | Meditite |  | 5-slot |  |
| Tyrogue | Tyrogue | Route 206 | 17.3 | Land | 6 | 18 | Machop |  | locations |  |
| Venonat | Venonat | Route 206 | 17.3 | Night | 0 | 18 | Kricketune |  | 5-slot |  |
| Venonat | Venonat | Route 208 | 18.6 | Day | 0 | 19 | Budew |  | 5-slot |  |
| Venonat | Venonat | Route 212 South | 24.4 | Land | 6 | 24 | Croagunk |  | locations |  |
| Venonat | Venonat | Fuego Ironworks Outside | 29.5 | Night | 0 | 29 | Gastrodon |  | 5-slot | no type match |
| Volbeat | Volbeat | Great Marsh 5 | 27.2 | Land | 8 | 28 | Yanma |  | locations |  |
| Volbeat | Volbeat | Great Marsh 6 | 27.2 | Land | 0 | 26 | Wooper |  | 5-slot | no type match |
| Volbeat | Volbeat | Great Marsh 3 | 28.2 | Land | 5 | 29 | Quagsire |  | 5-slot | no type match |
| Volbeat | Volbeat | Route 218 | 29.6 | Land | 10 | 31 | Floatzel |  | 5-slot | no type match |
| Voltorb | Voltorb | Route 211 East | 28.7 | Land | 1 | 28 | Graveler | yes (Geodude) | 5-slot | no type match |
| Voltorb | Electrode | Great Marsh 1 | 29.2 | Land | 5 | 30 | Quagsire |  | 5-slot | no type match |
| Voltorb | Electrode | Fuego Ironworks Outside | 29.5 | Land | 7 | 30 | Magnemite |  | locations |  |
| Voltorb | Electrode | Mt Coronet Outside North | 38.4 | Land | 5 | 40 | Medicham |  | 5-slot | no type match |
| Vulpix | Vulpix | Route 206 | 17.3 | Land | 7 | 18 | Geodude |  | 5-slot | no type match |
| Vulpix | Vulpix | Route 210 South | 19.8 | Land | 5 | 19 | Ponyta |  | locations |  |
| Vulpix | Vulpix | Route 210 South | 19.8 | Day | 1 | 20 | Ponyta |  | 5-slot (hand-picked) | Fire match |
| Vulpix | Vulpix | Route 212 North | 22.7 | Land | 1 | 21 | Marill |  | 5-slot | no type match |
| Wailmer | Wailmer | Lake Acuity | 39.5 | Surf | 2 | 20–40 | Golduck |  | locations |  |
| Wailmer | Wailmer | Victory Road B1F | 42.7 | Super Rod | 0 | 30–40 | Gyarados |  | locations |  |
| Weedle | Kakuna | Route 204 North | 9.4 | Day | 0 | 9 | Wurmple |  | 5-slot (hand-picked) | Bug match |
| Weedle | Beedrill | Route 205 North | 13.2 | Day | 1 | 12 | Budew |  | 5-slot |  |
| Whismur | Loudred | Route 221 | 29.5 | Land | 6 | 30 | Girafarig |  | locations |  |
| Whismur | Loudred | Sendoff Spring | 38.4 | Land | 1 | 37 | Bibarel | yes (Bidoof) | 5-slot |  |
| Whismur | Loudred | Route 222 | 39.5 | Land | 4 | 38 | Wingull |  | 5-slot | no type match |
| Wynaut | Wobbuffet | Mt Coronet 1F Tunnel Room | 37.5 | Land | 9 | 38 | Chingling | yes (Chingling) | locations |  |
| Wynaut | Wobbuffet | Mt Coronet 2F (+1 same-table maps) | 37.5 | Land | 6 | 36 | Chingling |  | 5-slot |  |
| Wynaut | Wobbuffet | Mt Coronet Outside North | 38.4 | Land | 6 | 37 | Chingling | yes (Chingling) | locations |  |
| Zangoose | Zangoose | Valor Lakefront | 26.8 | Land | 1 | 25 | Bibarel | yes (Bidoof) | 5-slot |  |
| Zangoose | Zangoose | Valor Lakefront | 26.8 | Land | 6 | 28 | Staravia |  | 5-slot (hand-picked) | Normal match |
| Zangoose | Zangoose | Great Marsh 2 | 29.2 | Night | 0 | 28 | Noctowl |  | 5-slot |  |
| Zigzagoon | Zigzagoon | Route 201 | 2.5 | Land | 0 | 2 | Starly |  | 5-slot |  |
| Zigzagoon | Zigzagoon | Route 202 | 3.1 | Land | 8 | 2 | Starly |  | 5-slot (hand-picked) | Normal match |
| Zigzagoon | Zigzagoon | Lake Verity (+1 same-table maps) | 3.3 | Land | 1 | 2 | Bidoof |  | 5-slot |  |
| Zigzagoon | Zigzagoon | Route 203 | 4.9 | Land | 4 | 5 | Bidoof |  | hand-picked | Normal match |

## Double-check

Checked by script on the edited tables (in memory):

- Every slot listed held the *Replaces* species. Every map in a shared-table location gets the same edit.
- Every non-special line has at least 5 slots.
- No line lost its last location. No line that had 10+ locations dropped below 10. Every donor floor in the water and cave pass holds.
- No line being boosted, starter, Trophy Garden line or Unown was used as a donor, so the 35 lines placed in 0.3.0 keep their slots.
- Location and slot counts were recomputed from scratch after all edits.
- Not checked automatically: whether each route *feels* right. The habitat rules are keyword-based; review the table before applying.
