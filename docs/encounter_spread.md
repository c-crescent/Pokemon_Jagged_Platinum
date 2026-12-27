# Wild Encounters Before the Post-Game: Rules and Spread by Line

Two goals are met: every Regular evolution line can be obtained without relying on post-game areas (0.3.0), and every line with wild
encounter slots has at least 5, except the special lines below (0.3.1). What moved where is in the [0.3 changelog](changelog/0.3.md) and in `res/field/maps/*/encounters.json`.

## How things are counted

- **Regular line:** any evolution line that isn't Legendary or Mythical (Phione counts as Mythical). There are 212, babies included.
- **Location:** a pre-post-game map from [encounters_by_level.md](encounters_by_level.md). Maps with identical encounter tables
  (e.g. the 9 Old Chateau rooms, each Turnback Cave pillar) count as one. A line counts there if any member appears.
- **Counted:** land, day/night, surf and all rods, if the method's rate is above 0. Swarms are not counted. Honey trees are flagged
  separately (🍯) since they are not tied to one route.
- **Known gap:** Carvanha and Relicanth are only caught with the Super Rod, which is post-game for now.
  [The wild level plan](wild_level_plan.md) covers moving it earlier.
- **No encounter slots:** the 7 fossil lines (fossils sold at Canalave Mart), Togepi (Cynthia's egg), Spiritomb (Odd Keystone), Rotom
  (special encounter, repeatable after the first Hall of Fame entry) and the lines found only on honey trees.
- **Special lines, left out of the 5-slot goal:** the starters, the Trophy Garden-only lines (Pikachu, Jigglypuff, Meowth, Ditto, Eevee,
  Porygon, Plusle, Minun, Castform) and Unown, whose ruins need their slots for its forms.

## Rules for changing encounters

- **No line loses its last location,** and common lines give up slots first. No line that had 10 or more locations should drop below 10.
- **Slots:** each slot keeps its level. When adding a line, use the stage it would be at that level; existing Pokémon were kept as they were when levels went up. Swarms overwrite land slots
  0–1 and day/night overwrites 2–3 (`src/overlay006/wild_encounters.c`), so only slots 4–11 always appear.
- **Shared tables:** maps that share one encounter table get the same edit on every map.
- **Type:** the new Pokémon shares a type with the one it replaces where possible.
- **Level:** the new area's average is within about 10 levels of the line's other locations. Weaker lines go to lower-level areas.
- **Habitat:** caves take no Grass lines, and no Bug/Flying lines unless they are also Rock/Ground/Steel/Ghost/Dark.
  Lost Tower and Old Chateau take only Ghost/Psychic/Dark. Snow areas take only Ice/Water. Only Water lines (and Dratini) go into surf
  or rod slots, with sea lines in the sea and freshwater lines in fresh water.
- **Levels:** see [the wild level plan](wild_level_plan.md).

## Lines by number of locations

| Locations | Lines |
|---|---|
| 0 | 17 |
| 1 | 22 |
| 2 | 4 |
| 3 | 13 |
| 4 | 28 |
| 5 | 82 |
| 6 | 7 |
| 7 | 10 |
| 8 | 3 |
| 9 | 2 |
| 10 | 6 |
| 11 | 5 |
| 12 | 2 |
| 13 | 2 |
| 14 | 1 |
| 15 | 2 |
| 16 | 1 |
| 17 | 1 |
| 19 | 1 |
| 23 | 1 |
| 27 | 1 |
| 44 | 1 |

## Every line, fewest locations first

| # | Line | Locations | Honey | Where (roughly in story order; first 4 shown) |
|---|---|---|---|---|
| 1 | #138 Omanyte | 0 |  | fossil |
| 2 | #140 Kabuto | 0 |  | fossil |
| 3 | #142 Aerodactyl | 0 |  | fossil |
| 4 | #143 Snorlax | 0 | 🍯 | honey trees only |
| 5 | #175 Togepi | 0 |  | gift egg |
| 6 | #190 Aipom | 0 | 🍯 | honey trees only |
| 7 | #213 Shuckle | 0 | 🍯 | honey trees only |
| 8 | #214 Heracross | 0 | 🍯 | honey trees only |
| 9 | #345 Lileep | 0 |  | fossil |
| 10 | #347 Anorith | 0 |  | fossil |
| 11 | #408 Cranidos | 0 |  | fossil |
| 12 | #410 Shieldon | 0 |  | fossil |
| 13 | #412 Burmy | 0 | 🍯 | honey trees only |
| 14 | #415 Combee | 0 | 🍯 | honey trees only |
| 15 | #420 Cherubi | 0 | 🍯 | honey trees only |
| 16 | #442 Spiritomb | 0 |  | Odd Keystone |
| 17 | #479 Rotom | 0 |  | special encounter |
| 18 | #001 Bulbasaur | 1 |  | Route 207 |
| 19 | #004 Charmander | 1 |  | Oreburgh Mine B2F |
| 20 | #007 Squirtle | 1 |  | Route 218 |
| 21 | #025 Pikachu | 1 |  | Trophy Garden |
| 22 | #039 Jigglypuff | 1 |  | Trophy Garden |
| 23 | #052 Meowth | 1 |  | Trophy Garden |
| 24 | #132 Ditto | 1 |  | Trophy Garden |
| 25 | #133 Eevee | 1 |  | Trophy Garden |
| 26 | #137 Porygon | 1 |  | Trophy Garden |
| 27 | #152 Chikorita | 1 |  | Route 207 |
| 28 | #155 Cyndaquil | 1 |  | Oreburgh Mine B2F |
| 29 | #158 Totodile | 1 |  | Route 218 |
| 30 | #201 Unown | 1 |  | Solaceon Ruins Maniac Tunnel (18 maps) |
| 31 | #252 Treecko | 1 |  | Route 207 |
| 32 | #255 Torchic | 1 |  | Oreburgh Mine B2F |
| 33 | #258 Mudkip | 1 |  | Route 218 |
| 34 | #311 Plusle | 1 |  | Trophy Garden |
| 35 | #312 Minun | 1 |  | Trophy Garden |
| 36 | #351 Castform | 1 |  | Trophy Garden |
| 37 | #387 Turtwig | 1 |  | Lake Verity (2 maps) |
| 38 | #390 Chimchar | 1 |  | Lake Verity (2 maps) |
| 39 | #393 Piplup | 1 |  | Lake Verity (2 maps) |
| 40 | #111 Rhyhorn | 2 |  | Route 214; Victory Road 1F |
| 41 | #126 Magmar | 2 |  | Route 210 North; Fuego Ironworks Outside |
| 42 | #220 Swinub | 2 |  | Acuity Lakefront; Route 217 |
| 43 | #357 Tropius | 2 |  | Great Marsh 1; Great Marsh 2 |
| 44 | #063 Abra | 3 |  | Route 203; Turnback Cave Entrance (7 maps); Route 215 |
| 45 | #077 Ponyta | 3 |  | Route 207; Route 206; Route 210 South |
| 46 | #081 Magnemite | 3 |  | Fuego Ironworks Outside; Route 222; Victory Road 2F |
| 47 | #122 Mr. Mime | 3 |  | Trophy Garden; Route 218; Iron Island (2 maps) |
| 48 | #123 Scyther | 3 |  | Route 210 South; Route 215; Route 210 North |
| 49 | #125 Electabuzz | 3 |  | Mt Coronet Outside South; Route 222; Lake Valor |
| 50 | #203 Girafarig | 3 |  | Turnback Cave (5 maps); Valor Lakefront; Route 221 |
| 51 | #225 Delibird | 3 |  | Acuity Lakefront; Route 217; Route 216 |
| 52 | #226 Mantine | 3 |  | Mt Coronet 4F Rooms 1 And 2; Route 223; Sendoff Spring |
| 53 | #280 Ralts | 3 |  | Route 209; Route 208; Route 212 North |
| 54 | #320 Wailmer | 3 |  | Route 223; Lake Acuity; Victory Road B1F |
| 55 | #441 Chatot | 3 |  | Route 213; Route 218; Route 222 |
| 56 | #449 Hippopotas | 3 |  | Ruin Maniac Cave Short; Ruin Maniac Cave Long; Maniac Tunnel |
| 57 | #013 Weedle | 4 |  | Route 204 South; Route 204 North; Eterna Forest; Route 205 North |
| 58 | #037 Vulpix | 4 |  | Route 206; Route 209; Route 210 South; Route 212 North |
| 59 | #050 Diglett | 4 |  | Ravaged Path; Oreburgh Gate 1F; Oreburgh Mine B1F; Oreburgh Mine B2F |
| 60 | #083 Farfetch'd | 4 |  | Great Marsh 3; Great Marsh 1; Great Marsh 2; Route 221 |
| 61 | #106 Hitmonlee | 4 |  | Route 207; Mt Coronet 1F North Room 1; Route 211 West; Route 206 |
| 62 | #167 Spinarak | 4 |  | Route 201; Route 202; Route 204 South; Route 204 North |
| 63 | #177 Natu | 4 |  | Route 209 Lost Tower (2 maps); Route 209 Lost Tower (2 maps); Route 209 Lost Tower 5F; Valor Lakefront |
| 64 | #185 Sudowoodo | 4 |  | Trophy Garden; Maniac Tunnel; Route 221; Iron Island (2 maps) |
| 65 | #191 Sunkern | 4 |  | Route 204 North; Valley Windworks Outside; Route 205 South; Route 205 North |
| 66 | #202 Wobbuffet | 4 |  | Mt Coronet (2 maps); Mt Coronet 1F Tunnel Room; Mt Coronet Outside North; Lake Valor |
| 67 | #207 Gligar | 4 |  | Route 206; Mt Coronet 1F South; Ruin Maniac Cave Short; Ruin Maniac Cave Long |
| 68 | #215 Sneasel | 4 |  | Acuity Lakefront; Route 217; Route 216; Lake Acuity |
| 69 | #218 Slugma | 4 |  | Ravaged Path; Route 207; Oreburgh Gate 1F; Oreburgh Mine B1F |
| 70 | #228 Houndour | 4 |  | Route 214; Maniac Tunnel; Valor Lakefront; Iron Island (2 maps) |
| 71 | #231 Phanpy | 4 |  | Ravaged Path; Oreburgh Gate 1F; Oreburgh Mine B1F; Oreburgh Mine B2F |
| 72 | #234 Stantler | 4 |  | Route 202; Lake Verity (2 maps); Route 204 South; Route 203 |
| 73 | #263 Zigzagoon | 4 |  | Route 201; Route 202; Lake Verity (2 maps); Route 203 |
| 74 | #265 Wurmple | 4 | 🍯 | Route 204 South; Route 204 North; Eterna Forest; Route 205 North |
| 75 | #276 Taillow | 4 |  | Route 214; Route 213; Great Marsh 6; Great Marsh 4 |
| 76 | #290 Nincada | 4 |  | Oreburgh Mine B1F; Oreburgh Mine B2F; Oreburgh Gate B1F; Eterna Forest |
| 77 | #293 Whismur | 4 |  | Route 221; Mt Coronet Outside North; Sendoff Spring; Route 222 |
| 78 | #300 Skitty | 4 |  | Mt Coronet Outside South; Sendoff Spring; Route 222; Lake Valor |
| 79 | #309 Electrike | 4 |  | Route 204 North; Valley Windworks Outside; Route 205 South; Eterna Forest |
| 80 | #333 Swablu | 4 |  | Route 213; Valor Lakefront; Great Marsh 6; Route 210 North |
| 81 | #335 Zangoose | 4 |  | Route 208; Valor Lakefront; Route 210 North; Great Marsh 2 |
| 82 | #371 Bagon | 4 |  | Great Marsh 4; Route 210 North; Route 211 East; Fuego Ironworks Outside |
| 83 | #417 Pachirisu | 4 |  | Valley Windworks Outside; Route 205 South; Eterna Forest; Route 211 West |
| 84 | #443 Gible | 4 |  | Wayward Cave B1F; Victory Road 1F; Victory Road 2F; Victory Road B1F |
| 85 | #010 Caterpie | 5 |  | Route 204 South; Route 204 North; Eterna Forest; Route 205 North; +1 more |
| 86 | #016 Pidgey | 5 |  | Route 206; Route 209; Route 208; Route 215; +1 more |
| 87 | #019 Rattata | 5 |  | Route 201; Route 202; Lake Verity (2 maps); Route 203; +1 more |
| 88 | #021 Spearow | 5 |  | Eterna Forest; Route 205 North; Route 211 West; Route 209; +1 more |
| 89 | #023 Ekans | 5 |  | Mt Coronet 1F North Room 1; Turnback Cave Entrance (7 maps); Wayward Cave 1F; Mt Coronet 1F South; +1 more |
| 90 | #027 Sandshrew | 5 |  | Wayward Cave 1F; Mt Coronet 1F South; Wayward Cave B1F; Ruin Maniac Cave Short; +1 more |
| 91 | #029 Nidoran♀ | 5 |  | Route 201; Mt Coronet 1F North Room 1; Turnback Cave Entrance (7 maps); Wayward Cave 1F; +1 more |
| 92 | #032 Nidoran♂ | 5 |  | Route 201; Oreburgh Gate 1F; Oreburgh Gate B1F; Mt Coronet 1F North Room 1; +1 more |
| 93 | #043 Oddish | 5 |  | Great Marsh 3; Route 216; Mt Coronet Outside North; Mt Coronet Outside South; +1 more |
| 94 | #046 Paras | 5 |  | Route 212 North; Great Marsh 5; Great Marsh 1; Great Marsh 2; +1 more |
| 95 | #048 Venonat | 5 |  | Route 206; Route 208; Route 210 South; Route 212 South; +1 more |
| 96 | #056 Mankey | 5 |  | Route 211 West; Route 206; Mt Coronet 1F South; Wayward Cave B1F; +1 more |
| 97 | #058 Growlithe | 5 |  | Route 201; Route 202; Route 203; Route 207; +1 more |
| 98 | #069 Bellsprout | 5 |  | Eterna Forest; Route 209; Route 208; Route 210 South; +1 more |
| 99 | #084 Doduo | 5 |  | Route 201; Route 202; Lake Verity (2 maps); Route 204 South; +1 more |
| 100 | #086 Seel | 5 |  | Twinleaf Town; Route 210 North; Route 218; Route 217; +1 more |
| 101 | #088 Grimer | 5 |  | Wayward Cave 1F; Ruin Maniac Cave Long; Route 212 South; Turnback Cave Pillar 2 Room 1; +1 more |
| 102 | #096 Drowzee | 5 |  | Turnback Cave Entrance (7 maps); Wayward Cave 1F; Mt Coronet 1F South; Wayward Cave B1F; +1 more |
| 103 | #098 Krabby | 5 |  | Pastoria City; Route 219; Great Marsh 3; Great Marsh 4; +1 more |
| 104 | #100 Voltorb | 5 |  | Route 211 East; Great Marsh 1; Fuego Ironworks Outside; Route 218; +1 more |
| 105 | #102 Exeggcute | 5 |  | Route 209 Lost Tower (2 maps); Route 209 Lost Tower 5F; Route 215; Great Marsh 5; +1 more |
| 106 | #104 Cubone | 5 |  | Ravaged Path; Route 203; Route 207; Oreburgh Mine B1F; +1 more |
| 107 | #108 Lickitung | 5 |  | Route 206; Route 209; Route 208; Route 210 South; +1 more |
| 108 | #109 Koffing | 5 |  | Iron Island (2 maps); Iron Island (2 maps); Mt Coronet 1F North Room 2; Mt Coronet B1F; +1 more |
| 109 | #113 Chansey | 5 |  | Route 209; Route 210 South; Route 215; Trophy Garden; +1 more |
| 110 | #115 Kangaskhan | 5 |  | Valor Lakefront; Great Marsh 5; Great Marsh 6; Great Marsh 4; +1 more |
| 111 | #116 Horsea | 5 |  | Canalave City; Eterna City; Route 219; Route 220; +1 more |
| 112 | #120 Staryu | 5 |  | Route 212 South; Canalave City; Iron Island; Sunyshore City; +1 more |
| 113 | #124 Jynx | 5 |  | Wayward Cave 1F; Route 212 North; Turnback Cave Pillar 2 Room 1; Turnback Cave (5 maps); +1 more |
| 114 | #127 Pinsir | 5 |  | Great Marsh 6; Great Marsh 4; Route 210 North; Route 211 East; +1 more |
| 115 | #128 Tauros | 5 |  | Route 210 South; Route 215; Route 214; Great Marsh 5; +1 more |
| 116 | #161 Sentret | 5 |  | Route 201; Route 202; Lake Verity (2 maps); Route 204 South; +1 more |
| 117 | #165 Ledyba | 5 |  | Route 201; Route 202; Lake Verity (2 maps); Route 207; +1 more |
| 118 | #170 Chinchou | 5 |  | Route 213; Celestic Town; Eterna City; Route 220; +1 more |
| 119 | #179 Mareep | 5 |  | Valley Windworks Outside; Route 214; Route 212 South; Route 213; +1 more |
| 120 | #187 Hoppip | 5 |  | Route 201; Route 204 South; Route 203; Route 205 South; +1 more |
| 121 | #198 Murkrow | 5 |  | Eterna Forest; Route 209 Lost Tower (2 maps); Route 209 Lost Tower (2 maps); Route 209 Lost Tower 5F; +1 more |
| 122 | #200 Misdreavus | 5 |  | Eterna Forest; Route 209 Lost Tower (2 maps); Route 209 Lost Tower (2 maps); Route 209 Lost Tower 5F; +1 more |
| 123 | #204 Pineco | 5 |  | Route 204 South; Ravaged Path; Route 203; Route 204 North; +1 more |
| 124 | #206 Dunsparce | 5 |  | Route 209; Route 208; Route 210 South; Route 212 North; +1 more |
| 125 | #209 Snubbull | 5 |  | Route 204 North; Route 205 South; Route 205 North; Route 209; +1 more |
| 126 | #211 Qwilfish | 5 |  | Pastoria City; Iron Island; Route 219; Great Marsh 6; +1 more |
| 127 | #216 Teddiursa | 5 |  | Mt Coronet Outside North; Mt Coronet Outside South; Sendoff Spring; Lake Acuity; +1 more |
| 128 | #227 Skarmory | 5 |  | Turnback Cave (7 maps); Mt Coronet 1F Tunnel Room; Mt Coronet 6F; Lake Valor; +1 more |
| 129 | #235 Smeargle | 5 |  | Route 205 North; Route 211 West; Route 209; Route 208; +1 more |
| 130 | #241 Miltank | 5 |  | Route 210 South; Route 212 North; Route 212 South; Valor Lakefront; +1 more |
| 131 | #246 Larvitar | 5 |  | Route 206; Wayward Cave 1F; Mt Coronet 1F South; Wayward Cave B1F; +1 more |
| 132 | #261 Poochyena | 5 |  | Ruin Maniac Cave Short; Route 214; Route 212 South; Turnback Cave Pillar 2 Room 1; +1 more |
| 133 | #273 Seedot | 5 |  | Route 204 South; Route 203; Route 204 North; Eterna Forest; +1 more |
| 134 | #285 Shroomish | 5 |  | Great Marsh 3; Route 210 North; Route 211 East; Route 221; +1 more |
| 135 | #287 Slakoth | 5 |  | Route 202; Lake Verity (2 maps); Route 204 North; Route 205 South; +1 more |
| 136 | #296 Makuhita | 5 |  | Oreburgh Mine B1F; Oreburgh Gate B1F; Mt Coronet 1F North Room 1; Route 211 West; +1 more |
| 137 | #302 Sableye | 5 |  | Iron Island (2 maps); Iron Island 1F; Iron Island (2 maps); Turnback Cave Giratina Room; +1 more |
| 138 | #303 Mawile | 5 |  | Iron Island B3F; Iron Island (2 maps); Iron Island (2 maps); Mt Coronet 1F North Room 2; +1 more |
| 139 | #304 Aron | 5 |  | Fuego Ironworks Outside; Iron Island B3F; Iron Island (2 maps); Iron Island 1F; +1 more |
| 140 | #313 Volbeat | 5 |  | Great Marsh 5; Great Marsh 6; Great Marsh 3; Great Marsh 4; +1 more |
| 141 | #314 Illumise | 5 |  | Valor Lakefront; Great Marsh 5; Great Marsh 6; Great Marsh 3; +1 more |
| 142 | #316 Gulpin | 5 |  | Turnback Cave (5 maps); Great Marsh 3; Iron Island B3F; Iron Island 1F; +1 more |
| 143 | #322 Numel | 5 |  | Ruin Maniac Cave Short; Route 214; Maniac Tunnel; Iron Island B3F; +1 more |
| 144 | #324 Torkoal | 5 |  | Route 211 East; Great Marsh 2; Fuego Ironworks Outside; Route 221; +1 more |
| 145 | #325 Spoink | 5 |  | Route 211 West; Wayward Cave 1F; Wayward Cave B1F; Route 214; +1 more |
| 146 | #327 Spinda | 5 |  | Route 209; Route 208; Route 215; Route 213; +1 more |
| 147 | #328 Trapinch | 5 |  | Route 214; Ruin Maniac Cave Long; Maniac Tunnel; Iron Island B3F; +1 more |
| 148 | #331 Cacnea | 5 |  | Route 212 North; Route 214; Route 212 South; Route 213; +1 more |
| 149 | #336 Seviper | 5 |  | Route 208; Turnback Cave Pillar 2 Room 1; Turnback Cave (5 maps); Route 210 North; +1 more |
| 150 | #343 Baltoy | 5 |  | Route 206; Wayward Cave 1F; Ruin Maniac Cave Short; Ruin Maniac Cave Long; +1 more |
| 151 | #352 Kecleon | 5 |  | Valor Lakefront; Great Marsh 3; Great Marsh 4; Great Marsh 1; +1 more |
| 152 | #353 Shuppet | 5 |  | Old Chateau (9 maps); Turnback Cave Entrance (7 maps); Route 209 Lost Tower (2 maps); Route 209 Lost Tower (2 maps); +1 more |
| 153 | #359 Absol | 5 |  | Mt Coronet 1F Tunnel Room; Mt Coronet 5F; Mt Coronet 6F; Mt Coronet Outside North; +1 more |
| 154 | #363 Spheal | 5 |  | Pastoria City; Canalave City; Iron Island; Route 218; +1 more |
| 155 | #366 Clamperl | 5 |  | Route 213; Great Marsh 1; Fuego Ironworks Outside; Route 221; +1 more |
| 156 | #369 Relicanth | 5 |  | Sunyshore City; Pokemon League; Lake Acuity; Route 222; +1 more |
| 157 | #370 Luvdisc | 5 |  | Mt Coronet B1F; Sunyshore City; Pokemon League; Route 223; +1 more |
| 158 | #374 Beldum | 5 |  | Turnback Cave (7 maps); Mt Coronet (2 maps); Mt Coronet 1F Tunnel Room; Mt Coronet 4F Rooms 1 And 2; +1 more |
| 159 | #425 Drifloon | 5 |  | Ravaged Path; Oreburgh Gate 1F; Oreburgh Mine B1F; Oreburgh Gate B1F; +1 more |
| 160 | #427 Buneary | 5 |  | Route 201; Route 202; Route 203; Route 207; +1 more |
| 161 | #431 Glameow | 5 |  | Route 218; Mt Coronet Outside North; Mt Coronet Outside South; Sendoff Spring; +1 more |
| 162 | #434 Stunky | 5 |  | Route 206; Route 214; Route 221; Iron Island 1F; +1 more |
| 163 | #447 Riolu | 5 |  | Iron Island B3F; Iron Island (2 maps); Mt Coronet 1F North Room 2; Mt Coronet B1F; +1 more |
| 164 | #451 Skorupi | 5 |  | Route 209 Lost Tower (2 maps); Wayward Cave B1F; Route 209 Lost Tower (2 maps); Route 209 Lost Tower 5F; +1 more |
| 165 | #453 Croagunk | 5 |  | Route 212 South; Turnback Cave Pillar 2 Room 1; Turnback Cave (5 maps); Great Marsh 2; +1 more |
| 166 | #455 Carnivine | 5 |  | Great Marsh 4; Route 211 East; Great Marsh 1; Route 221; +1 more |
| 167 | #114 Tangela | 6 |  | Great Marsh 5; Great Marsh 6; Great Marsh 3; Great Marsh 4; +2 more |
| 168 | #147 Dratini | 6 |  | Route 208; Route 214; Route 210 North; Mt Coronet B1F; +2 more |
| 169 | #193 Yanma | 6 |  | Great Marsh 5; Great Marsh 6; Great Marsh 3; Great Marsh 4; +2 more |
| 170 | #318 Carvanha | 6 |  | Great Marsh 5; Great Marsh 6; Great Marsh 3; Great Marsh 4; +2 more |
| 171 | #361 Snorunt | 6 |  | Acuity Lakefront; Route 217; Route 216; Mt Coronet 4F Room 3; +2 more |
| 172 | #403 Shinx | 6 |  | Route 202; Route 204 South; Route 203; Route 204 North; +2 more |
| 173 | #459 Snover | 6 |  | Acuity Lakefront; Route 217; Route 216; Mt Coronet Outside North; +2 more |
| 174 | #060 Poliwag | 7 |  | Route 212 North; Route 214; Eterna City; Route 210 North; +3 more |
| 175 | #079 Slowpoke | 7 |  | Lake Verity (2 maps); Route 204 South; Route 203; Route 204 North; +3 more |
| 176 | #090 Shellder | 7 |  | Valley Windworks Outside; Route 205 South; Route 212 South; Route 213; +3 more |
| 177 | #131 Lapras | 7 |  | Route 212 North; Celestic Town; Eterna City; Twinleaf Town; +3 more |
| 178 | #194 Wooper | 7 |  | Route 212 South; Great Marsh 5; Great Marsh 6; Great Marsh 3; +3 more |
| 179 | #222 Corsola | 7 |  | Valley Windworks Outside; Route 205 South; Route 214; Route 212 South; +3 more |
| 180 | #223 Remoraid | 7 |  | Route 212 South; Route 213; Pastoria City; Sunyshore City; +3 more |
| 181 | #283 Surskit | 7 |  | Route 204 South; Route 203; Oreburgh Gate B1F; Route 204 North; +3 more |
| 182 | #341 Corphish | 7 |  | Oreburgh Gate B1F; Route 204 North; Route 205 North; Route 209; +3 more |
| 183 | #349 Feebas | 7 |  | Route 209; Route 208; Canalave City; Route 220; +3 more |
| 184 | #183 Marill | 8 |  | Mt Coronet 1F South; Route 215; Trophy Garden; Route 212 North; +4 more |
| 185 | #270 Lotad | 8 |  | Route 204 South; Ravaged Path; Route 203; Route 204 North; +4 more |
| 186 | #422 Shellos | 8 |  | Valley Windworks Outside; Route 205 South; Route 212 South; Route 213; +4 more |
| 187 | #092 Gastly | 9 |  | Old Chateau (9 maps); Turnback Cave Entrance (7 maps); Route 209 Lost Tower (2 maps); Route 209 Lost Tower (2 maps); +5 more |
| 188 | #456 Finneon | 9 |  | Valley Windworks Outside; Route 205 South; Canalave City; Iron Island; +5 more |
| 189 | #163 Hoothoot | 10 |  | Route 211 West; Route 210 South; Great Marsh 5; Great Marsh 6; +6 more |
| 190 | #278 Wingull | 10 |  | Route 213; Pastoria City; Iron Island; Route 219; +6 more |
| 191 | #315 Roselia | 10 |  | Route 204 South; Route 204 North; Eterna Forest; Route 205 North; +6 more |
| 192 | #355 Duskull | 10 |  | Turnback Cave Entrance (7 maps); Route 209; Route 209 Lost Tower (2 maps); Route 209 Lost Tower (2 maps); +6 more |
| 193 | #396 Starly | 10 |  | Route 201; Route 202; Lake Verity (2 maps); Route 203; +6 more |
| 194 | #401 Kricketot | 10 |  | Route 201; Route 202; Route 204 South; Route 203; +6 more |
| 195 | #035 Clefairy | 11 |  | Mt Coronet 1F North Room 1; Mt Coronet 1F South; Trophy Garden; Mt Coronet 1F North Room 2; +7 more |
| 196 | #066 Machop | 11 |  | Route 207; Route 211 West; Route 210 North; Route 211 East; +7 more |
| 197 | #095 Onix | 11 |  | Oreburgh Mine B1F; Oreburgh Mine B2F; Wayward Cave 1F; Wayward Cave B1F; +7 more |
| 198 | #399 Bidoof | 11 |  | Route 201; Route 202; Lake Verity (2 maps); Route 203; +7 more |
| 199 | #418 Buizel | 11 |  | Valley Windworks Outside; Route 205 South; Route 212 North; Route 212 South; +7 more |
| 200 | #299 Nosepass | 12 |  | Mt Coronet 1F North Room 1; Mt Coronet 1F South; Mt Coronet 1F North Room 2; Mt Coronet B1F; +8 more |
| 201 | #338 Solrock | 12 |  | Turnback Cave Entrance (7 maps); Turnback Cave Giratina Room; Turnback Cave (7 maps); Mt Coronet 1F Tunnel Room; +8 more |
| 202 | #118 Goldeen | 13 |  | Lake Verity (2 maps); Route 204 South; Route 203; Route 204 North; +9 more |
| 203 | #337 Lunatone | 13 |  | Turnback Cave Pillar 2 Room 1; Turnback Cave (5 maps); Turnback Cave Giratina Room; Turnback Cave (7 maps); +9 more |
| 204 | #339 Barboach | 14 |  | Ravaged Path; Oreburgh Gate B1F; Route 205 North; Mt Coronet 1F South; +10 more |
| 205 | #072 Tentacool | 15 |  | Valley Windworks Outside; Route 205 South; Route 212 South; Route 213; +11 more |
| 206 | #436 Bronzor | 15 |  | Mt Coronet 1F North Room 1; Route 211 West; Turnback Cave Entrance (7 maps); Mt Coronet 1F South; +11 more |
| 207 | #307 Meditite | 16 |  | Mt Coronet 1F North Room 1; Route 211 West; Mt Coronet 1F South; Route 210 North; +12 more |
| 208 | #358 Chimecho | 17 |  | Mt Coronet 1F North Room 1; Route 211 West; Turnback Cave Entrance (7 maps); Mt Coronet 1F South; +13 more |
| 209 | #054 Psyduck | 19 |  | Lake Verity (2 maps); Route 204 South; Ravaged Path; Route 203; +15 more |
| 210 | #074 Geodude | 23 |  | Mt Coronet 1F North Room 1; Wayward Cave 1F; Wayward Cave B1F; Ruin Maniac Cave Short; +19 more |
| 211 | #041 Zubat | 27 |  | Ravaged Path; Oreburgh Gate 1F; Oreburgh Mine B1F; Oreburgh Mine B2F; +23 more |
| 212 | #129 Magikarp | 44 |  | Lake Verity (2 maps); Route 204 South; Ravaged Path; Route 203; +40 more |
