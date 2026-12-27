# Secret bosses plan

**Status: draft, waiting for approval.** Nothing has been built.

Goal: a last set of optional fights at Lv100, for players who have beaten everything else.

## Already decided

From [the trainer plan](trainer_difficulty_plan.md):

- Whole teams at Lv100. A boss the player can reach before beating Cynthia's rematch would have to be Lv95 or lower.
- Bosses are proposed **one at a time**, with full sets, for approval.
- Team Galactic fights are double battles.
- No moves, abilities or items that make the player miss. Outrage and Draco Meteor are allowed, sparingly.

## Proposed rules

1. **All bosses unlock when Cynthia's rematch is beaten** (`FLAG_DEFEATED_TRAINER_CHAMPION_CYNTHIA_REMATCH`). That also removes the level
   cap, so every boss can be Lv100 with no exceptions.
2. **Any order, except the last boss,** who appears once the others are beaten.
3. **Hints:** Prof. Oak in Eterna City already reminds the player about legendary sightings. After the rematch, he also hints at one unbeaten
   boss at a time. He only moves to Eterna City after upgrading the Pokédex, which needs all 210 Sinnoh Pokémon seen, so both his hints and
   his own fight need that too.
4. **Refights:** a beaten boss is back the next time the player enters the map. The first win is recorded for good.
5. **No legendaries** on their teams. No trainer uses one now, and Renegade Platinum's were left out for Flint, Lucian and Cynthia.
6. **Different kinds of fights.** Each boss tests something the others don't, so one team shouldn't beat them all.
7. **Same settings as Cynthia's rematch:** six Pokémon, IVs near 31, all three boss AI flags and Full Restores.

## Bosses

Team ideas are starting points, not checked sets.

| # | Boss | Where | What makes it different | Team idea | New art |
|---|---|---|---|---|---|
| 1 | Dawn or Lucas (whoever you didn't pick) | Sandgem Town lab | Balanced team with no obvious weakness. In the story they only fight beside you, so this is the first time you face them. | Clefable, Alakazam and the starter nobody else picked | None |
| 2 | Jasmine | Sunyshore City, where she already stands | Defensive: Steel types that wear you down | Steelix as ace, with Ampharos | Battle sprite |
| 3 | Cyrus | Spear Pillar | Double battle: fast, aggressive pairs | His six from the Distortion World, reworked for Lv100 | None |
| 4 | Palmer | Fight Area | Raw power: strong all-rounders that set up | Dragonite, Milotic and Rhyperior | None |
| 5 | Prof. Oak (last) | His house in Eterna City | The hardest: prepared for the most common answers | Kanto's three starters, Tauros and Gyarados | Battle sprite |

**Possible second group:** the other Frontier Brains, Thorton, Argenta, Dahlia and Darach. Their battle sprites, map sprites and victory
music are already in the game. Do these only if five bosses feel too few.

**Considered and left out:** Cheryl, Riley, Marley, Buck and Mira, who are already Lv90 fights at the Battleground; Cynthia, whose
rematch is meant to be her ultimate battle; and Red, who has no sprites in the game at all.

## Rewards

Master Balls and Rare Candies are worthless as rewards, because Dawn or Lucas's bedroom gives 999 of each.

- **Each boss:** prize money on every win. Palmer's class pays nothing today, so it needs a value.
- **Beating all five:** a **Shiny Charm**. It's on the [ideas list](qol_ideas.md) as a reward for completing the Pokédex, so this would move it.
  It needs a new Key Item and a change to the shiny odds (now 1 in 1024).

## What it takes

- **Trainer slots:** 10 for the first group: six for Dawn and Lucas (two characters, three starters) and one each for the others. There are 180
  unused `TRAINER_DUMMY_*` slots, each with its own defeat flag, so no save data changes. Palmer already has one of his own.
- **Scripts:** one appearance, battle and defeat script per boss, plus Oak's hints. Dawn or Lucas, Cyrus and Palmer have to be made
  to appear again, since the story hides them.
- **Art:** battle sprites for Jasmine and Prof. Oak, and a trainer class for each, with its name, gender, prize money and music.
- **Music:** Cyrus and Palmer have their own. The others would use Cynthia's champion theme or the normal trainer theme.

## Order of work

1. **Palmer**, first: he needs no new art and one team, so he proves the unlock, refight and victory steps.
2. Cyrus, then Dawn or Lucas.
3. Jasmine, then Prof. Oak, once their sprites are approved.
4. Oak's hints and the Shiny Charm.

For each boss: propose the team, get approval, set natures last, run `check.py`, then the user plays the fight.
Cynthia's rematch should be tested before the bosses are tuned, because they are meant to be harder than her.

## Decisions needed

1. **Line-up:** these five, or different ones?
2. **Legendaries:** none (recommended), or one each for some bosses?
3. **Difficulty:** harder than Cynthia's rematch (recommended), or about equal?
4. **Reward:** Shiny Charm for beating all five?
5. **New battle sprites** for Jasmine and Prof. Oak: make them, or replace the two with Frontier Brains?
