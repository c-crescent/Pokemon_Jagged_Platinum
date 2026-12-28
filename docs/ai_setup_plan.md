# Entry hazards and Leech Seed: how the AI uses them

**Status:** built.

**Goal (decided):** trainers favour entry hazards (Spikes, Toxic Spikes, Stealth Rock) as a general rule, and use Leech Seed early.

## Before

The AI gives every move a score and picks the highest, at random between ties. An ordinary best attack scores 100, and one that surely
knocks the target out scores 130 or more.

| Move | Expert AI | Other trainers |
|---|---|---|
| Hazard | 101 half of the time, otherwise 100 | 100 |
| Leech Seed | 102 three times out of four if it also knows Protect, otherwise 100 | 100 |

So these moves mostly tied with the best attack, and whether they came out was close to a coin flip.

- **Already right, and kept:** no hazards when every layer is down or the player has one Pokémon left. No Leech Seed on Grass types,
  Magic Guard or a target that already has it. Expert AI also skips a move it would not live to use, and Leech Seed if it is about to faint.
- **Measured** with Dahlia's team against a normal party of three, three fights each: Tentacruel opened with Toxic Spikes in two, and
  Ludicolo with Leech Seed in all three.

## Who it affects

| | Trainers | Pokémon | With expert AI |
|---|---|---|---|
| Entry hazards | 172 | 197, of which 104 lead | 91 |
| Leech Seed | 47 | 57, of which 16 lead | 28 |

They include Roark, Byron, Wake, Candice, three of the Elite Four, Cynthia, Jupiter and Saturn. Battle Frontier trainers use the same
AI, so they change too.

## Rules

One scoring step for every trainer with an AI: `AIStrategy_ScoreSetup` in `src/battle/trainer_ai/ai_strategy.c`. It runs after all other
scoring and raises a move to a fixed score, so nothing is counted twice.

| Move | Score | When |
|---|---|---|
| Sure knockout | 130+ | Always first (decided) |
| Sleep move | 110 | Only if a hazard or Leech Seed is worth using next (decided) |
| Hazard, first layer | 108 | The trainer has another Pokémon left |
| Leech Seed | 105 | The target has more than half of its HP |
| Substitute | 104 | Expert AI, see below |
| Another layer of Spikes or Toxic Spikes | 102 | Half of the time, so that turns aren't wasted in a row |
| Best attack | 100–106 | 106 is a priority move that gets in before the user faints |

- **A Pokémon that is about to faint (decided):** it uses Leech Seed instead of a weak attack, one that takes less than half of the target's
  remaining HP. Only if it has teammates, because the seed then heals whoever comes in next. Only the expert AI can tell.
- **Hazards:** the expert AI doesn't lay one if it would faint before moving.
- **Leech Seed** isn't favoured against a Substitute or a known Liquid Ooze, on top of the cases above.
- **Substitute:** used if the opponent's strongest expected hit can't break it, the target is asleep, or the target is losing HP to Leech
  Seed or Toxic while the user has more than half of its HP. In any other case it gets 4 points less. Seven trainer Pokémon have it.
- **Choice items:** no preference, because the holder would be locked into the move.
- **Switching** is unchanged: a Pokémon in a bad matchup may still leave before it sets anything up.

## Effect on difficulty

- Fights with a hazard lead get longer, and switching costs the player more. The attacker also gives up a turn, so small teams get a
  little weaker on turn 1.
- Early trainers are the ones to watch: Youngster Darius (Lv14), Roark (Lv17) and the Lv17 grunts at the Valley Windworks.

## Testing

Tested in an emulator with a logging build that shows every move's score, against a normal party of three Lv100 Pokémon, two fights for
each case: hazard lead, sleep and hazard, Leech Seed, Substitute, a Pokémon about to faint with and without teammates, a sure
knockout, a Choice item, a trainer's last Pokémon, a trainer without the expert AI, and double battles.

Not tested: real trainer fights from start to end, their difficulty, and the Battle Frontier.
