# Balance pass: handoff

State as of 2026-12-08. Read this first, then `docs/balance_design.md` (rules and the decision for
every Pokémon). `docs/balance_pass.md` is the generated ranking.

## Where things stand

- **Branch:** `balance-pass`. The balance work is not on `main`.
- **Not pushed:** the commits from `fe2b284f5` onwards. Git has no GitHub credentials in the agent
  session, so the user pushes: `git push origin balance-pass`.
- **Not merged:** `main` has `e61c30330` (remove Gym Leader party size limits), which this branch lacks.
- **Build:** `make` succeeds. **Nothing has been tested in a battle or in game.**
- **Done:** 84 Pokémon changed. **Skipped by the user:** Ledian, Quagsire, Rotom, Skarmory,
  Gastrodon.
- **Next:** Exploud (the 470–489 group, lowest eBST first).

## How to work with the user

1. One Pokémon at a time (a natural pair together only if the user asks).
2. Gather its data, Renegade Platinum's changes and Platinum Kaizo's changes.
3. Say what it lacks, then give a short table of options with a recommendation.
4. **Edit nothing until the user clearly confirms** ("do B", "apply"). A tweak such as "make the stats
   higher" means revise the plan and ask again.
5. Apply, add a line to the decisions log, regenerate the report, run `make`.
6. Commit only when asked. "Next" means plan the next Pokémon.

The user's preferences so far:

- **No hidden traits.** Never key an effect to a species in code. Use stats, types, abilities and
  moves the player can see. Reworking a named ability is fine if its description is updated.
- **No level 1 only moves.** Give new moves real levels. Below the evolution level they never come up.
  To free one of the 20 learnset slots, drop the level 1 copy of a repeated move.
- Likes ideas from Megas and later forms, new type combinations, and niches for double battles (the
  user is adding more of them).
- Dislikes two Pokémon filling the same role (Fearow was reworked to differ from Dodrio).
- Check what the hack already changed before proposing (Chatter is already 200 power).
- Often picks something other than the recommendation, or trims it (Sharpedo got no stat buffs,
  Purugly got the plain Renegade stats). Offer a lighter option.
- Is open to new abilities, and may want them stronger than official (Toxic Boost is 2x).

## Remaining candidates

The cutoff is now an eBST of **490**: the user chose to go on through the 470–489 group (2026-12-14).

- **Below 470:** all done.
- **470 to 489 (9 left), lowest eBST first:**
  Exploud, Lopunny, Stantler, Grumpig, Hypno,
  Spiritomb, Dewgong, Octillery, Clefable.
- **Special cases, judged by hand:** Shedinja, Smeargle, Ditto, Wobbuffet.

## Open items

- **Thick Club:** the user will add a guaranteed way to get one. Marowak's stats assume it.
- **Weather setters:** Drought (Torkoal, Ninetales) and Drizzle (Politoed, Pelipper) are still only
  planned, not applied.
- **Sableye:** Magic Bounce or Magic Guard was left open.
- **CHANGELOG.md:** the balance changes have not been written up there.
- **Report limits:** eBST ignores typing, moves, Plus/Minus and held items, and overrates Luvdisc
  (Swift Swim on a wall). It reads only Wormadam's Plant form.

## Needs testing in battle

- **Color Change (now like Protean):** the type changes before the move; being hit does nothing;
  switching resets it. Also try Hidden Power, Sleep Talk, Snatch and Magic Coat.
- **Plus/Minus:** 2x SpA when paired in a double battle.
- **Normalize:** 1.5x power.
- **Flower Gift:** in sun, 1.5x Atk, SpA and SpD for Cherrim and its partner; check Solar Beam and
  Weather Ball damage and the Sunshine form change.
- **Tail Glow:** +3 SpA.
- **Defend Order:** +2 Def and +2 SpD with "sharply rose" for each; stops at +6. **Attack Order:** 110 power.
- **Toxic Boost:** 2x physical damage when poisoned or badly poisoned (try Toxic Orb), none otherwise;
  check the name and description on the summary screen and the in-battle party screen.
- **Light Ball:** doubles move power for Pikachu and Raichu, physical and special.
- **Stench:** 10% flinch on damaging moves; never stacks with a flinching move or King's Rock.
- **Refrigerate:** Return, Body Slam and Explosion hit as Ice moves (STAB, effectiveness, Yache Berry); Hidden Power and Weather Ball keep their own type.
- **Lightning Rod:** an Electric move on a Ground-type holder raises its Sp. Atk, with no "doesn't affect" message.
- **Extreme Speed:** priority +2, for every user.
- **Sturdy (now Gen 5+):** a full-HP Sturdy Pokémon survives a KO hit at 1 HP with "endured the hit!";
  Focus Sash is not used up if Sturdy triggers; Mold Breaker ignores it; it still blocks Fissure and Guillotine.
- **Retyped Pokémon:** check effectiveness and the summary screen, for example Mothim (Bug/Fire), Seviper (Poison/Dragon),
  Marowak (Ground/Ghost), Chimecho (Psychic/Steel), Noctowl (Psychic/Flying), Venomoth (Bug/Psychic) and Granbull (Normal/Fighting).

## Adding a new ability (as done for Toxic Boost)

- Append it to `generated/abilities.txt`, and add its text to `res/text/ability_names.json` and
  `ability_descriptions.json`.
- Do **not** add it to `ability_names_uppercase.json`: that bank only feeds Easy Chat, and a new
  entry would renumber every later chat word.
- Add the effect in `src/battle/`, check whether the trainer AI (`trainer_ai/script.s`) should know
  about it, and give it a value in `tools/balance/2_ability_adjust.py`.

## Tools

```
tools/balance/fetch_references.sh      # rebuilds docs/reference/ (git-ignored)
python3 tools/balance/1_extract.py && python3 tools/balance/2_ability_adjust.py && python3 tools/balance/3_report.py
make                                   # not bare ninja
                                       # after adding a constant, the AI script can assemble too early: run make again
```

- Renegade: `docs/reference/renegade_platinum/Pokemon_Changes.txt` (headed `NNN - Name`).
- Kaizo: `docs/reference/platinum_kaizo/*.tsv` for stats and abilities. Learnsets are only at
  `romhackguides.com/hacks/platinum-kaizo/pokemon/<name>/`.
- Pokémon data: `res/pokemon/<name>/data.json` (forms under `forms/<form>/data.json`).
- Several moves differ from vanilla (power, replaced moves), so read `res/moves/<move>/data.json`
  rather than relying on memory. There is no Fairy type.
