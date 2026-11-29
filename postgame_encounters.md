# Post-Game Wild Encounter Zones

Zones whose wild encounters cannot be reached until the player has **defeated the
Elite Four and entered the Hall of Fame for the first time**.

## How post-game access is gated

The game flags first-time completion with `FLAG_GAME_COMPLETED`, set in
`SystemFlag_SetGameCompleted()` (`src/system_flags.c:64`), which is called from
`ClearGame()` (`src/clear_game.c:205`) during the first Hall of Fame sequence.

Only two access points check this flag to physically block a region:

1. **Battle Zone ferry** — the sailor at the Snowpoint City port refuses to sail
   until the game is completed (`res/field/maps/snowpoint_city/scripts.s:183`,
   `GoToIfUnset FLAG_GAME_COMPLETED, SnowpointCity_ILookForwardToAGreatTrainer`).
   The ferry is the only route to the Battle Zone island, so every Battle Zone
   route and dungeon is post-game.
2. **Snowpoint Temple** — the temple guard blocks entry until the game is
   completed (`res/field/maps/snowpoint_city/scripts.s:47`). All of the temple's
   floors are post-game.

## Zones that are NOT post-game (checked, for completeness)

- **Spring Path / Sendoff Spring / Turnback Cave** — reached via the Distortion
  World, which is part of the required pre-Elite Four story. No
  `FLAG_GAME_COMPLETED` check exists on any of these maps.
- **Route 224** — reachable through Victory Road (`victory_road_1f_room_3`),
  which the player already traverses before the Elite Four. No completion gate.
- **Fight Area, Survival Area, Battle Frontier** — post-game only in the sense
  that they are on the Battle Zone island, but they contain **no wild
  encounter tables** (no `encounters.json`), so they are not listed below.

## Locked zones and their encounters

| Zone | Land | Surf | Old Rod | Good Rod | Super Rod | Swarm | Day | Night | Poker Radar |
|------|------|------|---------|----------|-----------|-------|-----|-------|-------------|
| Resort Area | — | Golduck, Psyduck | Magikarp | Magikarp | Magikarp | — | — | — | — |
| Route 225 | Machoke, Graveler, Fearow, Raticate, Spearow, Rattata | Golduck, Psyduck | Magikarp | Magikarp, Barboach | Gyarados, Whiscash | Makuhita | Fearow | Banette | Primeape, Mankey |
| Route 226 | Machoke, Graveler, Fearow, Wingull, Raticate, Rattata | Wingull, Pelipper, Tentacruel | Magikarp | Magikarp, Horsea | Gyarados, Seadra, Relicanth | Krabby | Fearow | Banette | Primeape, Mankey |
| Route 227 | Camerupt, Rhydon, Fearow, Graveler, Weezing, Skarmory, Numel, Rhyhorn | Poliwhirl, Poliwag | Magikarp | Magikarp, Barboach | Gyarados, Whiscash | Spinda | Fearow, Graveler | Golbat, Graveler | Torkoal |
| Route 228 | Dugtrio, Cacturne, Hippowdon, Rhydon, Diglett, Cacnea | Poliwhirl, Poliwag | Magikarp | Magikarp, Barboach, Whiscash | Gyarados, Whiscash | Beldum | Hippowdon, Rhydon | Cacturne | Rhydon, Hippowdon, Diglett, Cacnea |
| Route 229 | Roselia, Ledian, Volbeat, Illumise, Pidgey, Beautifly, Dustox | Surskit, Masquerain | Magikarp | Magikarp, Goldeen | Gyarados, Seaking | Pinsir | Pidgey | Ariados | Venomoth, Venonat |
| Route 230 | Pelipper, Floatzel, Bellsprout, Roselia, Gloom, Weepinbell, Wingull | Sealeo, Pelipper, Tentacruel | Magikarp | Magikarp, Remoraid | Gyarados, Wailmer, Octillery, Wailord | Corsola | Bellsprout | Oddish | Togepi |
| Stark Mountain (Outside) | Camerupt, Rhydon, Fearow, Graveler, Weezing, Skarmory, Numel, Rhyhorn | — | — | — | — | Camerupt, Rhydon | Fearow, Graveler | Golbat, Graveler | Torkoal |
| Stark Mountain Room 1 | Magcargo, Rhydon, Golbat, Graveler, Weezing, Slugma, Rhyhorn | — | — | — | — | Magcargo, Rhydon | Golbat, Graveler | Golbat, Graveler | Golbat, Weezing, Slugma, Rhyhorn |
| Stark Mountain Room 2 | Magcargo, Golbat, Graveler, Rhydon, Weezing, Slugma, Koffing | — | — | — | — | Magcargo | Golbat, Graveler | Golbat, Graveler | Rhydon, Weezing, Slugma, Koffing |
| Snowpoint Temple 1F | Golbat, Sneasel, Smoochum | — | — | — | — | Golbat | Golbat | Golbat | Golbat, Sneasel, Smoochum |
| Snowpoint Temple B1F | Golbat, Sneasel, Jynx | — | — | — | — | Golbat | Golbat | Golbat | Golbat, Sneasel, Jynx |
| Snowpoint Temple B2F | Golbat, Sneasel, Jynx | — | — | — | — | Golbat | Golbat | Golbat | Golbat, Sneasel, Jynx |
| Snowpoint Temple B3F | Golbat, Sneasel, Jynx | — | — | — | — | Golbat | Golbat | Golbat | Golbat, Sneasel, Jynx |
| Snowpoint Temple B4F | Golbat, Sneasel, Jynx | — | — | — | — | Golbat | Golbat | Golbat | Golbat, Sneasel, Jynx |
| Snowpoint Temple B5F | Golbat, Sneasel, Jynx | — | — | — | — | Golbat | Golbat | Golbat | Golbat, Sneasel, Jynx |

### Notes

- `Resort Area` has no land encounters (its land table is all `SPECIES_NONE`); its
  wild encounters come only from Surf and fishing.
- Snowpoint Temple's floors share nearly identical tables; the only difference is
  SMOOCHUM on 1F versus JYNX below.
- Stark Mountain Room 3 (Heatran) has no wild encounter table; Heatran is a static
  encounter, not a wild one, so it is not listed.
