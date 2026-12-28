# 0.12: trainer rebalance plan

**Status:** draft, waiting for the user's decisions. Nothing is built.

Goal: trainers use the Abilities added in 0.11. Levels, level caps and most teams stay as they are.

## What we have to work with

- Trainers' Pokémon use Ability slot 1 unless the trainer file says `"second_ability": true`. Only Dahlia's Ludicolo has it now.
- Turning it on doesn't change the Pokémon's nature or IVs, so a set stays the same apart from the Ability.
- Most of the new Abilities are in slot 2, so trainers barely use them yet.
- Garchomp got worse for trainers in 0.11. Its slot 1 is Sand Force, and none of the 8 trainers with a Garchomp bring a sandstorm.

## Rules

1. Use slot 2 only where the set gains from it, not everywhere. Players shouldn't be able to guess every Ability.
2. Keep Intimidate in double battles, and the weather Abilities on teams built around them.
3. No Ability that makes the player miss (rule 10 of the [trainer rules](trainer_difficulty_plan.md)).
4. Nothing changes before Fantina, so the early game stays as it is.
5. Change a move or item only when the new Ability needs it.

## Step 1: bosses

| Boss | Pokémon | New Ability | Other change |
|---|---|---|---|
| Fantina | Sableye | Prankster | |
| Fantina, rematch | Banette | Prankster | Will-O-Wisp and Destiny Bond replace Gunk Shot and Shadow Sneak |
| Maylene | Blaziken | Speed Boost | |
| Maylene, rematch | Lucario | Adaptability | |
| Wake | Swampert | Swift Swim | |
| Wake, rematch | Quagsire | Unaware | |
| Wake, rematch | Gyarados | Moxie | |
| Roark, rematch | Cradily | Storm Drain | |
| Volkner, Fight Area | Ampharos | Mold Breaker | |
| Mars, from Lake Verity on | Purugly | Defiant | |
| Jupiter, from Spear Pillar on | Muk | Poison Touch | |
| Saturn, both fights | Tentacruel | Rain Dish | |
| Cyrus, all fights | Honchkrow | Moxie | |
| Aaron, rematch | Pinsir | Moxie | |
| Bertha, both fights | Gliscor | Poison Heal | Toxic Orb replaces Yache Berry, Protect replaces Roost |
| Bertha, first fight | Nidoking | Sheer Force | |
| Flint, all fights | Houndoom | Solar Power | |
| Flint, rematch | Flareon | Guts | Toxic Orb replaces Leftovers, Facade replaces Take Down, Quick Attack replaces Will-O-Wisp |
| Lucian, both fights | Alakazam | Magic Guard | |
| Lucian, both fights | Espeon | Magic Bounce | |
| Lucian, both fights | Slowbro | Regenerator | |
| Cynthia, all three fights | Garchomp | Rough Skin | |
| Cynthia, League fights | Lucario | Adaptability | |
| Cynthia, first and secret fights | Milotic | Competitive | |

**The rival:**

| Fight | Pokémon | New Ability | Other change |
|---|---|---|---|
| Pastoria on, every set with special attacks | Empoleon | Competitive | |
| Pokémon League, and Survival Area Team 1 | Staraptor | Reckless | |
| Survival Area Team 2 | Dragonite | Multiscale | |
| Survival Area Team 2 | Heracross | Moxie | |
| Survival Area Team 2 | Typhlosion | Flash Fire | |
| Survival Area Teams 2 and 3 | Feraligatr | Sheer Force | Life Orb replaces Yache Berry, Waterfall replaces Aqua Tail, Crunch replaces Superpower |
| Survival Area Team 3 | Nidoqueen | Sheer Force | Life Orb replaces Black Sludge |

**Left alone on purpose:**

- **Roark's first fight, Gardenia, Byron, Candice, Caitlin and Dahlia:** nothing in their second slots beats what they have.
- **Maylene's first Lucario:** Speed Boost Blaziken is already a big step up for the fourth Gym.
- **Aaron's Heracross:** it is built around Guts and a Flame Orb.
- **Cynthia's rematch Milotic:** it is built around Marvel Scale and a Flame Orb.
- **Raichu's Lightning Rod:** in double battles it would draw in its partner's Electric moves.

