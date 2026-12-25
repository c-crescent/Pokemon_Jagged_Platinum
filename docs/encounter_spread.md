# Wild Encounters Before the Post-Game: Rules and Spread by Line

Two goals are met: every Regular evolution line can be obtained without relying on post-game areas (0.3.0), and every line with wild
encounter slots has at least 5, except the special lines below (0.3.1). What moved where is in the [0.3 changelog](changelog/0.3.md) and in `res/field/maps/*/encounters.json`.

## How things are counted

- **Regular line:** any evolution line that isn't Legendary or Mythical (Phione counts as Mythical). There are 212, babies included.
- **Location:** a pre-post-game map from [encounters_by_level.md](encounters_by_level.md). Maps with identical encounter tables
  (e.g. the 9 Old Chateau rooms, each Turnback Cave pillar) count as one. A line counts there if any member appears.
- **Counted:** land, day/night, surf and all rods, if the method's rate is above 0. Swarms are not counted. Honey trees are flagged
  separately (🍯) since they are not tied to one route.
- **No encounter slots:** the 7 fossil lines (fossils sold at Canalave Mart), Togepi (Cynthia's egg), Spiritomb (Odd Keystone), Rotom
  (special encounter, repeatable after the first Hall of Fame entry) and the lines found only on honey trees.
- **Special lines, left out of the 5-slot goal:** the starters, the Trophy Garden-only lines (Pikachu, Jigglypuff, Meowth, Ditto, Eevee,
  Porygon, Plusle, Minun, Castform) and Unown, whose ruins need their slots for its forms.

## Rules for changing encounters

- **No line loses its last location,** and common lines give up slots first. No line that had 10 or more locations should drop below 10.
- **Slots:** each slot keeps its level, and the line member placed is the stage it would be at that level. Swarms overwrite land slots
  0–1 and day/night overwrites 2–3 (`src/overlay006/wild_encounters.c`), so only slots 4–11 always appear.
- **Shared tables:** maps that share one encounter table get the same edit on every map.
- **Type:** the new Pokémon shares a type with the one it replaces where possible.
- **Level:** the new area's average is within about 10 levels of the line's other locations. Weaker lines go to lower-level areas.
- **Habitat:** caves take no Grass lines, and no Bug/Flying lines unless they are also Rock/Ground/Steel/Ghost/Dark.
  Lost Tower and Old Chateau take only Ghost/Psychic/Dark. Snow areas take only Ice/Water. Only Water lines (and Dratini) go into surf
  or rod slots, with sea lines in the sea and freshwater lines in fresh water.
- **Rods:** levels are the same on every map (Old Rod Lv3–15, Good Rod Lv10–35, Super Rod Lv20–55).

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

| # | Line | Locations | Honey | Where (lowest level first; first 4 shown) |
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
| 18 | #001 Bulbasaur | 1 |  | Route 207 (Lv 5.9) |
| 19 | #004 Charmander | 1 |  | Oreburgh Mine B2F (Lv 6.6) |
| 20 | #007 Squirtle | 1 |  | Route 218 (Lv 29.6) |
| 21 | #025 Pikachu | 1 |  | Trophy Garden (Lv 22.5) |
| 22 | #039 Jigglypuff | 1 |  | Trophy Garden (Lv 22.5) |
| 23 | #052 Meowth | 1 |  | Trophy Garden (Lv 22.5) |
| 24 | #132 Ditto | 1 |  | Trophy Garden (Lv 22.5) |
| 25 | #133 Eevee | 1 |  | Trophy Garden (Lv 22.5) |
| 26 | #137 Porygon | 1 |  | Trophy Garden (Lv 22.5) |
| 27 | #152 Chikorita | 1 |  | Route 207 (Lv 5.9) |
| 28 | #155 Cyndaquil | 1 |  | Oreburgh Mine B2F (Lv 6.6) |
| 29 | #158 Totodile | 1 |  | Route 218 (Lv 29.6) |
| 30 | #201 Unown | 1 |  | Solaceon Ruins Maniac Tunnel (18 maps) (Lv 24.6) |
| 31 | #252 Treecko | 1 |  | Route 207 (Lv 5.9) |
| 32 | #255 Torchic | 1 |  | Oreburgh Mine B2F (Lv 6.6) |
| 33 | #258 Mudkip | 1 |  | Route 218 (Lv 29.6) |
| 34 | #311 Plusle | 1 |  | Trophy Garden (Lv 22.5) |
| 35 | #312 Minun | 1 |  | Trophy Garden (Lv 22.5) |
| 36 | #351 Castform | 1 |  | Trophy Garden (Lv 22.5) |
| 37 | #387 Turtwig | 1 |  | Lake Verity (2 maps) (Lv 3.3) |
| 38 | #390 Chimchar | 1 |  | Lake Verity (2 maps) (Lv 3.3) |
| 39 | #393 Piplup | 1 |  | Lake Verity (2 maps) (Lv 3.3) |
| 40 | #111 Rhyhorn | 2 |  | Route 214 (Lv 22.8); Victory Road 1F (Lv 41.5) |
| 41 | #126 Magmar | 2 |  | Route 210 North (Lv 28.3); Fuego Ironworks Outside (Lv 29.5) |
| 42 | #220 Swinub | 2 |  | Acuity Lakefront (Lv 33.5); Route 217 (Lv 33.5) |
| 43 | #357 Tropius | 2 |  | Great Marsh 1 (Lv 29.2); Great Marsh 2 (Lv 29.2) |
| 44 | #063 Abra | 3 |  | Route 203 (Lv 4.9); Turnback Cave Entrance (7 maps) (Lv 16.7); Route 215 (Lv 20.6) |
| 45 | #077 Ponyta | 3 |  | Route 207 (Lv 5.9); Route 206 (Lv 17.3); Route 210 South (Lv 19.8) |
| 46 | #081 Magnemite | 3 |  | Fuego Ironworks Outside (Lv 29.5); Route 222 (Lv 39.5); Victory Road 2F (Lv 42.4) |
| 47 | #122 Mr. Mime | 3 |  | Trophy Garden (Lv 22.5); Route 218 (Lv 29.6); Iron Island (2 maps) (Lv 32.5) |
| 48 | #123 Scyther | 3 |  | Route 210 South (Lv 19.8); Route 215 (Lv 20.6); Route 210 North (Lv 28.3) |
| 49 | #125 Electabuzz | 3 |  | Mt Coronet Outside South (Lv 38.4); Route 222 (Lv 39.5); Lake Valor (Lv 39.7) |
| 50 | #203 Girafarig | 3 |  | Turnback Cave (5 maps) (Lv 26.7); Valor Lakefront (Lv 26.8); Route 221 (Lv 29.5) |
| 51 | #225 Delibird | 3 |  | Acuity Lakefront (Lv 33.5); Route 217 (Lv 33.5); Route 216 (Lv 33.6) |
| 52 | #226 Mantine | 3 |  | Mt Coronet 4F Rooms 1 And 2 (Lv 37.5); Route 223 (Lv 38.0); Sendoff Spring (Lv 38.4) |
| 53 | #280 Ralts | 3 |  | Route 209 (Lv 18.5); Route 208 (Lv 18.6); Route 212 North (Lv 22.7) |
| 54 | #320 Wailmer | 3 |  | Route 223 (Lv 38.0); Lake Acuity (Lv 39.5); Victory Road B1F (Lv 42.7) |
| 55 | #441 Chatot | 3 |  | Route 213 (Lv 24.6); Route 218 (Lv 29.6); Route 222 (Lv 39.5) |
| 56 | #449 Hippopotas | 3 |  | Ruin Maniac Cave Short (Lv 22.7); Ruin Maniac Cave Long (Lv 23.7); Maniac Tunnel (Lv 24.7) |
| 57 | #013 Weedle | 4 |  | Route 204 South (Lv 4.4); Route 204 North (Lv 9.4); Eterna Forest (Lv 11.7); Route 205 North (Lv 13.2) |
| 58 | #037 Vulpix | 4 |  | Route 206 (Lv 17.3); Route 209 (Lv 18.5); Route 210 South (Lv 19.8); Route 212 North (Lv 22.7) |
| 59 | #050 Diglett | 4 |  | Ravaged Path (Lv 4.8); Oreburgh Gate 1F (Lv 6.1); Oreburgh Mine B1F (Lv 6.2); Oreburgh Mine B2F (Lv 6.6) |
| 60 | #083 Farfetch'd | 4 |  | Great Marsh 3 (Lv 28.2); Great Marsh 1 (Lv 29.2); Great Marsh 2 (Lv 29.2); Route 221 (Lv 29.5) |
| 61 | #106 Hitmonlee | 4 |  | Route 207 (Lv 5.9); Mt Coronet 1F North Room 1 (Lv 14.5); Route 211 West (Lv 14.5); Route 206 (Lv 17.3) |
| 62 | #167 Spinarak | 4 |  | Route 201 (Lv 2.5); Route 202 (Lv 3.1); Route 204 South (Lv 4.4); Route 204 North (Lv 9.4) |
| 63 | #177 Natu | 4 |  | Route 209 Lost Tower (2 maps) (Lv 18.5); Route 209 Lost Tower (2 maps) (Lv 19.5); Route 209 Lost Tower 5F (Lv 20.5); Valor Lakefront (Lv 26.8) |
| 64 | #185 Sudowoodo | 4 |  | Trophy Garden (Lv 22.5); Maniac Tunnel (Lv 24.7); Route 221 (Lv 29.5); Iron Island (2 maps) (Lv 31.4) |
| 65 | #191 Sunkern | 4 |  | Route 204 North (Lv 9.4); Valley Windworks Outside (Lv 10.2); Route 205 South (Lv 10.4); Route 205 North (Lv 13.2) |
| 66 | #202 Wobbuffet | 4 |  | Mt Coronet (2 maps) (Lv 37.5); Mt Coronet 1F Tunnel Room (Lv 37.5); Mt Coronet Outside North (Lv 38.4); Lake Valor (Lv 39.7) |
| 67 | #207 Gligar | 4 |  | Route 206 (Lv 17.3); Mt Coronet 1F South (Lv 18.5); Ruin Maniac Cave Short (Lv 22.7); Ruin Maniac Cave Long (Lv 23.7) |
| 68 | #215 Sneasel | 4 |  | Acuity Lakefront (Lv 33.5); Route 217 (Lv 33.5); Route 216 (Lv 33.6); Lake Acuity (Lv 39.5) |
| 69 | #218 Slugma | 4 |  | Ravaged Path (Lv 4.8); Route 207 (Lv 5.9); Oreburgh Gate 1F (Lv 6.1); Oreburgh Mine B1F (Lv 6.2) |
| 70 | #228 Houndour | 4 |  | Route 214 (Lv 22.8); Maniac Tunnel (Lv 24.7); Valor Lakefront (Lv 26.8); Iron Island (2 maps) (Lv 31.4) |
| 71 | #231 Phanpy | 4 |  | Ravaged Path (Lv 4.8); Oreburgh Gate 1F (Lv 6.1); Oreburgh Mine B1F (Lv 6.2); Oreburgh Mine B2F (Lv 6.6) |
| 72 | #234 Stantler | 4 |  | Route 202 (Lv 3.1); Lake Verity (2 maps) (Lv 3.3); Route 204 South (Lv 4.4); Route 203 (Lv 4.9) |
| 73 | #263 Zigzagoon | 4 |  | Route 201 (Lv 2.5); Route 202 (Lv 3.1); Lake Verity (2 maps) (Lv 3.3); Route 203 (Lv 4.9) |
| 74 | #265 Wurmple | 4 | 🍯 | Route 204 South (Lv 4.4); Route 204 North (Lv 9.4); Eterna Forest (Lv 11.7); Route 205 North (Lv 13.2) |
| 75 | #276 Taillow | 4 |  | Route 214 (Lv 22.8); Route 213 (Lv 24.6); Great Marsh 6 (Lv 27.2); Great Marsh 4 (Lv 28.2) |
| 76 | #290 Nincada | 4 |  | Oreburgh Mine B1F (Lv 6.2); Oreburgh Mine B2F (Lv 6.6); Oreburgh Gate B1F (Lv 8.1); Eterna Forest (Lv 11.7) |
| 77 | #293 Whismur | 4 |  | Route 221 (Lv 29.5); Mt Coronet Outside North (Lv 38.4); Sendoff Spring (Lv 38.4); Route 222 (Lv 39.5) |
| 78 | #300 Skitty | 4 |  | Mt Coronet Outside South (Lv 38.4); Sendoff Spring (Lv 38.4); Route 222 (Lv 39.5); Lake Valor (Lv 39.7) |
| 79 | #309 Electrike | 4 |  | Route 204 North (Lv 9.4); Valley Windworks Outside (Lv 10.2); Route 205 South (Lv 10.4); Eterna Forest (Lv 11.7) |
| 80 | #333 Swablu | 4 |  | Route 213 (Lv 24.6); Valor Lakefront (Lv 26.8); Great Marsh 6 (Lv 27.2); Route 210 North (Lv 28.3) |
| 81 | #335 Zangoose | 4 |  | Route 208 (Lv 18.6); Valor Lakefront (Lv 26.8); Route 210 North (Lv 28.3); Great Marsh 2 (Lv 29.2) |
| 82 | #371 Bagon | 4 |  | Great Marsh 4 (Lv 28.2); Route 210 North (Lv 28.3); Route 211 East (Lv 28.7); Fuego Ironworks Outside (Lv 29.5) |
| 83 | #417 Pachirisu | 4 |  | Valley Windworks Outside (Lv 10.2); Route 205 South (Lv 10.4); Eterna Forest (Lv 11.7); Route 211 West (Lv 14.5) |
| 84 | #443 Gible | 4 |  | Wayward Cave B1F (Lv 18.8); Victory Road 1F (Lv 41.5); Victory Road 2F (Lv 42.4); Victory Road B1F (Lv 42.7) |
| 85 | #010 Caterpie | 5 |  | Route 204 South (Lv 4.4); Route 204 North (Lv 9.4); Eterna Forest (Lv 11.7); Route 205 North (Lv 13.2); +1 more |
| 86 | #016 Pidgey | 5 |  | Route 206 (Lv 17.3); Route 209 (Lv 18.5); Route 208 (Lv 18.6); Route 215 (Lv 20.6); +1 more |
| 87 | #019 Rattata | 5 |  | Route 201 (Lv 2.5); Route 202 (Lv 3.1); Lake Verity (2 maps) (Lv 3.3); Route 203 (Lv 4.9); +1 more |
| 88 | #021 Spearow | 5 |  | Eterna Forest (Lv 11.7); Route 205 North (Lv 13.2); Route 211 West (Lv 14.5); Route 209 (Lv 18.5); +1 more |
| 89 | #023 Ekans | 5 |  | Mt Coronet 1F North Room 1 (Lv 14.5); Turnback Cave Entrance (7 maps) (Lv 16.7); Wayward Cave 1F (Lv 18.4); Mt Coronet 1F South (Lv 18.5); +1 more |
| 90 | #027 Sandshrew | 5 |  | Wayward Cave 1F (Lv 18.4); Mt Coronet 1F South (Lv 18.5); Wayward Cave B1F (Lv 18.8); Ruin Maniac Cave Short (Lv 22.7); +1 more |
| 91 | #029 Nidoran♀ | 5 |  | Route 201 (Lv 2.5); Mt Coronet 1F North Room 1 (Lv 14.5); Turnback Cave Entrance (7 maps) (Lv 16.7); Wayward Cave 1F (Lv 18.4); +1 more |
| 92 | #032 Nidoran♂ | 5 |  | Route 201 (Lv 2.5); Oreburgh Gate 1F (Lv 6.1); Oreburgh Gate B1F (Lv 8.1); Mt Coronet 1F North Room 1 (Lv 14.5); +1 more |
| 93 | #043 Oddish | 5 |  | Great Marsh 3 (Lv 28.2); Route 216 (Lv 33.6); Mt Coronet Outside North (Lv 38.4); Mt Coronet Outside South (Lv 38.4); +1 more |
| 94 | #046 Paras | 5 |  | Route 212 North (Lv 22.7); Great Marsh 5 (Lv 27.2); Great Marsh 1 (Lv 29.2); Great Marsh 2 (Lv 29.2); +1 more |
| 95 | #048 Venonat | 5 |  | Route 206 (Lv 17.3); Route 208 (Lv 18.6); Route 210 South (Lv 19.8); Route 212 South (Lv 24.4); +1 more |
| 96 | #056 Mankey | 5 |  | Route 211 West (Lv 14.5); Route 206 (Lv 17.3); Mt Coronet 1F South (Lv 18.5); Wayward Cave B1F (Lv 18.8); +1 more |
| 97 | #058 Growlithe | 5 |  | Route 201 (Lv 2.5); Route 202 (Lv 3.1); Route 203 (Lv 4.9); Route 207 (Lv 5.9); +1 more |
| 98 | #069 Bellsprout | 5 |  | Eterna Forest (Lv 11.7); Route 209 (Lv 18.5); Route 208 (Lv 18.6); Route 210 South (Lv 19.8); +1 more |
| 99 | #084 Doduo | 5 |  | Route 201 (Lv 2.5); Route 202 (Lv 3.1); Lake Verity (2 maps) (Lv 3.3); Route 204 South (Lv 4.4); +1 more |
| 100 | #086 Seel | 5 |  | Twinleaf Town (Lv 27.0); Route 210 North (Lv 28.3); Route 218 (Lv 29.6); Route 217 (Lv 33.5); +1 more |
| 101 | #088 Grimer | 5 |  | Wayward Cave 1F (Lv 18.4); Ruin Maniac Cave Long (Lv 23.7); Route 212 South (Lv 24.4); Turnback Cave Pillar 2 Room 1 (Lv 26.4); +1 more |
| 102 | #096 Drowzee | 5 |  | Turnback Cave Entrance (7 maps) (Lv 16.7); Wayward Cave 1F (Lv 18.4); Mt Coronet 1F South (Lv 18.5); Wayward Cave B1F (Lv 18.8); +1 more |
| 103 | #098 Krabby | 5 |  | Pastoria City (Lv 26.5); Route 219 (Lv 27.0); Great Marsh 3 (Lv 28.2); Great Marsh 4 (Lv 28.2); +1 more |
| 104 | #100 Voltorb | 5 |  | Route 211 East (Lv 28.7); Great Marsh 1 (Lv 29.2); Fuego Ironworks Outside (Lv 29.5); Route 218 (Lv 29.6); +1 more |
| 105 | #102 Exeggcute | 5 |  | Route 209 Lost Tower (2 maps) (Lv 18.5); Route 209 Lost Tower 5F (Lv 20.5); Route 215 (Lv 20.6); Great Marsh 5 (Lv 27.2); +1 more |
| 106 | #104 Cubone | 5 |  | Ravaged Path (Lv 4.8); Route 203 (Lv 4.9); Route 207 (Lv 5.9); Oreburgh Mine B1F (Lv 6.2); +1 more |
| 107 | #108 Lickitung | 5 |  | Route 206 (Lv 17.3); Route 209 (Lv 18.5); Route 208 (Lv 18.6); Route 210 South (Lv 19.8); +1 more |
| 108 | #109 Koffing | 5 |  | Iron Island (2 maps) (Lv 31.4); Iron Island (2 maps) (Lv 32.5); Mt Coronet 1F North Room 2 (Lv 33.5); Mt Coronet B1F (Lv 33.5); +1 more |
| 109 | #113 Chansey | 5 |  | Route 209 (Lv 18.5); Route 210 South (Lv 19.8); Route 215 (Lv 20.6); Trophy Garden (Lv 22.5); +1 more |
| 110 | #115 Kangaskhan | 5 |  | Valor Lakefront (Lv 26.8); Great Marsh 5 (Lv 27.2); Great Marsh 6 (Lv 27.2); Great Marsh 4 (Lv 28.2); +1 more |
| 111 | #116 Horsea | 5 |  | Canalave City (Lv 27.0); Eterna City (Lv 27.0); Route 219 (Lv 27.0); Route 220 (Lv 27.0); +1 more |
| 112 | #120 Staryu | 5 |  | Route 212 South (Lv 24.4); Canalave City (Lv 27.0); Iron Island (Lv 27.0); Sunyshore City (Lv 37.0); +1 more |
| 113 | #124 Jynx | 5 |  | Wayward Cave 1F (Lv 18.4); Route 212 North (Lv 22.7); Turnback Cave Pillar 2 Room 1 (Lv 26.4); Turnback Cave (5 maps) (Lv 26.7); +1 more |
| 114 | #127 Pinsir | 5 |  | Great Marsh 6 (Lv 27.2); Great Marsh 4 (Lv 28.2); Route 210 North (Lv 28.3); Route 211 East (Lv 28.7); +1 more |
| 115 | #128 Tauros | 5 |  | Route 210 South (Lv 19.8); Route 215 (Lv 20.6); Route 214 (Lv 22.8); Great Marsh 5 (Lv 27.2); +1 more |
| 116 | #161 Sentret | 5 |  | Route 201 (Lv 2.5); Route 202 (Lv 3.1); Lake Verity (2 maps) (Lv 3.3); Route 204 South (Lv 4.4); +1 more |
| 117 | #165 Ledyba | 5 |  | Route 201 (Lv 2.5); Route 202 (Lv 3.1); Lake Verity (2 maps) (Lv 3.3); Route 207 (Lv 5.9); +1 more |
| 118 | #170 Chinchou | 5 |  | Route 213 (Lv 24.6); Celestic Town (Lv 27.0); Eterna City (Lv 27.0); Route 220 (Lv 27.0); +1 more |
| 119 | #179 Mareep | 5 |  | Valley Windworks Outside (Lv 10.2); Route 214 (Lv 22.8); Route 212 South (Lv 24.4); Route 213 (Lv 24.6); +1 more |
| 120 | #187 Hoppip | 5 |  | Route 201 (Lv 2.5); Route 204 South (Lv 4.4); Route 203 (Lv 4.9); Route 205 South (Lv 10.4); +1 more |
| 121 | #198 Murkrow | 5 |  | Eterna Forest (Lv 11.7); Route 209 Lost Tower (2 maps) (Lv 18.5); Route 209 Lost Tower (2 maps) (Lv 19.5); Route 209 Lost Tower 5F (Lv 20.5); +1 more |
| 122 | #200 Misdreavus | 5 |  | Eterna Forest (Lv 11.7); Route 209 Lost Tower (2 maps) (Lv 18.5); Route 209 Lost Tower (2 maps) (Lv 19.5); Route 209 Lost Tower 5F (Lv 20.5); +1 more |
| 123 | #204 Pineco | 5 |  | Route 204 South (Lv 4.4); Ravaged Path (Lv 4.8); Route 203 (Lv 4.9); Route 204 North (Lv 9.4); +1 more |
| 124 | #206 Dunsparce | 5 |  | Route 209 (Lv 18.5); Route 208 (Lv 18.6); Route 210 South (Lv 19.8); Route 212 North (Lv 22.7); +1 more |
| 125 | #209 Snubbull | 5 |  | Route 204 North (Lv 9.4); Route 205 South (Lv 10.4); Route 205 North (Lv 13.2); Route 209 (Lv 18.5); +1 more |
| 126 | #211 Qwilfish | 5 |  | Pastoria City (Lv 26.5); Iron Island (Lv 27.0); Route 219 (Lv 27.0); Great Marsh 6 (Lv 27.2); +1 more |
| 127 | #216 Teddiursa | 5 |  | Mt Coronet Outside North (Lv 38.4); Mt Coronet Outside South (Lv 38.4); Sendoff Spring (Lv 38.4); Lake Acuity (Lv 39.5); +1 more |
| 128 | #227 Skarmory | 5 |  | Turnback Cave (7 maps) (Lv 36.7); Mt Coronet 1F Tunnel Room (Lv 37.5); Mt Coronet 6F (Lv 38.0); Lake Valor (Lv 39.7); +1 more |
| 129 | #235 Smeargle | 5 |  | Route 205 North (Lv 13.2); Route 211 West (Lv 14.5); Route 209 (Lv 18.5); Route 208 (Lv 18.6); +1 more |
| 130 | #241 Miltank | 5 |  | Route 210 South (Lv 19.8); Route 212 North (Lv 22.7); Route 212 South (Lv 24.4); Valor Lakefront (Lv 26.8); +1 more |
| 131 | #246 Larvitar | 5 |  | Route 206 (Lv 17.3); Wayward Cave 1F (Lv 18.4); Mt Coronet 1F South (Lv 18.5); Wayward Cave B1F (Lv 18.8); +1 more |
| 132 | #261 Poochyena | 5 |  | Ruin Maniac Cave Short (Lv 22.7); Route 214 (Lv 22.8); Route 212 South (Lv 24.4); Turnback Cave Pillar 2 Room 1 (Lv 26.4); +1 more |
| 133 | #273 Seedot | 5 |  | Route 204 South (Lv 4.4); Route 203 (Lv 4.9); Route 204 North (Lv 9.4); Eterna Forest (Lv 11.7); +1 more |
| 134 | #285 Shroomish | 5 |  | Great Marsh 3 (Lv 28.2); Route 210 North (Lv 28.3); Route 211 East (Lv 28.7); Route 221 (Lv 29.5); +1 more |
| 135 | #287 Slakoth | 5 |  | Route 202 (Lv 3.1); Lake Verity (2 maps) (Lv 3.3); Route 204 North (Lv 9.4); Route 205 South (Lv 10.4); +1 more |
| 136 | #296 Makuhita | 5 |  | Oreburgh Mine B1F (Lv 6.2); Oreburgh Gate B1F (Lv 8.1); Mt Coronet 1F North Room 1 (Lv 14.5); Route 211 West (Lv 14.5); +1 more |
| 137 | #302 Sableye | 5 |  | Iron Island (2 maps) (Lv 31.4); Iron Island 1F (Lv 31.4); Iron Island (2 maps) (Lv 32.5); Turnback Cave Giratina Room (Lv 36.5); +1 more |
| 138 | #303 Mawile | 5 |  | Iron Island B3F (Lv 31.2); Iron Island (2 maps) (Lv 31.4); Iron Island (2 maps) (Lv 32.5); Mt Coronet 1F North Room 2 (Lv 33.5); +1 more |
| 139 | #304 Aron | 5 |  | Fuego Ironworks Outside (Lv 29.5); Iron Island B3F (Lv 31.2); Iron Island (2 maps) (Lv 31.4); Iron Island 1F (Lv 31.4); +1 more |
| 140 | #313 Volbeat | 5 |  | Great Marsh 5 (Lv 27.2); Great Marsh 6 (Lv 27.2); Great Marsh 3 (Lv 28.2); Great Marsh 4 (Lv 28.2); +1 more |
| 141 | #314 Illumise | 5 |  | Valor Lakefront (Lv 26.8); Great Marsh 5 (Lv 27.2); Great Marsh 6 (Lv 27.2); Great Marsh 3 (Lv 28.2); +1 more |
| 142 | #316 Gulpin | 5 |  | Turnback Cave (5 maps) (Lv 26.7); Great Marsh 3 (Lv 28.2); Iron Island B3F (Lv 31.2); Iron Island 1F (Lv 31.4); +1 more |
| 143 | #322 Numel | 5 |  | Ruin Maniac Cave Short (Lv 22.7); Route 214 (Lv 22.8); Maniac Tunnel (Lv 24.7); Iron Island B3F (Lv 31.2); +1 more |
| 144 | #324 Torkoal | 5 |  | Route 211 East (Lv 28.7); Great Marsh 2 (Lv 29.2); Fuego Ironworks Outside (Lv 29.5); Route 221 (Lv 29.5); +1 more |
| 145 | #325 Spoink | 5 |  | Route 211 West (Lv 14.5); Wayward Cave 1F (Lv 18.4); Wayward Cave B1F (Lv 18.8); Route 214 (Lv 22.8); +1 more |
| 146 | #327 Spinda | 5 |  | Route 209 (Lv 18.5); Route 208 (Lv 18.6); Route 215 (Lv 20.6); Route 213 (Lv 24.6); +1 more |
| 147 | #328 Trapinch | 5 |  | Route 214 (Lv 22.8); Ruin Maniac Cave Long (Lv 23.7); Maniac Tunnel (Lv 24.7); Iron Island B3F (Lv 31.2); +1 more |
| 148 | #331 Cacnea | 5 |  | Route 212 North (Lv 22.7); Route 214 (Lv 22.8); Route 212 South (Lv 24.4); Route 213 (Lv 24.6); +1 more |
| 149 | #336 Seviper | 5 |  | Route 208 (Lv 18.6); Turnback Cave Pillar 2 Room 1 (Lv 26.4); Turnback Cave (5 maps) (Lv 26.7); Route 210 North (Lv 28.3); +1 more |
| 150 | #343 Baltoy | 5 |  | Route 206 (Lv 17.3); Wayward Cave 1F (Lv 18.4); Ruin Maniac Cave Short (Lv 22.7); Ruin Maniac Cave Long (Lv 23.7); +1 more |
| 151 | #352 Kecleon | 5 |  | Valor Lakefront (Lv 26.8); Great Marsh 3 (Lv 28.2); Great Marsh 4 (Lv 28.2); Great Marsh 1 (Lv 29.2); +1 more |
| 152 | #353 Shuppet | 5 |  | Old Chateau (9 maps) (Lv 15.8); Turnback Cave Entrance (7 maps) (Lv 16.7); Route 209 Lost Tower (2 maps) (Lv 18.5); Route 209 Lost Tower (2 maps) (Lv 19.5); +1 more |
| 153 | #359 Absol | 5 |  | Mt Coronet 1F Tunnel Room (Lv 37.5); Mt Coronet 5F (Lv 37.7); Mt Coronet 6F (Lv 38.0); Mt Coronet Outside North (Lv 38.4); +1 more |
| 154 | #363 Spheal | 5 |  | Pastoria City (Lv 26.5); Canalave City (Lv 27.0); Iron Island (Lv 27.0); Route 218 (Lv 29.6); +1 more |
| 155 | #366 Clamperl | 5 |  | Route 213 (Lv 24.6); Great Marsh 1 (Lv 29.2); Fuego Ironworks Outside (Lv 29.5); Route 221 (Lv 29.5); +1 more |
| 156 | #369 Relicanth | 5 |  | Sunyshore City (Lv 37.0); Pokemon League (Lv 38.0); Lake Acuity (Lv 39.5); Route 222 (Lv 39.5); +1 more |
| 157 | #370 Luvdisc | 5 |  | Mt Coronet B1F (Lv 33.5); Sunyshore City (Lv 37.0); Pokemon League (Lv 38.0); Route 223 (Lv 38.0); +1 more |
| 158 | #374 Beldum | 5 |  | Turnback Cave (7 maps) (Lv 36.7); Mt Coronet (2 maps) (Lv 37.5); Mt Coronet 1F Tunnel Room (Lv 37.5); Mt Coronet 4F Rooms 1 And 2 (Lv 37.5); +1 more |
| 159 | #425 Drifloon | 5 |  | Ravaged Path (Lv 4.8); Oreburgh Gate 1F (Lv 6.1); Oreburgh Mine B1F (Lv 6.2); Oreburgh Gate B1F (Lv 8.1); +1 more |
| 160 | #427 Buneary | 5 |  | Route 201 (Lv 2.5); Route 202 (Lv 3.1); Route 203 (Lv 4.9); Route 207 (Lv 5.9); +1 more |
| 161 | #431 Glameow | 5 |  | Route 218 (Lv 29.6); Mt Coronet Outside North (Lv 38.4); Mt Coronet Outside South (Lv 38.4); Sendoff Spring (Lv 38.4); +1 more |
| 162 | #434 Stunky | 5 |  | Route 206 (Lv 17.3); Route 214 (Lv 22.8); Route 221 (Lv 29.5); Iron Island 1F (Lv 31.4); +1 more |
| 163 | #447 Riolu | 5 |  | Iron Island B3F (Lv 31.2); Iron Island (2 maps) (Lv 32.5); Mt Coronet 1F North Room 2 (Lv 33.5); Mt Coronet B1F (Lv 33.5); +1 more |
| 164 | #451 Skorupi | 5 |  | Route 209 Lost Tower (2 maps) (Lv 18.5); Wayward Cave B1F (Lv 18.8); Route 209 Lost Tower (2 maps) (Lv 19.5); Route 209 Lost Tower 5F (Lv 20.5); +1 more |
| 165 | #453 Croagunk | 5 |  | Route 212 South (Lv 24.4); Turnback Cave Pillar 2 Room 1 (Lv 26.4); Turnback Cave (5 maps) (Lv 26.7); Great Marsh 2 (Lv 29.2); +1 more |
| 166 | #455 Carnivine | 5 |  | Great Marsh 4 (Lv 28.2); Route 211 East (Lv 28.7); Great Marsh 1 (Lv 29.2); Route 221 (Lv 29.5); +1 more |
| 167 | #114 Tangela | 6 |  | Great Marsh 5 (Lv 27.2); Great Marsh 6 (Lv 27.2); Great Marsh 3 (Lv 28.2); Great Marsh 4 (Lv 28.2); +2 more |
| 168 | #147 Dratini | 6 |  | Route 208 (Lv 18.6); Route 214 (Lv 22.8); Route 210 North (Lv 28.3); Mt Coronet B1F (Lv 33.5); +2 more |
| 169 | #193 Yanma | 6 |  | Great Marsh 5 (Lv 27.2); Great Marsh 6 (Lv 27.2); Great Marsh 3 (Lv 28.2); Great Marsh 4 (Lv 28.2); +2 more |
| 170 | #318 Carvanha | 6 |  | Great Marsh 5 (Lv 27.2); Great Marsh 6 (Lv 27.2); Great Marsh 3 (Lv 28.2); Great Marsh 4 (Lv 28.2); +2 more |
| 171 | #361 Snorunt | 6 |  | Acuity Lakefront (Lv 33.5); Route 217 (Lv 33.5); Route 216 (Lv 33.6); Mt Coronet 4F Room 3 (Lv 37.6); +2 more |
| 172 | #403 Shinx | 6 |  | Route 202 (Lv 3.1); Route 204 South (Lv 4.4); Route 203 (Lv 4.9); Route 204 North (Lv 9.4); +2 more |
| 173 | #459 Snover | 6 |  | Acuity Lakefront (Lv 33.5); Route 217 (Lv 33.5); Route 216 (Lv 33.6); Mt Coronet Outside North (Lv 38.4); +2 more |
| 174 | #060 Poliwag | 7 |  | Route 212 North (Lv 22.7); Route 214 (Lv 22.8); Eterna City (Lv 27.0); Route 210 North (Lv 28.3); +3 more |
| 175 | #079 Slowpoke | 7 |  | Lake Verity (2 maps) (Lv 3.3); Route 204 South (Lv 4.4); Route 203 (Lv 4.9); Route 204 North (Lv 9.4); +3 more |
| 176 | #090 Shellder | 7 |  | Valley Windworks Outside (Lv 10.2); Route 205 South (Lv 10.4); Route 212 South (Lv 24.4); Route 213 (Lv 24.6); +3 more |
| 177 | #131 Lapras | 7 |  | Route 212 North (Lv 22.7); Celestic Town (Lv 27.0); Eterna City (Lv 27.0); Twinleaf Town (Lv 27.0); +3 more |
| 178 | #194 Wooper | 7 |  | Route 212 South (Lv 24.4); Great Marsh 5 (Lv 27.2); Great Marsh 6 (Lv 27.2); Great Marsh 3 (Lv 28.2); +3 more |
| 179 | #222 Corsola | 7 |  | Valley Windworks Outside (Lv 10.2); Route 205 South (Lv 10.4); Route 214 (Lv 22.8); Route 212 South (Lv 24.4); +3 more |
| 180 | #223 Remoraid | 7 |  | Route 212 South (Lv 24.4); Route 213 (Lv 24.6); Pastoria City (Lv 26.5); Sunyshore City (Lv 37.0); +3 more |
| 181 | #283 Surskit | 7 |  | Route 204 South (Lv 4.4); Route 203 (Lv 4.9); Oreburgh Gate B1F (Lv 8.1); Route 204 North (Lv 9.4); +3 more |
| 182 | #341 Corphish | 7 |  | Oreburgh Gate B1F (Lv 8.1); Route 204 North (Lv 9.4); Route 205 North (Lv 13.2); Route 209 (Lv 18.5); +3 more |
| 183 | #349 Feebas | 7 |  | Route 209 (Lv 18.5); Route 208 (Lv 18.6); Canalave City (Lv 27.0); Route 220 (Lv 27.0); +3 more |
| 184 | #183 Marill | 8 |  | Mt Coronet 1F South (Lv 18.5); Route 215 (Lv 20.6); Trophy Garden (Lv 22.5); Route 212 North (Lv 22.7); +4 more |
| 185 | #270 Lotad | 8 |  | Route 204 South (Lv 4.4); Ravaged Path (Lv 4.8); Route 203 (Lv 4.9); Route 204 North (Lv 9.4); +4 more |
| 186 | #422 Shellos | 8 |  | Valley Windworks Outside (Lv 10.2); Route 205 South (Lv 10.4); Route 212 South (Lv 24.4); Route 213 (Lv 24.6); +4 more |
| 187 | #092 Gastly | 9 |  | Old Chateau (9 maps) (Lv 15.8); Turnback Cave Entrance (7 maps) (Lv 16.7); Route 209 Lost Tower (2 maps) (Lv 18.5); Route 209 Lost Tower (2 maps) (Lv 19.5); +5 more |
| 188 | #456 Finneon | 9 |  | Valley Windworks Outside (Lv 10.2); Route 205 South (Lv 10.4); Canalave City (Lv 27.0); Iron Island (Lv 27.0); +5 more |
| 189 | #163 Hoothoot | 10 |  | Route 211 West (Lv 14.5); Route 210 South (Lv 19.8); Great Marsh 5 (Lv 27.2); Great Marsh 6 (Lv 27.2); +6 more |
| 190 | #278 Wingull | 10 |  | Route 213 (Lv 24.6); Pastoria City (Lv 26.5); Iron Island (Lv 27.0); Route 219 (Lv 27.0); +6 more |
| 191 | #315 Roselia | 10 |  | Route 204 South (Lv 4.4); Route 204 North (Lv 9.4); Eterna Forest (Lv 11.7); Route 205 North (Lv 13.2); +6 more |
| 192 | #355 Duskull | 10 |  | Turnback Cave Entrance (7 maps) (Lv 16.7); Route 209 (Lv 18.5); Route 209 Lost Tower (2 maps) (Lv 18.5); Route 209 Lost Tower (2 maps) (Lv 19.5); +6 more |
| 193 | #396 Starly | 10 |  | Route 201 (Lv 2.5); Route 202 (Lv 3.1); Lake Verity (2 maps) (Lv 3.3); Route 203 (Lv 4.9); +6 more |
| 194 | #401 Kricketot | 10 |  | Route 201 (Lv 2.5); Route 202 (Lv 3.1); Route 204 South (Lv 4.4); Route 203 (Lv 4.9); +6 more |
| 195 | #035 Clefairy | 11 |  | Mt Coronet 1F North Room 1 (Lv 14.5); Mt Coronet 1F South (Lv 18.5); Trophy Garden (Lv 22.5); Mt Coronet 1F North Room 2 (Lv 33.5); +7 more |
| 196 | #066 Machop | 11 |  | Route 207 (Lv 5.9); Route 211 West (Lv 14.5); Route 210 North (Lv 28.3); Route 211 East (Lv 28.7); +7 more |
| 197 | #095 Onix | 11 |  | Oreburgh Mine B1F (Lv 6.2); Oreburgh Mine B2F (Lv 6.6); Wayward Cave 1F (Lv 18.4); Wayward Cave B1F (Lv 18.8); +7 more |
| 198 | #399 Bidoof | 11 |  | Route 201 (Lv 2.5); Route 202 (Lv 3.1); Lake Verity (2 maps) (Lv 3.3); Route 203 (Lv 4.9); +7 more |
| 199 | #418 Buizel | 11 |  | Valley Windworks Outside (Lv 10.2); Route 205 South (Lv 10.4); Route 212 North (Lv 22.7); Route 212 South (Lv 24.4); +7 more |
| 200 | #299 Nosepass | 12 |  | Mt Coronet 1F North Room 1 (Lv 14.5); Mt Coronet 1F South (Lv 18.5); Mt Coronet 1F North Room 2 (Lv 33.5); Mt Coronet B1F (Lv 33.5); +8 more |
| 201 | #338 Solrock | 12 |  | Turnback Cave Entrance (7 maps) (Lv 16.7); Turnback Cave Giratina Room (Lv 36.5); Turnback Cave (7 maps) (Lv 36.7); Mt Coronet 1F Tunnel Room (Lv 37.5); +8 more |
| 202 | #118 Goldeen | 13 |  | Lake Verity (2 maps) (Lv 3.3); Route 204 South (Lv 4.4); Route 203 (Lv 4.9); Route 204 North (Lv 9.4); +9 more |
| 203 | #337 Lunatone | 13 |  | Turnback Cave Pillar 2 Room 1 (Lv 26.4); Turnback Cave (5 maps) (Lv 26.7); Turnback Cave Giratina Room (Lv 36.5); Turnback Cave (7 maps) (Lv 36.7); +9 more |
| 204 | #339 Barboach | 14 |  | Ravaged Path (Lv 4.8); Oreburgh Gate B1F (Lv 8.1); Route 205 North (Lv 13.2); Mt Coronet 1F South (Lv 18.5); +10 more |
| 205 | #072 Tentacool | 15 |  | Valley Windworks Outside (Lv 10.2); Route 205 South (Lv 10.4); Route 212 South (Lv 24.4); Route 213 (Lv 24.6); +11 more |
| 206 | #436 Bronzor | 15 |  | Mt Coronet 1F North Room 1 (Lv 14.5); Route 211 West (Lv 14.5); Turnback Cave Entrance (7 maps) (Lv 16.7); Mt Coronet 1F South (Lv 18.5); +11 more |
| 207 | #307 Meditite | 16 |  | Mt Coronet 1F North Room 1 (Lv 14.5); Route 211 West (Lv 14.5); Mt Coronet 1F South (Lv 18.5); Route 210 North (Lv 28.3); +12 more |
| 208 | #358 Chimecho | 17 |  | Mt Coronet 1F North Room 1 (Lv 14.5); Route 211 West (Lv 14.5); Turnback Cave Entrance (7 maps) (Lv 16.7); Mt Coronet 1F South (Lv 18.5); +13 more |
| 209 | #054 Psyduck | 19 |  | Lake Verity (2 maps) (Lv 3.3); Route 204 South (Lv 4.4); Ravaged Path (Lv 4.8); Route 203 (Lv 4.9); +15 more |
| 210 | #074 Geodude | 23 |  | Mt Coronet 1F North Room 1 (Lv 14.5); Wayward Cave 1F (Lv 18.4); Wayward Cave B1F (Lv 18.8); Ruin Maniac Cave Short (Lv 22.7); +19 more |
| 211 | #041 Zubat | 27 |  | Ravaged Path (Lv 4.8); Oreburgh Gate 1F (Lv 6.1); Oreburgh Mine B1F (Lv 6.2); Oreburgh Mine B2F (Lv 6.6); +23 more |
| 212 | #129 Magikarp | 44 |  | Lake Verity (2 maps) (Lv 3.3); Route 204 South (Lv 4.4); Ravaged Path (Lv 4.8); Route 203 (Lv 4.9); +40 more |
