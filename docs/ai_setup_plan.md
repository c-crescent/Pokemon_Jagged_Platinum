# Entry hazards and Leech Seed: AI plan

**Status:** planned, nothing changed yet. The open questions are at the end.

**Goal (decided):** trainers favour entry hazards (Spikes, Toxic Spikes, Stealth Rock) as a general rule, and use Leech Seed early.

## Today

The AI gives every move a score and picks the highest, at random between ties. An ordinary best attack scores 100, and one that surely
knocks the target out scores 130 or more.

| Move | Expert AI | Other trainers |
|---|---|---|
| Hazard | 101 half of the time, otherwise 100 | 100 |
| Leech Seed | 102 three times out of four if it also knows Protect, otherwise 100 | 100 |

So these moves mostly tie with the best attack, and whether they come out is close to a coin flip.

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
AI, so they would change too.

## Rules

One new scoring step in `src/battle/trainer_ai/ai_strategy.c`, for every trainer with an AI. No trainer file changes.

1. **First layer of a hazard: +8**, always. That beats any attack that isn't a sure knockout.
2. **Further layers of Spikes or Toxic Spikes: +2**, half of the time. Laying three layers in a row would waste too many turns.
3. **Leech Seed: +5**, always, if the target has more than half of its HP. It is used again on the next Pokémon the player sends in.
4. **Order when a Pokémon has several:** hazard, then Leech Seed, then attacks. Sleep moves: see question 2.
5. **No bonus when:**
   - it can knock the target out this turn
   - it is an expert and would faint before moving, or before Leech Seed pays off
   - it is the trainer's last Pokémon (hazards only)
   - it holds a Choice item, because it would be locked into the move
   - the target is behind a Substitute, or is known to have Liquid Ooze (Leech Seed only)

Switching stays as it is: a Pokémon in a bad matchup may still leave before it sets anything up.

## Effect on difficulty

- Fights with a hazard lead get longer, and switching costs the player more. The attacker also gives up a turn, so small teams get a
  little weaker on turn 1.
- Early trainers are the ones to watch: Youngster Darius (Lv14), Roark (Lv17) and the Lv17 grunts at the Valley Windworks.

## Testing

- **Measuring:** a logging build, with a normal party of three. Compare first moves before and after for a hazard lead, a Leech Seed user,
  a trainer without the expert AI and a double battle.
- **Exceptions:** a sure knockout, the player's last Pokémon, all layers down, and a target that already has Leech Seed.

## Open questions

1. **Sure knockouts:** should a Pokémon still take one instead of laying a hazard? Recommended: yes.
2. **Sleep moves:** about 30 of these Pokémon also know one, such as Cynthia's Roserade. Hazard first or sleep first? Recommended: sleep
   first, because the hazard then comes for free.
