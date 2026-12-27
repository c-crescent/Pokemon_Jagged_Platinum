# Secret bosses plan

**Status:** built, with **placeholder teams** until the user's own are in. Tested in an emulator from a start in each house, not yet in a
normal playthrough.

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

## How it's built

| Boss | Trainer file (`res/trainers/data/`) | Class | Intro and music |
|---|---|---|---|
| Cynthia | `cynthia_secret_boss.json` | `TRAINER_CLASS_CYNTHIA_BW2`, shown as "Champion" | Champion "VS" intro, with her Platinum portrait. Cynthia's battle theme and the trainer victory theme from Black 2 and White 2 |
| Dahlia | `dahlia_secret_boss.json` | `TRAINER_CLASS_ARCADE_STAR` | Frontier Brain |
| Caitlin | `caitlin_secret_boss.json` | `TRAINER_CLASS_CAITLIN_BW2`, shown as "Lady" | Frontier Brain intro. Elite Four battle and victory themes from Black 2 and White 2 |

- **Adding a team:** edit the trainer file and run `python3 tools/trainers/check.py <file name without .json>`. Nothing else needs to change.
- **Battle sprites:** still pictures from Black 2 and White 2, in `res/trainers/classes/`. Dahlia keeps her animated Platinum one.
- **Map sprites:** Cynthia and Caitlin use their Black 2 and White 2 ones.
- **Music:** the songs, instruments and samples are in `res/sound/` with `BW2` in their names. They bring their own samples, so the game's sound memory is 160 kB bigger than in Platinum (`SOUND_SYSTEM_HEAP_SIZE`). About 15 kB of main memory is left, and Cynthia's theme fits with 3 kB to spare, so a bigger song won't load without trimming. Samples that a song never plays are silent stubs.
- **Refights:** a beaten boss can be fought again once the player has left the house and come back.
- **Hints:** after the unlock, one NPC outside in each of the three towns, and the housemates in the Survival Area and Pastoria City.
- **Prize money:** 20,000 each before any bonus, the same rate as Cynthia. Dahlia's class used to pay nothing.

## Still open

- **The three teams.**
- **Reward** for beating all three: nothing yet. A Shiny Charm is one idea.
