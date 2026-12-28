# Ability patch: draft plan

**Status:** draft for version 0.11. Nothing is built. The open questions are at the end.

**Goal:** make a Pokémon's Ability matter more often. The [balance pass](balance_design.md) looked at the weakest Pokémon; this patch looks at
the Abilities themselves, and at the strong Pokémon that only have a plain one.

## Today

- 125 Abilities exist. Klutz, Forewarn and Honey Gather are on no fully evolved Pokémon.
- 111 fully evolved Pokémon, Legendaries included, have only one Ability. All the starters are among them.
- 19 fully evolved Pokémon have Pressure, more than any other Ability. It does nothing you notice in most fights.

## Rules

The balance pass rules still apply. The ones that matter most here:

- **Buffs only.** A Pokémon whose one Ability is already great (Gyarados, Gengar, Metagross) doesn't get a second, because half of the wild ones
  would then lose the good one.
- **Slot 1 is what trainers get.** Changing it makes every trainer with that Pokémon stronger, so the new Ability goes in slot 2 unless we
  want that.
- **The description says what it does.** No hidden effects.
- **You confirm each Pokémon** before it changes.

## Part 1: second Abilities that need no new code

The Ability is already in the game, so only the Pokémon changes. Examples, all to be confirmed:

| Pokémon | Now | Add |
|---|---|---|
| Venusaur | Overgrow | Chlorophyll |
| Charizard | Blaze | Solar Power |
| Blastoise | Torrent | Rain Dish |
| Typhlosion | Blaze | Flash Fire |
| Sceptile | Overgrow | Unburden |
| Blaziken | Blaze | Speed Boost |
| Infernape | Blaze | Iron Fist |
| Leafeon | Leaf Guard | Chlorophyll |
| Flareon | Flash Fire | Guts |
| Garchomp | Sand Veil | Rough Skin |

## Part 2: new Abilities from later games

Each one needs code, a description, and a check of whether the trainer AI should know about it.

| Ability | Effect | Could go to |
|---|---|---|
| Regenerator | Heals a third of its HP when it switches out | Slowbro, Slowking, Tangrowth |
| Sheer Force | Moves with an extra effect lose it and hit 30% harder | Feraligatr, Rampardos, Nidoking |
| Moxie | Attack rises after a knockout | Pinsir, Heracross, Honchkrow |
| Multiscale | Half damage at full HP | Dragonite, Lugia |
| Magic Bounce | Sends status moves back | Espeon, Xatu, Sableye |
| Competitive | Sp. Atk rises by 2 when a foe lowers a stat | Milotic |
| Defiant | Attack rises by 2 when a foe lowers a stat | Empoleon, Primeape |
| Sharpness | Cutting moves hit 50% harder | Gallade |

## Part 3: improve weak Abilities

This helps every Pokémon that has one, trainers' included.

| Ability | Now | Idea |
|---|---|---|
| Leaf Guard | No new status in sun | Also takes less damage in sun |
| Illuminate | More wild encounters | Its moves can't miss from lowered accuracy |
| Magma Armor | Can't be frozen | Also takes half damage from Water moves |
| Run Away | Always flees from wild Pokémon | Can also always switch out |
| Stall | Always moves last | Also hits harder when it moves last |
| Anticipation, Forewarn | Only a message | A small effect on entering battle |

## Order

1. Part 1, because it is quick and has little risk.
2. Part 2, two or three Abilities at a time, each tested in the emulator.
3. Part 3.

## Open questions

1. Which parts do you want in 0.11?
2. Which of the new Abilities do you want, and is any missing?
3. Should Legendary Pokémon change too? They were left out of the balance pass, and only the secret bosses use them.
4. Should there be an item that switches a Pokémon between its two Abilities, like the Ability Capsule? A second Ability is a random roll now.
