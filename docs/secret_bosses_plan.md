# Secret bosses plan

**Status:** built. All three have the user's teams. Tested in an emulator from a start in each house, not yet in a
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

## Permanent effects

Each boss has one effect that starts with the battle and always comes back.

| Boss | Effect |
|---|---|
| Cynthia | Gravity |
| Dahlia | Rain |
| Caitlin | Trick Room |

- **The player can hold it off (decided).** After that it returns at the end of a turn:
  - **Rain:** another weather move replaces it for its usual 5 turns, or longer with the matching rock. Weather from an ability also lasts 5
    turns here, instead of the whole battle.
  - **Trick Room and Gravity:** using the same move turns it off for the rest of that turn and the next four. Using it again brings it
    back early.
- A line at the start says that the effect never stops for long.
- Bosses never turn off their own Trick Room, and use the move to bring it back early if they know it.
- **Any trainer can have one:** set `"permanent_effect"` in the trainer file to a name from `generated/permanent_effects.txt` (rain,
  sandstorm, sun, hail, Trick Room or Gravity). Leave it out for none.

## Rewards

Each boss gives a reward once, after the first win (decided).

| Boss | Reward |
|---|---|
| Cynthia | The Azure Flute, for Arceus. It used to come from the elder in Celestic Town for all 16 Plates. |
| Dahlia | A Phione Egg. She keeps it if the party is full, until there is room. |
| Caitlin | She senses Mew on Route 203, which starts the search for it. It used to start after the credits. |

- A save that beat Cynthia or Dahlia before the rewards were added gets them by talking to her again.
- A save that is already past the first step of the Mew search can go on without beating Caitlin.

## Cynthia's team

Drafted by the user, in this order. Darkrai leads, and the AI picks who comes next. Natures weren't part of the draft, so they are a
suggestion.

| Pokémon | Item | Moves | Nature | IVs |
|---|---|---|---|---|
| Darkrai | Focus Sash | Dark Void, Dark Pulse, Focus Blast, Thunder | Timid | 27 |
| Milotic | Leftovers | Recover, Toxic, Surf, Ice Beam | Bold | 29 |
| Shaymin (Sky) | Life Orb | Air Slash, Seed Flare, Earth Power, Leech Seed | Timid | 26 |
| Garchomp | Choice Scarf | Outrage, Earthquake, Fire Fang, Stone Edge | Adamant | 30 |
| Giratina (Origin) | Griseous Orb | Calm Mind, Dragon Pulse, Shadow Ball, Aura Sphere | Modest | 30 |
| Arceus | Lum Berry | Swords Dance, Extreme Speed, Shadow Claw, Earthquake | Adamant | 30 |

Since 0.12, Garchomp has Rough Skin and Milotic has Competitive, set with `second_ability`.

Her Gravity helps Dark Void, Focus Blast, Thunder, Toxic and Stone Edge land.

## Dahlia's team

Drafted by the user, in this order. Tentacruel leads. Natures are a suggestion again.

| Pokémon | Ability | Item | Moves | Nature | IVs |
|---|---|---|---|---|---|
| Tentacruel | Clear Body | Lum Berry | Toxic Spikes, Rapid Spin, Icy Wind, Hydro Pump | Timid | 30 |
| Kyogre | Drizzle | Choice Scarf | Water Spout, Surf, Ice Beam, Thunder | Timid | 27 |
| Palkia | Pressure | Choice Specs | Spacial Rend, Thunder, Surf, Draco Meteor | Timid | 28 |
| Kingdra | Swift Swim | Life Orb | Surf, Draco Meteor, Outrage, Waterfall | Rash | 30 |
| Ludicolo | Rain Dish | Leftovers | Leech Seed, Substitute, Protect, Surf | Bold | 28 |
| Scizor | Technician | Choice Band | U-turn, Bullet Punch, Superpower, Pursuit | Adamant | 25 |

- Ludicolo's Rain Dish is its second ability, set with `second_ability`. Other trainers' Ludicolo keep Swift Swim.
- Tentacruel opens with Toxic Spikes, and Ludicolo with Leech Seed and then Substitute. See [how the AI uses them](ai_setup_plan.md).
- Kyogre's Drizzle brings the rain back at once if the player has replaced it.

## Caitlin's team

Drafted by the user, in this order. Deoxys leads. The natures are a suggestion, and all lower Speed, so that her Pokémon move first in
Trick Room.

| Pokémon | Ability | Item | Moves | Nature | IVs |
|---|---|---|---|---|---|
| Deoxys (Defense) | Pressure | Leftovers | Spikes, Recover, Toxic, Taunt | Relaxed | 27 |
| Bronzong | Levitate | Occa Berry | Stealth Rock, Gyro Ball, Explosion, Earthquake | Brave | 29 |
| Groudon | Drought | Leftovers | Swords Dance, Fire Punch, Earthquake, Stone Edge | Brave | 30 |
| Cresselia | Levitate | Leftovers | Ice Beam, Moonlight, Toxic, Light Screen | Relaxed | 29 |
| Metagross | Clear Body | Shuca Berry | Meteor Mash, Explosion, Ice Punch, Earthquake | Brave | 29 |
| Mawile | Huge Power | Life Orb | Swords Dance, Iron Head, Sucker Punch, Brick Break | Brave | 28 |

## What a team can have

- Six Pokémon at Lv100, each with a species, form, held item and four moves.
- **Ability:** the second one with `"second_ability": true`, otherwise the first one of the species, or of the form if it has its own (Serene Grace for Sky Shaymin, Levitate for Origin Giratina).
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
