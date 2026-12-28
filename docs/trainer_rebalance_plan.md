# 0.12: trainer rebalance plan

**Status:** built and tested in an emulator, not played through yet. It changed 202 trainer files.

Goal: trainers use the Abilities added in 0.11. Levels, level caps and most teams stay as they are.

## What we have to work with

- Trainers' Pokémon use Ability slot 1 unless the trainer file says `"second_ability": true`. Before 0.12, only Dahlia's Ludicolo had it.
- Turning it on doesn't change the Pokémon's nature or IVs, so a set stays the same apart from the Ability.
- Most of the new Abilities are in slot 2, so trainers barely used them.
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

Changed only from Lv30 up, and only where the set suits the second Ability. How many trainers' Pokémon have each one, bosses not counted:

| Ability | Used when | Pokémon |
|---|---|---|
| Competitive, Defiant | At least two attacks of the matching kind | 34 |
| Moxie | Three physical attacks, and no Intimidate lost unless it has Dragon Dance | 21 |
| Regenerator | Always | 17 |
| Sheer Force | At least two moves it makes stronger | 15 |
| Magic Guard | Alakazam and Kadabra | 12 |
| Magic Bounce | Always | 10 |
| Swift Swim | Rain teams | 7 |
| Adaptability | Lucario | 6 |
| Guts | Hariyama and others already holding a Flame Orb or Toxic Orb | 6 |
| Multiscale | Dragonite | 5 |
| Rough Skin | Garchomp | 5 |
| Storm Drain | Cradily and Lileep | 5 |

The rest are Speed Boost, Poison Touch, Prankster, Unaware, Imposter, Sand Force and Unburden, with 1 to 4 each.

**How many of them:** Gym trainers, Ace Trainers and Veterans have all of theirs (52). Other trainers have 110 of 172, so the same species can still
have either Ability. A trainer's rematches match the first fight.

## Step 3: a few teams built around the new Abilities

Some new Abilities need a team or set made for them, so these trainers changed. There are no new trainers.

| Ability | Trainers |
|---|---|
| Sand Rush | Sandslash: Jose, Moira's rematch |
| Sand Force | Keegan's Garchomp (replaces Dragonite), Moira's Gastrodon, Moira's Steelix in the rematch, Kyler's Steelix in the rematch |
| Telepathy | Roxy & Oli, rematches 3 and 4: Gardevoir next to a Magnezone with Discharge |
| Harvest | Lady Melissa, rematch 3: Exeggutor with a Sitrus Berry (replaces Jumpluff) |
| Contrary | Spinda with Superpower: Lee's rematch 4, Deshawn |
| Cursed Body | Froslass: Andrea's rematch 2, Anton |
| Infiltrator | Crobat: Abel, Marley at the Battleground |
| Sap Sipper | Stantler: Jeremy's rematch 3 |
| Unnerve | Tyranitar: Stefan. Masquerain: Mallory |
| Weak Armor | Kabutops: Glenn. Omastar: Conner |
| Analytic | Starmie: Jasmin |

Skipped, because they do almost nothing for a trainer: Light Metal, Overcoat, Rattled, Healer and Pickpocket (a trainer can't steal your item).

## Step 4: AI and tools

- **AI:** it already leaves in some cases when it is asleep with Natural Cure. Add the same kind of rule for Regenerator: switch out when hurt, if a
  teammate can come in safely. Bosses and other expert trainers only. It needs 2/3 HP or less, and happens half the time, so it can't be abused.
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

All in an emulator, on test builds:

- `check.py`: 729 trainers, 0 errors. Every trainer Pokémon in the built ROM (2,743) has the level, species and Ability its file says. 250 use their
  second Ability.
- **Messages:** viewed for Multiscale on both sides, Regenerator, Sheer Force and Solar Power for a foe, and Mold Breaker for the player's Pokémon.
  Multiscale stays silent when hurt, against Mold Breaker, behind a Substitute and against Seismic Toss. Regenerator stays silent at full HP.
- **New sets:** Poison Heal with a Toxic Orb and Protect, Guts with a Toxic Orb, Speed Boost, Solar Power in sun, and Magic Guard with a Life Orb.
- **AI:** Sheer Force, Technician, Adaptability, Solar Power and Sand Force all change which move it picks.
- **Regenerator switch:** a hurt Slowbro left when the chance roll allowed it, and stayed when healthy, when the roll failed, or without Regenerator.
- The battle checks from 0.11 were run again.
- Battle memory: about 10 KB is still free.
- How hard the fights feel can only be judged by playing.

## Decisions

1. The boss table as written.
2. Regular trainers broadly: all of the Gym trainers', Ace Trainers' and Veterans', about half of the rest.
3. The Regenerator switching rule: yes.
4. Cynthia's Garchomp and Milotic change in her secret boss fight too.
5. Fights that feel too easy or too hard can still change in this pass. The user hasn't named any yet.