## Step 2: regular trainers

About 230 Pokémon on 200 teams have sets that suit their second Ability, counting only Lv30 and up. The main ones:

| Ability | Used when | About |
|---|---|---|
| Competitive, Defiant | At least two attacks of the matching kind | 57 |
| Moxie | Three physical attacks, and no Intimidate lost unless it has Dragon Dance | 32 |
| Regenerator | Always | 22 |
| Magic Guard | Alakazam and Kadabra | 20 |
| Sheer Force | At least two moves it makes stronger | 20 |
| Magic Bounce | Always | 19 |
| Multiscale | Dragonite | 10 |
| Swift Swim | Rain teams | 9 |
| Adaptability | Lucario | 7 |
| Rough Skin | Garchomp | 5 |

The rest are Speed Boost, Storm Drain, Poison Touch, Prankster, Unaware, Imposter, Contrary and Sand Force, with 2 to 6 each.

**How many of them:** Gym trainers, Ace Trainers and Veterans would get all of theirs. Other route trainers would get about half, so the
same species can still have either Ability.

## Step 3: a few teams built around the new Abilities

Some new Abilities need a team or set made for them. A few existing trainers would be adjusted, with no new trainers:

- **Sand Rush and Sand Force:** Route 228, which always has a sandstorm. Sandslash, Gastrodon and Steelix there switch, and Garchomp joins one team.
- **Telepathy:** Gardevoir or Medicham next to a partner with Earthquake or Discharge, in one or two double battles.
- **Harvest:** a sun team with Exeggutor or Tropius and a Sitrus Berry.
- **Contrary:** a late Spinda with Superpower.
- **Cursed Body, Infiltrator, Sap Sipper, Unnerve, Weak Armor and Analytic:** one or two trainers each.

Skipped, because they do almost nothing for a trainer: Light Metal, Overcoat, Rattled, Healer and Pickpocket (a trainer can't steal your item).

## Step 4: AI and tools

- **AI:** it already leaves in some cases when it is asleep with Natural Cure. Add the same kind of rule for Regenerator: switch out when hurt, if a
  teammate can come in safely. Bosses and other expert trainers only, and with a chance, so it can't be abused.
- **AI check:** test that it judges its own damage correctly with Sheer Force, Adaptability, Technician and Solar Power.
- **`check.py`:** its move strength warnings always assume slot 1. Make them follow the Ability in use, and warn about a sand, sun or rain Ability on a team without
  that weather.

## Step 5: messages for silent Abilities (decided)

Ten of the new Abilities show nothing when they work. These get a short message, for the player's Pokémon and the foe's:

| Ability | When | Message |
|---|---|---|
| Multiscale | It halves a hit | "X's Multiscale weakened the attack!" |
| Regenerator | The Pokémon comes back in after healing | "X restored HP using its Regenerator!" (the text already exists) |
| Sheer Force, Solar Power | The Pokémon enters, like Mold Breaker | "X has Sheer Force!" (the text already exists) |

- Solar Power isn't new, but Flint's Houndoom gets it in step 1.
- Regenerator heals when the Pokémon leaves, so the game has to remember it until the Pokémon returns. Nothing shows if it left at full HP or fainted.
- Multiscale shows once per move, even if the move hits several times.
- The other silent ones (Analytic, Sand Force, Sand Rush, Infiltrator, Light Metal, Overcoat and Contrary) stay silent, because every extra message slows battles down.
- Battle code has about 10 KB of memory left, so measure it again afterwards.

## Testing

- `check.py` with 0 errors, then every changed boss Pokémon's Ability read back from the built ROM.
- Emulator checks for the new sets that depend on timing: Poison Heal with Protect, Guts with a Toxic Orb, Speed Boost, and the Regenerator switch.
- Each new message viewed in the emulator, for both sides.
- How hard the fights feel can only be judged by playing.

## Decisions for the user

1. The boss table: any to change or drop?
2. Regular trainers: all of the strong ones and half of the rest, or bosses and Gym trainers only?
3. The Regenerator switching rule for the AI: yes or no?
4. The secret bosses' teams were written by the user. Is it fine to switch Cynthia's Garchomp and Milotic there too?
5. Any fights that already feel too easy or too hard? Those would be changed in the same pass.
