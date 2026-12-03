# Changelog

All notable changes to Pokémon Jagged Platinum are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

This project is based on the [pret/pokeplatinum](https://github.com/pret/pokeplatinum)
decompilation (upstream commit `485c400f9`). Only changes made on top of upstream
are listed here.

## [0.2.0]

### Added
- The summary screen colors stats raised by the Pokémon's nature red and stats lowered by it blue.
- EVs and IVs are shown in Summary Screen
- Added the ability to use Vitamins & EV-reduction Berry in bulk. Vitamins no longer have a 100 EV Cap.
- Canalave Mart now sells every fossil: Helix Fossil, Dome Fossil, Old Amber, Root Fossil, Claw Fossil, Skull Fossil and Armor Fossil.
- Pokémon exclusive to Diamond / Pearl are now available in the wild:
  - Murkrow and Misdreavus: Eterna Forest (night) and Lost Tower.
  - Stunky: Routes 206, 214 and 221.
  - Glameow: Routes 218 and 222.
  - Trapinch: Route 228.
  - Clamperl: Route 221 (Super Rod).

### Updated

- Battle Style Option is now SET by default.
- Button Mode is now L=A by default.
- Text Speed is now Fast by default.
- The game now runs 2x faster. Most delays in battle are now removed.
- Both sides of a battle now appears simultaneously, reducing the delay before the player can take an action.
- Progression HMs no longer require a Pokemon knowing the move, just the respective badge & HM / TM in your bag.
- Nidorina and Nidoqueen can now breed normally.
- Learnsets are now fully normalised, non-Legendary / Mythical / Unown Pokemon now caps out their learnset at level 60.
- Evolutions should now learns the level-up moves their pre-evolutions learn unless it exceeds the 20 move limit.
- Honey Trees no longer fail to produce an encounter once slathered. Munchlax can now be encountered normally under any tree.
- Feebas is now a normal Old Rod encounter in Twinleaf Town. The special Feebas tile mechanic is removed.
- The Great Marsh no longer has a random daily encounter rotation; its encounters are fixed.
- The Trophy Garden no longer rotates its Pokémon daily; the former daily Pokémon are now in its regular encounter table.
- Swarm encounters were rolled into the regular encounter tables.

#### Moves
- All changed moves might have learnsets updates to accommodate.
- Implemented changes for a great number of moves. See README for more details.

### Removed

- Poké Radar has been removed, along with the Radar-only encounters.
- GBA cartridge (Dual-slot) encounters have been removed.

## [0.1.0]

### Added

- Added level caps based on various boss battles.
- In L=A Button Mode, L rapidly presses A and R rapidly presses B.
- Rare Candies can now be used in multiples at once (respecting level caps).
- Repels now have a reuse prompt.
- After entering the Hall of Fame, the player can encounter an infinite number of clones of the Pokémon in the lead slot in Sandgem Town Lab.
- The Pokédex has National Dex features from the start. Postgame content still unlocks when Prof. Oak upgrades your Pokédex.

### Updated

- All Land / Surfing / Rod encounter slots are normalised to scale down linearly to a minimum of 5%.
- The game now boots directly past the opening cutscene and the title screen, preserving the clear-save-data and soft-reset shortcuts.
- All text now prints 3x faster at every text speed setting (Slow, Medium, and Fast).
- Saving from the Start menu no longer asks for confirmation. The "saved the game" message no longer waits for the save jingle to finish.
- Writing the save to the cartridge is faster.
- Pokémon Center healing is faster and takes the same time regardless of party size.
- HM moves can be deleted normally.
- TMs are now reusable.
- Running is now the default once you have the Running Shoes. Hold **B** to walk instead.
- The new-game introduction is much shorter. You can now skip the first battle with the rival and decline going to Lake Verity.
- The catching tutorial on Route 202 is now optional, and Dawn/Lucas gives you 10 Poké Balls instead of 5.
- Reading the PC in Dawn/Lucas's room in Sandgem Town gives you 999 Rare Candies, and checking the trash can gives you 999 Master Balls.
- Fishing can no longer fail, but can still be cancelled.
- Simplified all evolution lines and replaced all trade evolutions; see [FEATURES.md](FEATURES.md) for details.
