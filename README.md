# Pokémon Jagged Platinum

This is a WIP ROM Hack based on the [Pokémon Platinum Disassembly](https://github.com/pret/pokeplatinum).

## Project Goals

- Enhance the game's experience with a variety of Quality of Life changes, mostly focused on speed during gameplay and reducing grind.
- Modernise the battle systems in certain places to reduce frustration while still keeping the gen 4 feel.
- Make it possible for the player to build a living dex in a single save file. Notably, all Pokémon except Legendary / sub-Legendary / Mythical will be available before the first Elite 4.
- Rebalance the game to highlight gen 4 Pokémon and give underpowered Pokémon more notable niches through availability and / or buffs, ultimately to give players more varied and unique tool set during the adventure.
- Increase the difficulty of the experience to make boss fights genuinely engaging and satisfying through the use of improved trainer AI, teambuilding, and movesets. The game is also built around hardmode (level caps, no items in battle, Set Mode)

## AI Disclaimer

A lot (about 80%) of the code in this project was written by Claude (Anthropic's AI model). All changes are directed, supervised, and tested manually by me.

## Highlights

- **Faster:** the game runs at 2x speed with 3x faster text, much shorter dialogue, and quicker saving, healing and doors.
- **Less grind:** reusable TMs, free move tutors and relearning, no HM moves needed in your party, a portable PC, and Eggs that hatch within 255 steps.
- **Living dex:** every Pokémon can be obtained in one save, with no trades or events. Shiny odds are 1 in 1024.
- **Rebalanced:** about 95 underpowered Pokémon buffed, 16 with new types, more than 140 moves changed, and modern critical hits, burn and paralysis.
- **Harder:** every trainer has a new team and smarter AI, with level caps and no healing or X items from the Bag in battle.

## Reference

- [Move changes](docs/features/moves.md)
- [Evolution changes](docs/features/evolutions.md)
- [Where to find Legendary and Mythical Pokémon](docs/features/legendaries.md)
- [Pokémon balance rules](docs/balance_design.md)
- [Building the ROM](INSTALL.md)

## Credits

- [pret/pokeplatinum](https://github.com/pret/pokeplatinum): the decompilation this hack is built on.
- [fuddlesworth/pokebw2](https://github.com/fuddlesworth/pokebw2): the Black 2 and White 2 sprites and battle music of Cynthia and Caitlin come from this decompilation.

## Changelog

Only changes made on top of [pret/pokeplatinum](https://github.com/pret/pokeplatinum) are listed. Versions follow [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

| Version | Summary |
|---|---|
| [Unreleased](docs/changelog/unreleased.md) | Changes since 0.13.0 |
| [0.13](docs/changelog/0.13.md) | Stat stage viewer in battle, better Everstone and Destiny Knot for breeding |
| [0.12](docs/changelog/0.12.md) | Trainers use the new Abilities, battle messages for four silent Abilities, bosses switch out to heal with Regenerator |
| [0.11](docs/changelog/0.11.md) | 26 new Abilities from Gen 5 and 6, a new Ability for most Pokémon, older Abilities and Magic Coat updated to Gen 5 rules |
| [0.10](docs/changelog/0.10.md) | Three secret bosses, Shiny Charm, higher wild levels, earlier Super Rod, hazards and Leech Seed used early |
| [0.9](docs/changelog/0.9.md) | Smarter trainer AI, modern battle numbers, move relearner, list of wild Pokémon on the map |
| [0.8](docs/changelog/0.8.md) | All Legendary and Mythical Pokémon, shorter dialogue, the new rival, no fog |
| [0.7](docs/changelog/0.7.md) | New teams for every trainer, higher level caps, Gym rematches |
| [0.6](docs/changelog/0.6.md) | Move info and quick Poké Ball throw in battle, daily Survival Area rival |
| [0.5](docs/changelog/0.5.md) | Balance pass: buffed Pokémon, new types and Abilities |
| [0.4](docs/changelog/0.4.md) | Modern move power and accuracy |
| [0.3](docs/changelog/0.3.md) | Every regular Pokémon catchable before the post-game |
| [0.2](docs/changelog/0.2.md) | 2x speed, first move changes, new shop stock, Pocket PC, free tutors, EVs and IVs shown |
| [0.1](docs/changelog/0.1.md) | Faster start, text and saving, level caps, simpler evolutions |
