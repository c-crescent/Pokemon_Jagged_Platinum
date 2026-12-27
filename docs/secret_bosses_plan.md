# Secret bosses plan

**Status: draft.** The line-up is decided except for the third boss. Nothing has been built.

Three optional fights at Lv100, for players who have beaten everything else.

## Decided

- **Three bosses, and all of them use Legendary Pokémon.** No other trainer does.
- **They unlock when Cynthia's rematch is beaten** (`FLAG_DEFEATED_TRAINER_CHAMPION_CYNTHIA_REMATCH`), which also removes the level cap.
  Whole teams are Lv100.
- **They appear in places whose old NPC is no longer needed.**
- **Boss 1:** Cynthia again, with her Black 2 and White 2 sprite.
- **Boss 2:** Dahlia, the Frontier Brain.
- **Boss 3:** a woman with a sprite from Black 2 and White 2 or HeartGold and SoulSilver. Still to choose.
- Teams are proposed **one at a time**, with full sets, and follow the rules in [the trainer plan](trainer_difficulty_plan.md).

## Third boss

**Recommended: Caitlin.** In Platinum she owns the Battle Castle but "cannot battle", so Darach fights for her. Here she finally does. She is from
Sinnoh like the other two, her Black 2 and White 2 look matches Cynthia's, and Psychic types suit Legendaries.

| Other options | Theme | Battle sprite | Map sprite |
|---|---|---|---|
| Iris | Dragons, a Champion like Cynthia | Black 2 and White 2 | Black 2 and White 2 |
| Clair | Dragons | Black 2 and White 2 | HeartGold and SoulSilver |
| Sabrina | Psychic | Black 2 and White 2 | HeartGold and SoulSilver |
| Shauntal | Ghosts | Black 2 and White 2 | Black 2 and White 2 |

Elesa, Skyla, Misty, Erika and Whitney also have both sprites.

## Where they appear

Before the unlock, each house stays as it is. After it, the old NPC is gone and the boss is there instead.

| Boss | House | Why it's free |
|---|---|---|
| Cynthia | Survival Area, north house | The tutor moved to Snowpoint City and only says so |
| Dahlia | Pastoria City, east house | The Move Maniac's relearning is in the party menu now |
| Caitlin | Canalave City, east house | The Move Deleter is rarely needed, since HM moves can be replaced normally |

The Move Deleter is still the only way to forget a move without learning another. He could stay in the room beside Caitlin.

## Team ideas

Starting points, not checked sets. Two Legendaries each, so the rest of the team still shows who they are.

| Boss | Legendaries | Rest of the team | Kind of fight |
|---|---|---|---|
| Cynthia | Giratina, Dialga | Garchomp, Lucario, Milotic, Spiritomb | Strong all-rounders. The hardest of the three. |
| Dahlia | Zapdos, Jirachi | Blaziken, Togekiss, Ludicolo, Medicham | Luck and chaos: flinches, paralysis and rain |
| Caitlin | Mewtwo, Cresselia | Metagross, Gallade, Gardevoir, Bronzong | Trick Room and setup |

## What it takes

- **Battle sprites:** the Black 2 and White 2 pictures are 80×80 with 16 colours, like ours. Their animations can't be used, so they would be still
  pictures. The bottom 16 rows of each `single.png` are stored out of order and must be rearranged first.
- **Map sprites:** Dahlia's is already in the game. Cynthia can keep her Platinum one or use the newer one. Caitlin needs hers added.
- **Trainer classes:** new ones for Cynthia's second look and for Caitlin, each with a name, gender, prize money, intro and music. Dahlia's exists,
  but her prize money needs checking.
- **Trainer slots:** three. Dahlia has an unused one (`TRAINER_ARCADE_STAR_DAHLIA_DUMMY`) and the others can use `TRAINER_DUMMY_*` slots.
  Each has its own defeat flag already.
- **Refights:** a beaten boss is back when the player re-enters the house.
- **Hints:** one line from an NPC in each town after the unlock.
- **Credits:** name both decompilation projects in the README.

## Order of work

1. Dahlia: no new art, so she proves the unlock, the swap of NPCs and the refights.
2. Cynthia, with the first imported battle sprite.
3. The third boss.

For each: approve the team, build it, run `check.py`, then the user plays it. Cynthia's rematch should be played first, as the measure.

## Decisions needed

1. **Third boss:** Caitlin, or another?
2. **How many Legendaries each:** two (recommended), or more?
3. **Houses:** the three above? And should the Move Deleter stay?
4. **Reward** for beating all three: nothing yet. A Shiny Charm is one idea.
