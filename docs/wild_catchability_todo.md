# Wild Catchability (Regular Pokémon): Done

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

## Status

All 212 Regular evolution lines are done. The last 35 (previously only catchable in the post-game) were placed on pre-post-game maps
in 0.3.0; see [wild_catchability_plan.md](wild_catchability_plan.md) for where each one went.

| Status | Lines |
|---|---|
| ✅ Catchable in the wild before post-game | 202 |
| ✅ Fossil bought at Canalave | 7 |
| ✅ Repeatable special encounter: Spiritomb, Rotom | 2 |
| ✅ Gift egg: Togepi from Cynthia | 1 |
| TODO | 0 |
