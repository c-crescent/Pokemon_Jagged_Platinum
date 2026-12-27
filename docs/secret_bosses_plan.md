# Secret bosses plan

**Status:** the line-up is decided. The user is drafting the teams. Nothing has been built.

Three optional fights at Lv100, for players who have beaten everything else.

## Decided

- **Three bosses, and all of them use Legendary Pokémon.** No other trainer does.
- **They unlock when Cynthia's rematch is beaten** (`FLAG_DEFEATED_TRAINER_CHAMPION_CYNTHIA_REMATCH`), which also removes the level cap.
  Whole teams are Lv100.
- **They appear in places whose old NPC is no longer needed.**
- **Boss 1:** Cynthia again, with her Black 2 and White 2 sprite.
- **Boss 2:** Dahlia, the Frontier Brain.
- **Boss 3:** Caitlin, with her Black 2 and White 2 battle and map sprites. In Platinum she owns the Battle Castle but "cannot battle", so
  Darach fights for her. Here she finally does.
- **The user drafts the teams.** Check them with `check.py`, and against the rules in [the trainer plan](trainer_difficulty_plan.md).

## Where they appear

Before the unlock, each house stays as it is. After it, the old NPC is gone and the boss is there instead.

| Boss | House | Why it's free |
|---|---|---|
| Cynthia | Survival Area, north house | The tutor moved to Snowpoint City and only says so |
| Dahlia | Pastoria City, east house | The Move Maniac's relearning is in the party menu now |
| Caitlin | Canalave City, east house | The Move Deleter isn't needed (decided), so he goes too |

## What a team can have

- Six Pokémon at Lv100, each with a species, form, held item and four moves.
- **Ability:** always the species' first one.
- **Nature:** give the one you want. It comes from the IV value, so a few may not be possible with high IVs.
- **IVs:** one value for all six stats. **EVs:** always 0.
- Held items work, but trainers never use items from a bag.
- Nothing that makes the player miss.

## What it takes

- **Battle sprites:** the Black 2 and White 2 pictures are 80×80 with 16 colours, like ours. Their animations can't be used, so they would be still
  pictures. The bottom 16 rows of each `single.png` are stored out of order and must be rearranged first.
- **Map sprites:** Dahlia's is already in the game. Cynthia can keep her Platinum one or use the newer one. Caitlin has a younger one, and needs the newer one added.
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
3. Caitlin.

For each: get the team from the user, build it, run `check.py`, then the user plays it. Cynthia's rematch should be played first, as the measure.

## Still open

- **The three teams.**
- **Reward** for beating all three: nothing yet. A Shiny Charm is one idea.
