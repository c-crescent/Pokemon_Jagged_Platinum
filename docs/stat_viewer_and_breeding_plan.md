# 0.13: stat stage viewer and breeding items

**Status:** steps 1 and 2 are built and tested. Step 3 is waiting for playtest notes.

A small version: two saved ideas, and fixes for whatever playing 0.12 turns up.

## Step 1: stat stage viewer

A screen that shows how far each Pokémon's stats are raised or lowered.

![Mockup: the button, a single battle and a double battle](images/stat_viewer_mockup.png)

*A mockup drawn over real screenshots, with the game's font and frames. Left: the new button. Middle: single battle. Right: double battle.*

**Opening and closing**

- Press **X**, or tap the new **STATS** button between the two rows of Poké Balls. X does nothing special in battle today, and Y is taken.
- It works from the main battle menu and from the fight menu.
- X, B or CANCEL goes back to the menu it was opened from. Looking at it doesn't use a turn.

**Single battles**

- Two panels: the player's Pokémon on the left, the foe on the right.
- One row per stat: Attack, Defense, Sp. Atk, Sp. Def, Speed, Accuracy and Evasion.
- A red arrow up for each stage raised, a blue arrow down for each stage lowered, out of 6. Unchanged stats are grey.

**Double battles**

- Four panels, placed as on the target screen: foes on top, the player's side below.
- There is no room for arrows, so each stat gets a short name and a number, such as `Atk +2`.
- An empty or fainted slot has no panel.

**What it doesn't show**

- Only stages, which the game already announces when they change. Nothing about the foe's Ability, item or real stats.
- Boosts from Abilities and items, such as Guts or Choice Band, aren't stages, so they don't appear.

**Where it is off:** link battles, the Safari Zone, Pal Park and the catching tutorial.

**How it is built**

- A new battle menu beside the existing ones in `src/battle/battle_subscreen.c`, with the same button and frame graphics. The panels need new layouts, and the arrows
  and STATS button need new tiles.
- The touch screen's video memory is full. The STATS button uses 12 tiles that no other menu needs. The viewer borrows the tiles of the button press animations while it is
  open, and puts them back when it closes.
- It takes about 2.5 KB of main memory, which leaves about 7.6 KB free.

## Step 2: breeding items

| Item | Now | New |
|---|---|---|
| Everstone | Passes on the nature half the time, and only from the mother or Ditto | Always passes it on, from either parent. If both hold one, it is a coin flip |
| Destiny Knot | Nothing for breeding | The Egg gets 5 of the parents' 12 IVs instead of 3. It works on either parent |

- **A bug to fix on the way:** the game picks the 3 IVs carelessly and can pick the same stat twice, so an Egg gets about 2.5 different ones on average. With 5 picks it
  would only be about 3.3, so the picks must be made different. That also helps Eggs without a Destiny Knot.
- **Getting them:** no change needed. The Pastoria City mart sells the Everstone for 1000, and the Veilstone Department Store sells the Destiny Knot for 200.
- **Descriptions:** both items mention breeding in their text.
- The Shiny Charm already keeps the nature when it rerolls an Egg, so it works with the Everstone.

## Step 3: fixes from playing

Room for anything that feels off in 0.12: fights that are too easy or too hard, level caps, wild levels, or bugs. Empty until something is found.

## Testing

- **Viewer:** opened and closed from both menus with X, B, the STATS button and CANCEL. Checked in single, double and wild battles, with stats from -6 to +6 and a fainted
  partner. Afterwards the menus, press animations, target screen, move info and quick ball still worked, and a full turn played.
- **Eggs:** 300 for each of 8 item setups, 2,400 in all. An Everstone on either parent always passed on that parent's nature, and two split 161 to 139. A Destiny Knot always
  gave 5 parent IVs, and 3 without one.

## Decisions

1. The viewer looks as in the mockup.
2. Single battles use arrows, double battles use numbers.
3. No turn counter for weather, Trick Room and similar.
4. The breeding items work as in the table.
