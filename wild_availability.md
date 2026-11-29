# Wild-Obtainable First-Stage Pokémon

Every non-Legendary / non-Mythical evolution-line **first form**, bucketed by
whether its **wild encounter** (encounter tables only — no gifts, trades, statics,
or evolutions) is available before the post-game, only during the post-game, or not
at all.

## Definitions

- **Post-game** = after defeating the Elite Four and entering the Hall of Fame for
  the first time (`FLAG_GAME_COMPLETED`, set in `src/clear_game.c:205`). Only the
  Battle Zone island (Routes 225-230, Stark Mountain, Resort Area) and Snowpoint
  Temple are locked behind it — verified against the two gates that check the flag:
  the Snowpoint City ferry and the Snowpoint Temple guard.
- **Legendary / Mythical** = `EGG_GROUP_UNDISCOVERED`, cannot evolve, and is not
  Unown / an Egg (plus Manaphy and Phione, the Mythical exceptions). Excluded here.
- **First form** = a species that is not the target of any evolution. Baby Pokémon
  (Pichu, Budew, Munchlax, ...) are first forms of their lines.
- Counted wild sources: Land, Surf, Old/Good/Super Rod, Swarm, Day/Night, Poké Radar,
  Trophy Garden daily slots, Great Marsh binocular slots, Feebas elusive-rod tiles,
  and Honey Trees. Evolutions, gifts, starter/fossil/egg/trade, and static or
  scripted (non-table) battles are **not** counted.

## 1. Catchable before the post-game (137)

Nidoran♀, Nidoran♂, Zubat, Oddish, Paras, Meowth, Psyduck, Abra, Machop, Bellsprout, Tentacool, Geodude, Ponyta, Slowpoke, Magnemite, Farfetch'd, Doduo, Grimer, Shellder, Gastly, Onix, Drowzee, Voltorb, Exeggcute, Cubone, Lickitung, Rhyhorn, Tangela, Kangaskhan, Goldeen, Staryu, Scyther, Tauros, Magikarp, Lapras, Ditto, Eevee, Dratini, Sentret, Hoothoot, Chinchou, Pichu, Cleffa, Igglybuff, Natu, Mareep, Hoppip, Aipom, Sunkern, Yanma, Wooper, Girafarig, Dunsparce, Gligar, Snubbull, Qwilfish, Heracross, Sneasel, Swinub, Delibird, Houndour, Phanpy, Stantler, Smeargle, Tyrogue, Miltank, Larvitar, Poochyena, Zigzagoon, Wurmple, Wingull, Ralts, Shroomish, Slakoth, Nincada, Azurill, Nosepass, Skitty, Aron, Meditite, Electrike, Plusle, Minun, Gulpin, Carvanha, Wailmer, Spoink, Swablu, Barboach, Corphish, Baltoy, Feebas, Castform, Kecleon, Duskull, Tropius, Absol, Snorunt, Luvdisc, Bagon, Starly, Bidoof, Kricketot, Shinx, Budew, Burmy, Combee, Pachirisu, Buizel, Cherubi, Shellos, Buneary, Chingling, Bronzor, Bonsly, Mime Jr, Happiny, Chatot, Gible, Munchlax, Hippopotas, Skorupi, Croagunk, Carnivine, Finneon, Mantyke, Snover, Seel, Ledyba, Spinarak, Elekid, Magby, Taillow, Whismur, Shuppet, Wynaut, Spheal

## 2. First catchable only during the post-game (26)

No pre-postgame wild source exists; every wild table that lists them is on the
post-game island or in Snowpoint Temple.

Pidgey, Rattata, Spearow, Venonat, Diglett, Mankey, Poliwag, Krabby, Koffing, Horsea, Pinsir, Togepi, Slugma, Corsola, Skarmory, Smoochum, Surskit, Makuhita, Volbeat, Illumise, Numel, Torkoal, Spinda, Cacnea, Relicanth, Beldum

By zone:

| Zone | First forms found there |
|------|-------------------------|
| Route 225 | Rattata, Spearow, Mankey, Makuhita |
| Route 226 | Rattata, Mankey, Krabby, Horsea, Relicanth |
| Route 227 | Poliwag, Skarmory, Numel, Torkoal, Spinda |
| Route 228 | Diglett, Poliwag, Cacnea, Beldum |
| Route 229 | Pidgey, Venonat, Pinsir, Surskit, Volbeat, Illumise |
| Route 230 | Togepi, Corsola |
| Snowpoint Temple 1F | Smoochum |
| Stark Mountain (outside) | Skarmory, Numel, Torkoal |
| Stark Mountain Room 1 | Slugma |
| Stark Mountain Room 2 | Koffing, Slugma |

## 3. Obtainable only via dual-slot (GBA cartridge) encounters (17)

These appear in **no** cart-inserted encounter table. Their only wild source is the
Slot-2 dual-slot mechanic (a Ruby/Sapphire/Emerald/FireRed/LeafGreen cartridge in
Slot 2), which requires that hardware. With no GBA game inserted they cannot be
encountered in the wild at all.

Caterpie, Weedle, Ekans, Sandshrew, Vulpix, Growlithe, Pineco, Shuckle, Teddiursa, Lotad, Seedot, Sableye, Mawile, Zangoose, Seviper, Lunatone, Solrock

## 4. Not wild-obtainable at all (30)

No encounter table of any kind lists these as a wild species (including dual-slot),
and neither do their evolutions — so there is no evolution bearing to place them
alongside. They are obtainable only through gifts, starters, fossils, eggs, trades,
or static / scripted encounters.

Bulbasaur, Charmander, Squirtle, Porygon, Omanyte, Kabuto, Aerodactyl, Chikorita, Cyndaquil, Totodile, Murkrow, Misdreavus, Treecko, Torchic, Mudkip, Trapinch, Lileep, Anorith, Clamperl, Turtwig, Chimchar, Piplup, Cranidos, Shieldon, Drifloon, Glameow, Stunky, Spiritomb, Riolu, Rotom

> Ten species moved from this bucket into section 1: Seel, Ledyba, Spinarak, Elekid,
> Magby, Taillow, Whismur, Shuppet, Wynaut and Spheal. Each was placed in a land slot
> **alongside its wild evolution** (Dewgong, Ledian, Ariados, Electabuzz, Magmar,
> Swellow, Loudred, Banette, Wobbuffet, Sealeo), by replacing a duplicate slot so the
> displaced species still appears in that location.

---

### Counts

| Bucket | Count |
|--------|------:|
| Catchable before post-game | 137 |
| Post-game only | 26 |
| Dual-slot only (needs GBA cart) | 17 |
| Not wild at all | 30 |
| **Total first forms** | **210** |
