# Wild Encounter Maps by Average Level

Every map whose `encounters.json` has wild Pokémon, sorted by average level.

- **Basis:** land (grass/cave) encounters; if a map has none, surfing; if none, Super Rod → Good Rod → Old Rod.
- **Average:** weighted by this hack's slot encounter chances (`src/overlay006/wild_encounters.c`):
  land slots 12/11/10/10/9/9/8/7/7/6/6/5 %; surf and Good Rod 40/20/20/10/10 %; Old Rod 50/35/5/5/5 %; Super Rod 40/20/25/5/10 %.
  Water slot level = midpoint of its min/max range; water Min/Max are the lowest/highest slot midpoints.
- Generated from `res/field/maps/*/encounters.json`; swarm/time-of-day replacements are not counted.

158 maps.

Post-game maps (✔): Resort Area, Snowpoint Temple 1F–B5F, Victory Road 1F Rooms 1–3, Routes 224–230,
Stark Mountain (outside, Rooms 1–2). This file is the source of truth for which encounter maps count as post-game.

| # | Map | Basis | Avg Lv | Min | Max | Post-game |
|---|---|---|---|---|---|---|
| 1 | Route 201 (`route_201`) | Land | 2.5 | 2 | 3 | |
| 2 | Route 202 (`route_202`) | Land | 3.1 | 2 | 4 | |
| 3 | Lake Verity (`lake_verity`) | Land | 3.3 | 2 | 5 | |
| 4 | Lake Verity Low Water (`lake_verity_low_water`) | Land | 3.3 | 2 | 5 | |
| 5 | Route 204 South (`route_204_south`) | Land | 4.4 | 3 | 6 | |
| 6 | Ravaged Path (`ravaged_path`) | Land | 4.8 | 3 | 6 | |
| 7 | Route 203 (`route_203`) | Land | 4.9 | 4 | 7 | |
| 8 | Route 207 (`route_207`) | Land | 5.9 | 5 | 8 | |
| 9 | Oreburgh Gate 1F (`oreburgh_gate_1f`) | Land | 6.1 | 5 | 8 | |
| 10 | Oreburgh Mine B1F (`oreburgh_mine_b1f`) | Land | 6.2 | 4 | 8 | |
| 11 | Oreburgh Mine B2F (`oreburgh_mine_b2f`) | Land | 6.6 | 5 | 9 | |
| 12 | Oreburgh Gate B1F (`oreburgh_gate_b1f`) | Land | 8.1 | 6 | 10 | |
| 13 | Route 204 North (`route_204_north`) | Land | 9.4 | 8 | 11 | |
| 14 | Valley Windworks Outside (`valley_windworks_outside`) | Land | 10.2 | 9 | 12 | |
| 15 | Route 205 South (`route_205_south`) | Land | 10.4 | 9 | 12 | |
| 16 | Eterna Forest (`eterna_forest`) | Land | 11.7 | 10 | 14 | |
| 17 | Route 205 North (`route_205_north`) | Land | 13.2 | 12 | 15 | |
| 18 | Mt Coronet 1F North Room 1 (`mt_coronet_1f_north_room_1`) | Land | 14.5 | 13 | 16 | |
| 19 | Route 211 West (`route_211_west`) | Land | 14.5 | 13 | 16 | |
| 20 | Old Chateau (`old_chateau`) | Land | 15.8 | 14 | 17 | |
| 21 | Old Chateau Back East Room (`old_chateau_back_east_room`) | Land | 15.8 | 14 | 17 | |
| 22 | Old Chateau Back Middle East Room (`old_chateau_back_middle_east_room`) | Land | 15.8 | 14 | 17 | |
| 23 | Old Chateau Back Middle Room (`old_chateau_back_middle_room`) | Land | 15.8 | 14 | 17 | |
| 24 | Old Chateau Back Middle West Room (`old_chateau_back_middle_west_room`) | Land | 15.8 | 14 | 17 | |
| 25 | Old Chateau Back West Room (`old_chateau_back_west_room`) | Land | 15.8 | 14 | 17 | |
| 26 | Old Chateau Corridor (`old_chateau_corridor`) | Land | 15.8 | 14 | 17 | |
| 27 | Old Chateau Dining Area (`old_chateau_dining_area`) | Land | 15.8 | 14 | 17 | |
| 28 | Old Chateau Side Rooms (`old_chateau_side_rooms`) | Land | 15.8 | 14 | 17 | |
| 29 | Turnback Cave Entrance (`turnback_cave_entrance`) | Land | 16.7 | 15 | 18 | |
| 30 | Turnback Cave Pillar 1 Room 1 (`turnback_cave_pillar_1_room_1`) | Land | 16.7 | 15 | 18 | |
| 31 | Turnback Cave Pillar 1 Room 2 (`turnback_cave_pillar_1_room_2`) | Land | 16.7 | 15 | 18 | |
| 32 | Turnback Cave Pillar 1 Room 3 (`turnback_cave_pillar_1_room_3`) | Land | 16.7 | 15 | 18 | |
| 33 | Turnback Cave Pillar 1 Room 4 (`turnback_cave_pillar_1_room_4`) | Land | 16.7 | 15 | 18 | |
| 34 | Turnback Cave Pillar 1 Room 5 (`turnback_cave_pillar_1_room_5`) | Land | 16.7 | 15 | 18 | |
| 35 | Turnback Cave Pillar 1 Room 6 (`turnback_cave_pillar_1_room_6`) | Land | 16.7 | 15 | 18 | |
| 36 | Route 206 (`route_206`) | Land | 17.3 | 16 | 19 | |
| 37 | Wayward Cave 1F (`wayward_cave_1f`) | Land | 18.4 | 17 | 20 | |
| 38 | Mt Coronet 1F South (`mt_coronet_1f_south`) | Land | 18.5 | 17 | 20 | |
| 39 | Route 209 (`route_209`) | Land | 18.5 | 17 | 20 | |
| 40 | Route 209 Lost Tower 1F (`route_209_lost_tower_1f`) | Land | 18.5 | 17 | 20 | |
| 41 | Route 209 Lost Tower 2F (`route_209_lost_tower_2f`) | Land | 18.5 | 17 | 20 | |
| 42 | Route 208 (`route_208`) | Land | 18.6 | 17 | 20 | |
| 43 | Wayward Cave B1F (`wayward_cave_b1f`) | Land | 18.8 | 17 | 20 | |
| 44 | Route 209 Lost Tower 3F (`route_209_lost_tower_3f`) | Land | 19.5 | 18 | 21 | |
| 45 | Route 209 Lost Tower 4F (`route_209_lost_tower_4f`) | Land | 19.5 | 18 | 21 | |
| 46 | Route 210 South (`route_210_south`) | Land | 19.8 | 18 | 21 | |
| 47 | Route 209 Lost Tower 5F (`route_209_lost_tower_5f`) | Land | 20.5 | 19 | 22 | |
| 48 | Route 215 (`route_215`) | Land | 20.6 | 19 | 22 | |
| 49 | Trophy Garden (`trophy_garden`) | Land | 22.5 | 21 | 24 | |
| 50 | Route 212 North (`route_212_north`) | Land | 22.7 | 21 | 24 | |
| 51 | Ruin Maniac Cave Short (`ruin_maniac_cave_short`) | Land | 22.7 | 21 | 24 | |
| 52 | Route 214 (`route_214`) | Land | 22.8 | 21 | 24 | |
| 53 | Ruin Maniac Cave Long (`ruin_maniac_cave_long`) | Land | 23.7 | 22 | 25 | |
| 54 | Route 212 South (`route_212_south`) | Land | 24.4 | 23 | 26 | |
| 55 | Route 213 (`route_213`) | Land | 24.6 | 23 | 26 | |
| 56 | Solaceon Ruins Maniac Tunnel Room (`solaceon_ruins_maniac_tunnel_room`) | Land | 24.6 | 20 | 30 | |
| 57 | Solaceon Ruins Room 1 Northwest Dead End (`solaceon_ruins_room_1_northwest_dead_end`) | Land | 24.6 | 20 | 30 | |
| 58 | Solaceon Ruins Room 1 Southeast Dead End (`solaceon_ruins_room_1_southeast_dead_end`) | Land | 24.6 | 20 | 30 | |
| 59 | Solaceon Ruins Room 2 (`solaceon_ruins_room_2`) | Land | 24.6 | 20 | 30 | |
| 60 | Solaceon Ruins Room 2 Northeast Dead End (`solaceon_ruins_room_2_northeast_dead_end`) | Land | 24.6 | 20 | 30 | |
| 61 | Solaceon Ruins Room 2 Southeast Dead End (`solaceon_ruins_room_2_southeast_dead_end`) | Land | 24.6 | 20 | 30 | |
| 62 | Solaceon Ruins Room 3 (`solaceon_ruins_room_3`) | Land | 24.6 | 20 | 30 | |
| 63 | Solaceon Ruins Room 3 Northwest Dead End (`solaceon_ruins_room_3_northwest_dead_end`) | Land | 24.6 | 20 | 30 | |
| 64 | Solaceon Ruins Room 3 Southwest Dead End (`solaceon_ruins_room_3_southwest_dead_end`) | Land | 24.6 | 20 | 30 | |
| 65 | Solaceon Ruins Room 4 (`solaceon_ruins_room_4`) | Land | 24.6 | 20 | 30 | |
| 66 | Solaceon Ruins Room 4 Southeast Dead End (`solaceon_ruins_room_4_southeast_dead_end`) | Land | 24.6 | 20 | 30 | |
| 67 | Solaceon Ruins Room 5 (`solaceon_ruins_room_5`) | Land | 24.6 | 20 | 30 | |
| 68 | Solaceon Ruins Room 5 Southeast Deadend (`solaceon_ruins_room_5_southeast_deadend`) | Land | 24.6 | 20 | 30 | |
| 69 | Solaceon Ruins Room 5 Southwest Dead End (`solaceon_ruins_room_5_southwest_dead_end`) | Land | 24.6 | 20 | 30 | |
| 70 | Solaceon Ruins Room 6 (`solaceon_ruins_room_6`) | Land | 24.6 | 20 | 30 | |
| 71 | Solaceon Ruins Room 6 Northwest Dead End (`solaceon_ruins_room_6_northwest_dead_end`) | Land | 24.6 | 20 | 30 | |
| 72 | Solaceon Ruins Room 6 Southeast Dead End (`solaceon_ruins_room_6_southeast_dead_end`) | Land | 24.6 | 20 | 30 | |
| 73 | Solaceon Ruins Room 7 (`solaceon_ruins_room_7`) | Land | 24.6 | 20 | 30 | |
| 74 | Maniac Tunnel (`maniac_tunnel`) | Land | 24.7 | 23 | 26 | |
| 75 | Turnback Cave Pillar 2 Room 1 (`turnback_cave_pillar_2_room_1`) | Land | 26.4 | 25 | 28 | |
| 76 | Pastoria City (`pastoria_city`) | Surf | 26.5 | 25 | 30 | |
| 77 | Turnback Cave Pillar 2 Room 2 (`turnback_cave_pillar_2_room_2`) | Land | 26.7 | 25 | 28 | |
| 78 | Turnback Cave Pillar 2 Room 3 (`turnback_cave_pillar_2_room_3`) | Land | 26.7 | 25 | 28 | |
| 79 | Turnback Cave Pillar 2 Room 4 (`turnback_cave_pillar_2_room_4`) | Land | 26.7 | 25 | 28 | |
| 80 | Turnback Cave Pillar 2 Room 5 (`turnback_cave_pillar_2_room_5`) | Land | 26.7 | 25 | 28 | |
| 81 | Turnback Cave Pillar 2 Room 6 (`turnback_cave_pillar_2_room_6`) | Land | 26.7 | 25 | 28 | |
| 82 | Valor Lakefront (`valor_lakefront`) | Land | 26.8 | 25 | 28 | |
| 83 | Canalave City (`canalave_city`) | Surf | 27.0 | 25 | 30 | |
| 84 | Celestic Town (`celestic_town`) | Surf | 27.0 | 25 | 30 | |
| 85 | Eterna City (`eterna_city`) | Surf | 27.0 | 25 | 30 | |
| 86 | Iron Island (`iron_island`) | Surf | 27.0 | 25 | 30 | |
| 87 | Route 219 (`route_219`) | Surf | 27.0 | 25 | 30 | |
| 88 | Route 220 (`route_220`) | Surf | 27.0 | 25 | 30 | |
| 89 | Twinleaf Town (`twinleaf_town`) | Surf | 27.0 | 25 | 30 | |
| 90 | Great Marsh 5 (`great_marsh_5`) | Land | 27.2 | 26 | 29 | |
| 91 | Great Marsh 6 (`great_marsh_6`) | Land | 27.2 | 26 | 29 | |
| 92 | Great Marsh 3 (`great_marsh_3`) | Land | 28.2 | 27 | 30 | |
| 93 | Great Marsh 4 (`great_marsh_4`) | Land | 28.2 | 27 | 30 | |
| 94 | Route 210 North (`route_210_north`) | Land | 28.3 | 27 | 30 | |
| 95 | Route 211 East (`route_211_east`) | Land | 28.7 | 27 | 30 | |
| 96 | Great Marsh 1 (`great_marsh_1`) | Land | 29.2 | 28 | 31 | |
| 97 | Great Marsh 2 (`great_marsh_2`) | Land | 29.2 | 28 | 31 | |
| 98 | Fuego Ironworks Outside (`fuego_ironworks_outside`) | Land | 29.5 | 28 | 31 | |
| 99 | Route 221 (`route_221`) | Land | 29.5 | 28 | 31 | |
| 100 | Route 218 (`route_218`) | Land | 29.6 | 28 | 31 | |
| 101 | Iron Island B3F (`iron_island_b3f`) | Land | 31.2 | 5 | 35 | |
| 102 | Iron Island 1F (`iron_island_1f`) | Land | 31.4 | 30 | 33 | |
| 103 | Iron Island B1F Left Room (`iron_island_b1f_left_room`) | Land | 31.4 | 30 | 33 | |
| 104 | Iron Island B1F Right Room (`iron_island_b1f_right_room`) | Land | 31.4 | 30 | 33 | |
| 105 | Iron Island B2F Left Room (`iron_island_b2f_left_room`) | Land | 32.5 | 31 | 35 | |
| 106 | Iron Island B2F Right Room (`iron_island_b2f_right_room`) | Land | 32.5 | 31 | 35 | |
| 107 | Acuity Lakefront (`acuity_lakefront`) | Land | 33.5 | 32 | 35 | |
| 108 | Mt Coronet 1F North Room 2 (`mt_coronet_1f_north_room_2`) | Land | 33.5 | 32 | 35 | |
| 109 | Mt Coronet B1F (`mt_coronet_b1f`) | Land | 33.5 | 32 | 35 | |
| 110 | Route 217 (`route_217`) | Land | 33.5 | 32 | 35 | |
| 111 | Route 216 (`route_216`) | Land | 33.6 | 32 | 35 | |
| 112 | Turnback Cave Giratina Room (`turnback_cave_giratina_room`) | Land | 36.5 | 35 | 38 | |
| 113 | Turnback Cave Pillar 3 Room 1 (`turnback_cave_pillar_3_room_1`) | Land | 36.7 | 35 | 38 | |
| 114 | Turnback Cave Pillar 3 Room 2 (`turnback_cave_pillar_3_room_2`) | Land | 36.7 | 35 | 38 | |
| 115 | Turnback Cave Pillar 3 Room 3 (`turnback_cave_pillar_3_room_3`) | Land | 36.7 | 35 | 38 | |
| 116 | Turnback Cave Pillar 3 Room 4 (`turnback_cave_pillar_3_room_4`) | Land | 36.7 | 35 | 38 | |
| 117 | Turnback Cave Pillar 3 Room 5 (`turnback_cave_pillar_3_room_5`) | Land | 36.7 | 35 | 38 | |
| 118 | Turnback Cave Pillar 3 Room 6 (`turnback_cave_pillar_3_room_6`) | Land | 36.7 | 35 | 38 | |
| 119 | Turnback Cave Pillar Room (`turnback_cave_pillar_room`) | Land | 36.7 | 35 | 38 | |
| 120 | Sunyshore City (`sunyshore_city`) | Surf | 37.0 | 35 | 40 | |
| 121 | Mt Coronet 1F Tunnel Room (`mt_coronet_1f_tunnel_room`) | Land | 37.5 | 36 | 39 | |
| 122 | Mt Coronet 2F (`mt_coronet_2f`) | Land | 37.5 | 36 | 39 | |
| 123 | Mt Coronet 3F (`mt_coronet_3f`) | Land | 37.5 | 36 | 39 | |
| 124 | Mt Coronet 4F Rooms 1 And 2 (`mt_coronet_4f_rooms_1_and_2`) | Land | 37.5 | 36 | 39 | |
| 125 | Mt Coronet 4F Room 3 (`mt_coronet_4f_room_3`) | Land | 37.6 | 36 | 39 | |
| 126 | Mt Coronet 5F (`mt_coronet_5f`) | Land | 37.7 | 36 | 40 | |
| 127 | Mt Coronet 6F (`mt_coronet_6f`) | Land | 38.0 | 36 | 41 | |
| 128 | Pokemon League (`pokemon_league`) | Surf | 38.0 | 35 | 40 | |
| 129 | Route 223 (`route_223`) | Surf | 38.0 | 35 | 40 | |
| 130 | Mt Coronet Outside North (`mt_coronet_outside_north`) | Land | 38.4 | 36 | 40 | |
| 131 | Mt Coronet Outside South (`mt_coronet_outside_south`) | Land | 38.4 | 36 | 40 | |
| 132 | Sendoff Spring (`sendoff_spring`) | Land | 38.4 | 37 | 40 | |
| 133 | Lake Acuity (`lake_acuity`) | Land | 39.5 | 38 | 41 | |
| 134 | Route 222 (`route_222`) | Land | 39.5 | 38 | 41 | |
| 135 | Lake Valor (`lake_valor`) | Land | 39.7 | 38 | 41 | |
| 136 | Victory Road 1F (`victory_road_1f`) | Land | 41.5 | 40 | 43 | |
| 137 | Victory Road 2F (`victory_road_2f`) | Land | 42.4 | 41 | 44 | |
| 138 | Victory Road B1F (`victory_road_b1f`) | Land | 42.7 | 41 | 44 | |
| 139 | Resort Area (`resort_area`) | Surf | 43.0 | 40 | 45 | ✔ |
| 140 | Snowpoint Temple 1F (`snowpoint_temple_1f`) | Land | 48.3 | 47 | 50 | ✔ |
| 141 | Snowpoint Temple B1F (`snowpoint_temple_b1f`) | Land | 48.3 | 47 | 50 | ✔ |
| 142 | Route 230 (`route_230`) | Land | 48.4 | 47 | 50 | ✔ |
| 143 | Route 225 (`route_225`) | Land | 48.6 | 47 | 50 | ✔ |
| 144 | Route 226 (`route_226`) | Land | 48.6 | 47 | 50 | ✔ |
| 145 | Snowpoint Temple B2F (`snowpoint_temple_b2f`) | Land | 48.6 | 47 | 50 | ✔ |
| 146 | Snowpoint Temple B3F (`snowpoint_temple_b3f`) | Land | 48.6 | 47 | 50 | ✔ |
| 147 | Victory Road 1F Room 2 (`victory_road_1f_room_2`) | Land | 48.7 | 47 | 50 | ✔ |
| 148 | Victory Road 1F Room 3 (`victory_road_1f_room_3`) | Land | 48.7 | 47 | 50 | ✔ |
| 149 | Route 229 (`route_229`) | Land | 48.8 | 47 | 50 | ✔ |
| 150 | Victory Road 1F Room 1 (`victory_road_1f_room_1`) | Land | 48.8 | 47 | 50 | ✔ |
| 151 | Snowpoint Temple B4F (`snowpoint_temple_b4f`) | Land | 48.9 | 47 | 51 | ✔ |
| 152 | Snowpoint Temple B5F (`snowpoint_temple_b5f`) | Land | 48.9 | 47 | 51 | ✔ |
| 153 | Route 224 (`route_224`) | Land | 50.4 | 49 | 52 | ✔ |
| 154 | Route 228 (`route_228`) | Land | 50.6 | 49 | 52 | ✔ |
| 155 | Route 227 (`route_227`) | Land | 52.2 | 51 | 54 | ✔ |
| 156 | Stark Mountain Outside (`stark_mountain_outside`) | Land | 52.2 | 51 | 54 | ✔ |
| 157 | Stark Mountain Room 1 (`stark_mountain_room_1`) | Land | 52.4 | 51 | 54 | ✔ |
| 158 | Stark Mountain Room 2 (`stark_mountain_room_2`) | Land | 53.4 | 52 | 55 | ✔ |
