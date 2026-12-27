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
| 2 | Lake Verity Low Water (`lake_verity_low_water`) | Land | 3.3 | 2 | 5 | |
| 3 | Route 202 (`route_202`) | Land | 4.1 | 3 | 5 | |
| 4 | Route 204 South (`route_204_south`) | Land | 6.4 | 5 | 8 | |
| 5 | Ravaged Path (`ravaged_path`) | Land | 6.8 | 5 | 8 | |
| 6 | Route 203 (`route_203`) | Land | 6.9 | 6 | 9 | |
| 7 | Oreburgh Gate 1F (`oreburgh_gate_1f`) | Land | 7.1 | 6 | 9 | |
| 8 | Oreburgh Mine B1F (`oreburgh_mine_b1f`) | Land | 8.2 | 6 | 10 | |
| 9 | Oreburgh Mine B2F (`oreburgh_mine_b2f`) | Land | 8.6 | 7 | 11 | |
| 10 | Route 207 (`route_207`) | Land | 8.9 | 8 | 11 | |
| 11 | Oreburgh Gate B1F (`oreburgh_gate_b1f`) | Land | 9.1 | 7 | 11 | |
| 12 | Route 204 North (`route_204_north`) | Land | 12.4 | 11 | 14 | |
| 13 | Valley Windworks Outside (`valley_windworks_outside`) | Land | 13.2 | 12 | 15 | |
| 14 | Route 205 South (`route_205_south`) | Land | 13.4 | 12 | 15 | |
| 15 | Eterna Forest (`eterna_forest`) | Land | 14.7 | 13 | 17 | |
| 16 | Route 205 North (`route_205_north`) | Land | 16.2 | 15 | 18 | |
| 17 | Mt Coronet 1F North Room 1 (`mt_coronet_1f_north_room_1`) | Land | 16.5 | 15 | 18 | |
| 18 | Route 211 West (`route_211_west`) | Land | 17.5 | 16 | 19 | |
| 19 | Old Chateau (`old_chateau`) | Land | 20.8 | 19 | 22 | |
| 20 | Old Chateau Back East Room (`old_chateau_back_east_room`) | Land | 20.8 | 19 | 22 | |
| 21 | Old Chateau Back Middle East Room (`old_chateau_back_middle_east_room`) | Land | 20.8 | 19 | 22 | |
| 22 | Old Chateau Back Middle Room (`old_chateau_back_middle_room`) | Land | 20.8 | 19 | 22 | |
| 23 | Old Chateau Back Middle West Room (`old_chateau_back_middle_west_room`) | Land | 20.8 | 19 | 22 | |
| 24 | Old Chateau Back West Room (`old_chateau_back_west_room`) | Land | 20.8 | 19 | 22 | |
| 25 | Old Chateau Corridor (`old_chateau_corridor`) | Land | 20.8 | 19 | 22 | |
| 26 | Old Chateau Dining Area (`old_chateau_dining_area`) | Land | 20.8 | 19 | 22 | |
| 27 | Old Chateau Side Rooms (`old_chateau_side_rooms`) | Land | 20.8 | 19 | 22 | |
| 28 | Route 206 (`route_206`) | Land | 21.3 | 20 | 23 | |
| 29 | Wayward Cave 1F (`wayward_cave_1f`) | Land | 23.4 | 22 | 25 | |
| 30 | Mt Coronet 1F South (`mt_coronet_1f_south`) | Land | 23.5 | 22 | 25 | |
| 31 | Route 208 (`route_208`) | Land | 23.6 | 22 | 25 | |
| 32 | Wayward Cave B1F (`wayward_cave_b1f`) | Land | 23.8 | 22 | 25 | |
| 33 | Trophy Garden (`trophy_garden`) | Land | 24.5 | 23 | 26 | |
| 34 | Route 212 North (`route_212_north`) | Land | 24.7 | 23 | 26 | |
| 35 | Route 209 (`route_209`) | Land | 28.5 | 27 | 30 | |
| 36 | Solaceon Ruins Maniac Tunnel Room (`solaceon_ruins_maniac_tunnel_room`) | Land | 28.6 | 24 | 34 | |
| 37 | Solaceon Ruins Room 1 Northwest Dead End (`solaceon_ruins_room_1_northwest_dead_end`) | Land | 28.6 | 24 | 34 | |
| 38 | Solaceon Ruins Room 1 Southeast Dead End (`solaceon_ruins_room_1_southeast_dead_end`) | Land | 28.6 | 24 | 34 | |
| 39 | Solaceon Ruins Room 2 (`solaceon_ruins_room_2`) | Land | 28.6 | 24 | 34 | |
| 40 | Solaceon Ruins Room 2 Northeast Dead End (`solaceon_ruins_room_2_northeast_dead_end`) | Land | 28.6 | 24 | 34 | |
| 41 | Solaceon Ruins Room 2 Southeast Dead End (`solaceon_ruins_room_2_southeast_dead_end`) | Land | 28.6 | 24 | 34 | |
| 42 | Solaceon Ruins Room 3 (`solaceon_ruins_room_3`) | Land | 28.6 | 24 | 34 | |
| 43 | Solaceon Ruins Room 3 Northwest Dead End (`solaceon_ruins_room_3_northwest_dead_end`) | Land | 28.6 | 24 | 34 | |
| 44 | Solaceon Ruins Room 3 Southwest Dead End (`solaceon_ruins_room_3_southwest_dead_end`) | Land | 28.6 | 24 | 34 | |
| 45 | Solaceon Ruins Room 4 (`solaceon_ruins_room_4`) | Land | 28.6 | 24 | 34 | |
| 46 | Solaceon Ruins Room 4 Southeast Dead End (`solaceon_ruins_room_4_southeast_dead_end`) | Land | 28.6 | 24 | 34 | |
| 47 | Solaceon Ruins Room 5 (`solaceon_ruins_room_5`) | Land | 28.6 | 24 | 34 | |
| 48 | Solaceon Ruins Room 5 Southeast Deadend (`solaceon_ruins_room_5_southeast_deadend`) | Land | 28.6 | 24 | 34 | |
| 49 | Solaceon Ruins Room 5 Southwest Dead End (`solaceon_ruins_room_5_southwest_dead_end`) | Land | 28.6 | 24 | 34 | |
| 50 | Solaceon Ruins Room 6 (`solaceon_ruins_room_6`) | Land | 28.6 | 24 | 34 | |
| 51 | Solaceon Ruins Room 6 Northwest Dead End (`solaceon_ruins_room_6_northwest_dead_end`) | Land | 28.6 | 24 | 34 | |
| 52 | Solaceon Ruins Room 6 Southeast Dead End (`solaceon_ruins_room_6_southeast_dead_end`) | Land | 28.6 | 24 | 34 | |
| 53 | Solaceon Ruins Room 7 (`solaceon_ruins_room_7`) | Land | 28.6 | 24 | 34 | |
| 54 | Route 209 Lost Tower 1F (`route_209_lost_tower_1f`) | Land | 29.5 | 28 | 31 | |
| 55 | Route 209 Lost Tower 2F (`route_209_lost_tower_2f`) | Land | 29.5 | 28 | 31 | |
| 56 | Route 209 Lost Tower 3F (`route_209_lost_tower_3f`) | Land | 29.5 | 28 | 31 | |
| 57 | Route 209 Lost Tower 4F (`route_209_lost_tower_4f`) | Land | 29.5 | 28 | 31 | |
| 58 | Route 209 Lost Tower 5F (`route_209_lost_tower_5f`) | Land | 29.5 | 28 | 31 | |
| 59 | Route 210 South (`route_210_south`) | Land | 29.8 | 28 | 31 | |
| 60 | Route 215 (`route_215`) | Land | 30.6 | 29 | 32 | |
| 61 | Maniac Tunnel (`maniac_tunnel`) | Land | 33.7 | 32 | 35 | |
| 62 | Ruin Maniac Cave Long (`ruin_maniac_cave_long`) | Land | 33.7 | 32 | 35 | |
| 63 | Ruin Maniac Cave Short (`ruin_maniac_cave_short`) | Land | 33.7 | 32 | 35 | |
| 64 | Route 214 (`route_214`) | Land | 33.8 | 32 | 35 | |
| 65 | Route 213 (`route_213`) | Land | 34.6 | 33 | 36 | |
| 66 | Valor Lakefront (`valor_lakefront`) | Land | 34.8 | 33 | 36 | |
| 67 | Route 212 South (`route_212_south`) | Land | 35.4 | 34 | 37 | |
| 68 | Great Marsh 3 (`great_marsh_3`) | Land | 36.2 | 35 | 38 | |
| 69 | Great Marsh 4 (`great_marsh_4`) | Land | 36.2 | 35 | 38 | |
| 70 | Great Marsh 5 (`great_marsh_5`) | Land | 36.2 | 35 | 38 | |
| 71 | Great Marsh 6 (`great_marsh_6`) | Land | 36.2 | 35 | 38 | |
| 72 | Great Marsh 1 (`great_marsh_1`) | Land | 36.2 | 35 | 38 | |
| 73 | Great Marsh 2 (`great_marsh_2`) | Land | 36.2 | 35 | 38 | |
| 74 | Pastoria City (`pastoria_city`) | Surf | 39.0 | 38 | 40 | |
| 75 | Canalave City (`canalave_city`) | Surf | 39.1 | 38 | 40 | |
| 76 | Celestic Town (`celestic_town`) | Surf | 39.1 | 38 | 40 | |
| 77 | Eterna City (`eterna_city`) | Surf | 39.1 | 38 | 40 | |
| 78 | Iron Island (`iron_island`) | Surf | 39.1 | 38 | 40 | |
| 79 | Route 219 (`route_219`) | Surf | 39.1 | 38 | 40 | |
| 80 | Route 220 (`route_220`) | Surf | 39.1 | 38 | 40 | |
| 81 | Twinleaf Town (`twinleaf_town`) | Surf | 39.1 | 38 | 40 | |
| 82 | Route 210 North (`route_210_north`) | Land | 39.3 | 38 | 41 | |
| 83 | Route 211 East (`route_211_east`) | Land | 39.7 | 38 | 41 | |
| 84 | Fuego Ironworks Outside (`fuego_ironworks_outside`) | Land | 40.5 | 39 | 42 | |
| 85 | Route 218 (`route_218`) | Land | 40.6 | 39 | 42 | |
| 86 | Iron Island B3F (`iron_island_b3f`) | Land | 40.7 | 5 | 45 | |
| 87 | Route 221 (`route_221`) | Land | 42.5 | 41 | 44 | |
| 88 | Iron Island B2F Left Room (`iron_island_b2f_left_room`) | Land | 42.5 | 41 | 45 | |
| 89 | Iron Island B2F Right Room (`iron_island_b2f_right_room`) | Land | 42.5 | 41 | 45 | |
| 90 | Iron Island 1F (`iron_island_1f`) | Land | 43.4 | 42 | 45 | |
| 91 | Iron Island B1F Left Room (`iron_island_b1f_left_room`) | Land | 43.4 | 42 | 45 | |
| 92 | Iron Island B1F Right Room (`iron_island_b1f_right_room`) | Land | 43.4 | 42 | 45 | |
| 93 | Lake Verity (`lake_verity`) | Land | 46.3 | 45 | 48 | |
| 94 | Mt Coronet 1F North Room 2 (`mt_coronet_1f_north_room_2`) | Land | 46.5 | 45 | 48 | |
| 95 | Mt Coronet B1F (`mt_coronet_b1f`) | Land | 46.5 | 45 | 48 | |
| 96 | Route 216 (`route_216`) | Land | 46.6 | 45 | 48 | |
| 97 | Acuity Lakefront (`acuity_lakefront`) | Land | 47.5 | 46 | 49 | |
| 98 | Route 217 (`route_217`) | Land | 47.5 | 46 | 49 | |
| 99 | Mt Coronet 1F Tunnel Room (`mt_coronet_1f_tunnel_room`) | Land | 50.5 | 49 | 52 | |
| 100 | Mt Coronet 2F (`mt_coronet_2f`) | Land | 50.5 | 49 | 52 | |
| 101 | Mt Coronet 3F (`mt_coronet_3f`) | Land | 50.5 | 49 | 52 | |
| 102 | Mt Coronet 4F Rooms 1 And 2 (`mt_coronet_4f_rooms_1_and_2`) | Land | 50.5 | 49 | 52 | |
| 103 | Lake Acuity (`lake_acuity`) | Land | 50.5 | 49 | 52 | |
| 104 | Mt Coronet 4F Room 3 (`mt_coronet_4f_room_3`) | Land | 50.6 | 49 | 52 | |
| 105 | Lake Valor (`lake_valor`) | Land | 50.7 | 49 | 52 | |
| 106 | Mt Coronet 5F (`mt_coronet_5f`) | Land | 50.7 | 49 | 53 | |
| 107 | Mt Coronet 6F (`mt_coronet_6f`) | Land | 51.0 | 49 | 54 | |
| 108 | Sunyshore City (`sunyshore_city`) | Surf | 51.1 | 50 | 52 | |
| 109 | Mt Coronet Outside North (`mt_coronet_outside_north`) | Land | 51.4 | 49 | 53 | |
| 110 | Mt Coronet Outside South (`mt_coronet_outside_south`) | Land | 51.4 | 49 | 53 | |
| 111 | Route 222 (`route_222`) | Land | 53.5 | 52 | 55 | |
| 112 | Turnback Cave Entrance (`turnback_cave_entrance`) | Land | 53.7 | 52 | 55 | |
| 113 | Turnback Cave Pillar 1 Room 1 (`turnback_cave_pillar_1_room_1`) | Land | 53.7 | 52 | 55 | |
| 114 | Turnback Cave Pillar 1 Room 2 (`turnback_cave_pillar_1_room_2`) | Land | 53.7 | 52 | 55 | |
| 115 | Turnback Cave Pillar 1 Room 3 (`turnback_cave_pillar_1_room_3`) | Land | 53.7 | 52 | 55 | |
| 116 | Turnback Cave Pillar 1 Room 4 (`turnback_cave_pillar_1_room_4`) | Land | 53.7 | 52 | 55 | |
| 117 | Turnback Cave Pillar 1 Room 5 (`turnback_cave_pillar_1_room_5`) | Land | 53.7 | 52 | 55 | |
| 118 | Turnback Cave Pillar 1 Room 6 (`turnback_cave_pillar_1_room_6`) | Land | 53.7 | 52 | 55 | |
| 119 | Turnback Cave Pillar 2 Room 2 (`turnback_cave_pillar_2_room_2`) | Land | 53.7 | 52 | 55 | |
| 120 | Turnback Cave Pillar 2 Room 3 (`turnback_cave_pillar_2_room_3`) | Land | 53.7 | 52 | 55 | |
| 121 | Turnback Cave Pillar 2 Room 4 (`turnback_cave_pillar_2_room_4`) | Land | 53.7 | 52 | 55 | |
| 122 | Turnback Cave Pillar 2 Room 5 (`turnback_cave_pillar_2_room_5`) | Land | 53.7 | 52 | 55 | |
| 123 | Turnback Cave Pillar 2 Room 6 (`turnback_cave_pillar_2_room_6`) | Land | 53.7 | 52 | 55 | |
| 124 | Turnback Cave Pillar 3 Room 1 (`turnback_cave_pillar_3_room_1`) | Land | 53.7 | 52 | 55 | |
| 125 | Turnback Cave Pillar 3 Room 2 (`turnback_cave_pillar_3_room_2`) | Land | 53.7 | 52 | 55 | |
| 126 | Turnback Cave Pillar 3 Room 3 (`turnback_cave_pillar_3_room_3`) | Land | 53.7 | 52 | 55 | |
| 127 | Turnback Cave Pillar 3 Room 4 (`turnback_cave_pillar_3_room_4`) | Land | 53.7 | 52 | 55 | |
| 128 | Turnback Cave Pillar 3 Room 5 (`turnback_cave_pillar_3_room_5`) | Land | 53.7 | 52 | 55 | |
| 129 | Turnback Cave Pillar 3 Room 6 (`turnback_cave_pillar_3_room_6`) | Land | 53.7 | 52 | 55 | |
| 130 | Turnback Cave Pillar Room (`turnback_cave_pillar_room`) | Land | 53.7 | 52 | 55 | |
| 131 | Sendoff Spring (`sendoff_spring`) | Land | 54.4 | 53 | 56 | |
| 132 | Turnback Cave Giratina Room (`turnback_cave_giratina_room`) | Land | 54.5 | 53 | 56 | |
| 133 | Turnback Cave Pillar 2 Room 1 (`turnback_cave_pillar_2_room_1`) | Land | 54.5 | 53 | 56 | |
| 134 | Pokemon League (`pokemon_league`) | Surf | 60.4 | 59 | 61 | |
| 135 | Route 223 (`route_223`) | Surf | 60.4 | 59 | 61 | |
| 136 | Victory Road B1F (`victory_road_b1f`) | Land | 62.7 | 61 | 64 | |
| 137 | Victory Road 2F (`victory_road_2f`) | Land | 63.4 | 62 | 65 | |
| 138 | Victory Road 1F (`victory_road_1f`) | Land | 63.5 | 62 | 65 | |
| 139 | Victory Road 1F Room 2 (`victory_road_1f_room_2`) | Land | 70.7 | 69 | 72 | ✔ |
| 140 | Victory Road 1F Room 3 (`victory_road_1f_room_3`) | Land | 70.7 | 69 | 72 | ✔ |
| 141 | Victory Road 1F Room 1 (`victory_road_1f_room_1`) | Land | 70.8 | 69 | 72 | ✔ |
| 142 | Resort Area (`resort_area`) | Surf | 71.4 | 70 | 72 | ✔ |
| 143 | Snowpoint Temple B2F (`snowpoint_temple_b2f`) | Land | 71.6 | 70 | 73 | ✔ |
| 144 | Snowpoint Temple B3F (`snowpoint_temple_b3f`) | Land | 71.6 | 70 | 73 | ✔ |
| 145 | Snowpoint Temple B4F (`snowpoint_temple_b4f`) | Land | 71.9 | 70 | 74 | ✔ |
| 146 | Snowpoint Temple B5F (`snowpoint_temple_b5f`) | Land | 71.9 | 70 | 74 | ✔ |
| 147 | Snowpoint Temple 1F (`snowpoint_temple_1f`) | Land | 72.3 | 71 | 74 | ✔ |
| 148 | Snowpoint Temple B1F (`snowpoint_temple_b1f`) | Land | 72.3 | 71 | 74 | ✔ |
| 149 | Route 224 (`route_224`) | Land | 72.4 | 71 | 74 | ✔ |
| 150 | Route 225 (`route_225`) | Land | 72.6 | 71 | 74 | ✔ |
| 151 | Route 229 (`route_229`) | Land | 72.8 | 71 | 74 | ✔ |
| 152 | Route 230 (`route_230`) | Land | 73.4 | 72 | 75 | ✔ |
| 153 | Route 226 (`route_226`) | Land | 73.6 | 72 | 75 | ✔ |
| 154 | Route 228 (`route_228`) | Land | 73.6 | 72 | 75 | ✔ |
| 155 | Route 227 (`route_227`) | Land | 74.2 | 73 | 76 | ✔ |
| 156 | Stark Mountain Outside (`stark_mountain_outside`) | Land | 75.2 | 74 | 77 | ✔ |
| 157 | Stark Mountain Room 2 (`stark_mountain_room_2`) | Land | 75.4 | 74 | 77 | ✔ |
| 158 | Stark Mountain Room 1 (`stark_mountain_room_1`) | Land | 75.4 | 74 | 77 | ✔ |
