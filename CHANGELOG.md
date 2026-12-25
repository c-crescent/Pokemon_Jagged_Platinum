# Changelog

All notable changes to Pokémon Jagged Platinum are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

This project is based on the [pret/pokeplatinum](https://github.com/pret/pokeplatinum)
decompilation (last merged upstream commit `f3ce19970`). Only changes made on top of upstream
are listed here.

## [Unreleased]

## [0.9.0]

### Added

- Press Select in the field, once you have the Pokédex, to list the wild Pokémon on the current map. Left and Right switch between grass or cave, Surf, each rod and honey trees. A Poké Ball marks the ones you have caught. Those not available now are gray, with M, D or N for the time of day they appear.
- The party menu has a Relearn option that teaches a Pokémon level-up moves for free, once you've met your mother in Hearthome City's Contest Hall. A move learned this way keeps the share of PP the old one had left.
- Up to four Key Items can be registered to Y. With one, Y uses it right away. With more, Y opens a list that starts on the last one you used from it.
- Catching a wild Pokémon now gives the same Exp. and EVs as knocking it out, up to the level cap. The Great Marsh, Pal Park and the catching tutorial give none.

### Removed

- Poisoned Pokémon no longer lose HP while you walk. Poison still hurts them in battle, and still needs curing.

### Updated

- Poison-type moves are now super effective against Water types, in battle and in the Pokétch's Move Tester.
- Critical hits do 1.5x damage instead of 2x (2.25x instead of 3x with Sniper), and burn takes 1/16 of max HP per turn instead of 1/8 (1/32 instead of 1/16 with Heatproof).
- Critical hit chance is 1/24, then 1/8, 1/2 and always for each stage (was 1/16, 1/8, 1/4, 1/3 and 1/2). Trainers count a critical hit in their damage estimates when it is certain.
- 18 people around Sinnoh who used to make small talk now mention type changes: the 16 Pokémon with new types, Rotom's forms, and Poison beating Water.
- Trainers choose attacks better: they weigh damage, accuracy and cost, and when several moves are sure to knock you out they pick the most accurate.
- Expert trainers, including every boss, also look one turn ahead, switch out when stuck, pick better replacements for fainted Pokémon, and avoid hurting their partner in double battles.
- Fixed several trainer AI bugs, such as sending in the wrong replacement after a knockout and using Water moves on a known Dry Skin.
- Trainers after the sixth Badge use a wider range of strong attacks, such as Gunk Shot, Leaf Storm, Fire Blast and Overheat.
- Every Pokémon now starts at 100 friendship, hatched ones included, and all friendship gains are 1.5 times as large on average. Losses are unchanged. Pokémon you already have keep their current friendship.
- Icicle Crash has its own animation: icicles fall on the target and shatter, in place of Avalanche's snow and rocks.
- Snarl has its own animation: the user howls and dark, jagged sound waves hit both opponents, in place of Assurance's slapping hand.
- Merged the latest pret/pokeplatinum changes. Nothing in the game changes.

## [0.8.0]

### Removed

- Legendary Pokémon no longer roam Sinnoh. Mesprit, Cresselia, Articuno, Zapdos and Moltres now wait in one place each, and come back when you re-enter the area until you catch them.
- Fog no longer appears on any map (Route 210, Lost Tower, Mt. Coronet, Victory Road and Turnback Cave), so battles there no longer start with lowered accuracy. Wayward Cave is no longer dark.
- Defog and Flash can no longer be used from the party menu. HM05 and TM70 still teach them, and both still work in battle.

### Updated

- Regirock, Regice and Registeel can be caught after the credits without an event Regigigas, and bringing all three to Snowpoint Temple opens Regigigas. They are now level 60 (was 30) and Regigigas is level 70 (was 1).
- Darkrai can be caught after the credits and Prof. Oak's Pokédex upgrade, without the Member Card event. Waking the sick boy in Canalave City with the Lunar Wing opens the Harbor Inn, which leads to Newmoon Island. Darkrai is now level 68 (was 50).
- Shaymin can be caught after the credits and Prof. Oak's Pokédex upgrade, without the Oak's Letter event. Prof. Oak waits by the stone tablet on Route 224, and writing on it opens Seabreak Path to Flower Paradise.
- Arceus can be caught after the credits and Prof. Oak's Pokédex upgrade, without the Azure Flute event. The elder in Celestic Town gives the Azure Flute to players who have all 16 Plates in the Bag.
- Stark Mountain now hides one of each Plate: 15 new hidden items join the Flame Plate that was already there.
- Mesprit (level 50) and Cresselia (level 68, was 50) are battled where they stand, in Verity Cavern and on Fullmoon Island. Cresselia leaves the Lunar Wing behind after the first battle, caught or not.
- Articuno (Mt. Coronet's snowy slopes), Zapdos (the island behind the Valley Windworks) and Moltres (Victory Road 1F) appear at level 60 once Prof. Oak in Eterna City mentions them, and have new overworld sprites.
- Latias and Latios (level 68) wait on Fullmoon Island after the credits once you've caught Cresselia. Catching both brings Kyogre (level 70, on an island in the lake in Mt. Coronet B1F) and Groudon (level 70, in Stark Mountain's first room), and catching those two brings Rayquaza (level 70, below the waterfall at the Pokémon League). They come back when you re-enter the area until you catch them, and have new overworld sprites.
- Manaphy hatches from an Egg that Mr. Backlot offers in his office at the Pokémon Mansion, after Prof. Oak's Pokédex upgrade and the scene with his butler. Breeding Manaphy with Ditto gives Phione, as before.
- Raikou (level 60) waits on the Rock Climb ledge at the west end of Route 208 once you've told Prof. Rowan about the Distortion World. It comes back when you re-enter the route until you catch it.
- Entei (level 60) appears on the Rock Climb ledge at the top of Route 211 East once you have told Prof. Rowan about the Distortion World. It has a new overworld sprite and comes back until you catch it.
- Suicune can be caught at level 60 on Route 213, on the grassy ledge reached with Rock Climb, after you tell Prof. Rowan about the Distortion World. It comes back until you catch it, and has a new overworld sprite.
- Mewtwo can be caught at level 70 after the credits, in the far western room of Oreburgh Gate B1F. It comes back until you catch it, and has a new overworld sprite.
- Deoxys can be caught at level 70 after the credits, by touching either meteorite in the southeastern pit of Veilstone City. It comes back until you catch it, and has a new overworld sprite.
- Mew (level 60) can be caught on Route 201 after the credits. First find it disguised as a Shroomish on Route 203, a Buneary on Route 209 and a Torchic in Pastoria City, in that order.
- Celebi (level 60) appears when you touch the Moss Rock in Eterna Forest with the GS Ball, a new key item from the shrine in Celestic Town. The shrine only gives it after the credits.
- Jirachi (level 60) waits in the last room of the Solaceon Ruins after the credits.
- Mew, Celebi and Jirachi have new overworld sprites and can be battled again until you catch them.
- Lugia (Route 220) and Ho-Oh (top floor of the Lost Tower) can be caught at level 70 after the credits. Prof. Oak in Eterna City mentions Lugia once you have caught the three legendary birds, and Ho-Oh once you have caught Raikou, Entei and Suicune. Both have new overworld sprites and come back until you catch them.
- Rotom's Room in the Galactic Eterna Building is always open and its appliances always work, without the Secret Key event.
- Shiny odds are 1 in 1024, up from 1 in 8192. Poké Radar patches are also 8 times likelier to be shiny. On an existing save, about 1 in 1000 Pokémon you already have turn shiny.
- New Eggs of every species now hatch within 255 steps. Eggs you already have keep their old hatch time.
- NeverMeltIce now works like an evolution stone: use it on Eevee at any time of day to get Glaceon, instead of leveling up Eevee while it holds it by day. It still boosts Ice-type moves when held.
- Eevee now evolves into Umbreon with a Dusk Stone and Espeon with a Dawn Stone (they were the other way around).
- Dialogue across the game is about half as long: story scenes, townspeople, Gyms, trainers, the Battle Frontier, Contests and TV. Directions, puzzle clues and hints were kept.
- The rival is now a girl with a new look in battle, in the field and in the intro and credits. The suggested names are Blair, Skye, Juno and Darcy, and leaving the name blank gives Blair.
- Entering a building is about 25% faster and leaving one into a city about a third faster. Doors open faster, the screen fades out while you step in instead of after the door closes, and the old music fades out sooner on every map change.
- Choosing New Game when a save exists now asks Yes/No whether to replace it, instead of telling you to erase it with Up + SELECT + B. The old save is only erased the first time you save in the new game. The button combo still works.
- The two old women at the top of the Lost Tower give their items right away, without Defog.
- Dialogue and descriptions that mentioned using Defog or Flash outside of battle were reworded.

## [0.7.0]

### Added

- Gym Leaders can be rematched in their own Gyms once Charon is arrested, as well as at the Battleground. Beating all eight unlocks the League rematch.

### Updated

- Every trainer has a new team, with better movesets and held items: Gym Leaders, the Elite Four, Cynthia, the rival, Team Galactic, all regular trainers and every rematch. Every non-legendary Pokémon is used by at least one trainer.
- Level caps are higher to match: 17, 26, 33, 39, 44, 53, 56 and 62 for the eight Gyms, 72 for the League, 84 until Charon is arrested, 90 until all eight Gym Leader rematches are won and 95 for the League rematch. Beating Cynthia's rematch removes the cap.
- All Team Galactic fights are now double battles. If you have only one healthy Pokémon, you fight a single battle instead.
- You are healed between the fights with Mars and Jupiter at Stark Mountain.
- The rival rotates between three teams in the Survival Area, moving to the next each time you win.
- Trainers' Pokémon have full friendship, so Return has its full power. Those with Frustration have none.
- Trainers' Pokémon in alternate forms now use that form's stats.
- Growth now raises both Attack and Sp. Atk, by 2 stages each in sun.
- Rotom's forms have new types: Heat is Electric/Fire, Wash Electric/Water, Frost Electric/Ice, Fan Electric/Flying and Mow Electric/Grass.
- Many Pokémon have their two Abilities in a different order, so that trainers get the better one. The Swinub line can now have Thick Fat and Glaceon can have Ice Body.

## [0.6.0]

### Added

- Press Y in the battle fight menu to show each move's category, base power and accuracy in place of its type and PP. Values are not adjusted for Abilities, items, weather or stat changes.
- Press Y on the battle action menu to throw the last Poké Ball you used at a wild Pokémon, without opening the Bag. It follows the same rules as the Bag (two wild Pokémon, a hidden or Substituted target and a full PC all block it) and shows the reason.
- The start menu shows the current level cap. On the summary screen, a Pokémon at the cap reads CAP in place of the Exp. to its next level.
- Every PC has an option to move the clock ahead to a chosen day and time of day.
- Marts in Oreburgh City, Solaceon Town, Pastoria City, Celestic Town, Snowpoint City and the Pokémon League now sell the 45 held items that no mart sold, such as the Lucky Egg, Amulet Coin, Everstone and Power items, for ₽1000 each.

### Removed

- Changing the DS clock no longer pauses daily events for a day.

### Updated

- The Day Care now has an Egg ready on the next step whenever the two Pokémon in it are compatible and no Egg is already waiting.
- The rival can be battled in the Survival Area every day, instead of only at weekends.
- Fixed the descriptions of Double Slap, Fury Swipes, Rapid Spin, Knock Off and Extreme Speed to match what they do.

## [0.5.0]

### Added

- New Ability, Toxic Boost: doubles Attack while poisoned. Zangoose has it.
- New Ability, Refrigerate: turns Normal-type moves into Ice and makes them stronger. Snorunt and Glalie can have it.

### Updated

- About 95 fully evolved, non-legendary Pokémon that were underpowered were buffed or reworked, with better stats, Abilities and level-up moves. See [docs/balance_design.md](docs/balance_design.md) for details.
- 16 Pokémon have new types: Chimecho (Psychic/Steel), Delibird (Ice/Water), Farfetch'd (Fighting/Flying), Granbull (Normal/Fighting), Lopunny (Normal/Fighting), Marowak (Ground/Ghost), Masquerain (Bug/Water), Mawile (Steel/Dark), Mothim (Bug/Fire), Noctowl (Psychic/Flying), Persian (Normal/Dark), Primeape (Fighting/Ghost), Raichu (Electric/Psychic), Seviper (Poison/Dragon), Stantler (Normal/Psychic) and Venomoth (Bug/Psychic).
- Ninetales and Torkoal can have Drought, Politoed and Pelipper can have Drizzle, and Froslass and Jynx can have Snow Warning.
- Sturdy now also survives a knockout hit from full HP.
- Normalize now also makes moves 1.5 times as strong.
- Plus and Minus now double Sp. Atk instead of raising it by half.
- Flower Gift now boosts Sp. Atk.
- Stench may now make the target flinch.
- Lightning Rod's Sp. Atk boost now works for Ground types too.
- Attack Order has 110 power (was 90) and Octazooka 100 (was 65).
- Defend Order raises Defense and Sp. Def by 2 stages, and Tail Glow raises Sp. Atk by 3.
- Color Change now changes the user's type to match the move it uses, just before attacking.
- Light Ball now also works for Raichu.
- Extreme Speed now goes before other priority moves such as Quick Attack.

## [0.4.0]

### Updated

- 100 moves got later-generation power, PP and accuracy, then an accuracy pass. Most damaging moves under 110 BP now hit 100% of the time, and trapping moves are 90% accurate. Sleep, confusion, powder and one-hit KO moves keep their accuracy. See the README for the full table.

## [0.3.2]

### Removed

- Gym Leaders no longer limit how many Pokémon you can bring. You can challenge every Gym Leader with a full party.

## [0.3.1]

### Updated

- Wild encounters were redistributed so Pokémon are spread more evenly before the post-game. Swarms were not changed.
  - Lines that were found in only one place now appear in 2–3 places. Every catchable regular line, except the starters, the Trophy Garden-only lines and Unown, now has at least 5 encounter slots.
  - Fishing spots and surfing have more variety: fewer Magikarp, Psyduck and Barboach, more of the rarer Water lines, and sea Pokémon only in the sea.
  - Caves have fewer Zubat and Geodude and more cave-dwelling Pokémon, such as Sableye, Absol, Larvitar, Aron and Snorunt.
  - New Pokémon mostly replace one of the same type, keep the slot's level, and appear in the evolution stage that fits that level. No Pokémon lost its last location.

## [0.3.0]

### Updated

- Every regular (non-legendary, non-mythical) evolution line can now be caught in the wild before the post-game. 35 lines that used to appear only in post-game areas now each take one non-unique encounter slot on an earlier map. Weaker lines appear in lower-level areas, and each one mostly replaces a Pokémon of the same type. No Pokémon lost its last location on any map.
  - Rattata: Route 202 (grass/cave, Lv3)
  - Ledyba: Lake Verity / Lake Verity Low Water (grass/cave, Lv3)
  - Spinarak: Route 204 South (grass/cave, Lv4)
  - Slugma: Route 207 (grass/cave, Lv5)
  - Diglett: Oreburgh Mine B2F (grass/cave, Lv5)
  - Surskit: Route 204 North (Old Rod, Lv3–7)
  - Spearow: Route 205 North (grass/cave, Lv13)
  - Makuhita: Route 211 West (grass/cave, Lv14)
  - Mankey: Route 206 (grass/cave, Lv17)
  - Pidgey: Route 209 (grass/cave, Lv19)
  - Shuppet: Route 209 Lost Tower 1F / Route 209 Lost Tower 2F (grass/cave, Lv17)
  - Spinda: Route 208 (grass/cave, Lv18)
  - Venonat: Route 210 South (grass/cave, Lv20)
  - Smoochum: Route 212 North (grass/cave, Lv24)
  - Bellsprout: Route 212 North (grass/cave, Lv22)
  - Numel: Route 214 (grass/cave, Lv23)
  - Trapinch: Route 214 (grass/cave, Lv23)
  - Corsola: Route 213 (grass/cave, Lv25)
  - Natu: Valor Lakefront (grass/cave, Lv27)
  - Illumise: Great Marsh 6 (grass/cave, Lv27)
  - Krabby: Great Marsh 3 (grass/cave, Lv28)
  - Volbeat: Great Marsh 4 (grass/cave, Lv29)
  - Pinsir: Route 210 North (grass/cave, Lv28)
  - Cacnea: Route 221 (grass/cave, Lv31)
  - Torkoal: Fuego Ironworks Outside (grass/cave, Lv28)
  - Seel: Route 218 (grass/cave, Lv30)
  - Spheal: Acuity Lakefront (grass/cave, Lv34)
  - Koffing: Mt Coronet 1F North Room 2 / Mt Coronet B1F (grass/cave, Lv34)
  - Oddish: Route 216 (grass/cave, Lv34)
  - Horsea: Sunyshore City (Super Rod, Lv30–40)
  - Beldum: Mt Coronet 1F Tunnel Room (grass/cave, Lv36)
  - Poliwag: Sendoff Spring (surfing, Lv20–40)
  - Relicanth: Route 222 (Super Rod, Lv30–40)
  - Skarmory: Lake Valor (grass/cave, Lv40)
  - Lapras: Victory Road B1F (surfing, Lv30–50)

## [0.2.8]

### Updated

- Enemy trainers no longer use items such as Potions and Full Restores in battle. Held items still work.

## [0.2.7]

### Added

- Press START in the bag to sort the current pocket. The first press sorts by name (A to Z), the next by type (item number order), and further presses alternate. Works in the Items, Medicine, Poké Balls, Battle Items, Key Items and Mail pockets. Berries and TMs & HMs are already kept sorted.

## [0.2.6]

### Updated

- Hidden Power now always has 70 power. Its type still depends on the Pokémon's IVs.
- Hidden Power's real type is now shown on the summary screen, the in-battle summary, the move-learning screens and the fight menu buttons. Its power shows as 70 instead of "---".

## [0.2.5]

### Updated

- Move tutors are now free. They no longer ask for or take Shards, and their dialogue was rewritten to match. The move list signs in their houses no longer show Shard costs.
- The Route 212 tutor now also teaches the moves the Snowpoint City tutor used to teach (Snore, Spite, Helping Hand, Synthesis, Magnet Rise, Last Resort, Swift, Uproar), for 21 moves in total.
- The Snowpoint City tutor now teaches the 17 moves the Survival Area tutor used to teach (Superpower, Outrage, Earth Power, Iron Head, Aqua Tail, Heat Wave and more).
- The Survival Area tutor no longer teaches moves. He now points you to Snowpoint City.
- Red, Blue, Yellow and Green Shards now sell for 500 each.

## [0.2.4]

### Updated

- The Move Maniac in Pastoria City now reminds Pokémon of moves for free. He no longer asks for or takes a Heart Scale, and his dialogue and the nearby boy's dialogue were rewritten to match.
- Heart Scales now cost 50,000 and sell for 25,000.

## [0.2.3]

### Added

- New key item, the Pocket PC, received along with the Pokédex in Professor Rowan's lab. Using it from the bag or a registered button opens the Pokémon Storage System menu (Deposit, Withdraw, Move Pokémon, Move Items, Compare) from anywhere except the Mystery Zone and while a partner is following you. Saves past the Pokédex event don't receive it.

## [0.2.2]

### Updated

- Only Poké Balls, the Poké Doll and the Fluffy Tail can be used from the bag in battle. Healing, status, revive and PP items, berries and X items no longer appear in the battle bag. They still work outside battle, and held berries still activate on their own.

## [0.2.1]

### Updated

- Vitamins (HP Up, Protein, Iron, Calcium, Zinc, Carbos) now set the stat's EVs to the number currently shown on the Poketch Calculator instead of adding 10. Their descriptions and the "base stat rose!" message now say "modify" / "was modified!". The value is capped at 252 for the stat and 510 across all stats. The number is not saved, so it is 0 until the Calculator has been used since the game was started.
- Avalanche is now named Icicle Crash.
- Assurance is now Snarl: 55 BP, 95% accuracy, 15 PP, hits all adjacent opponents and lowers their Special Attack by 1 stage.
- Gym Leaders now limit how many Pokémon you can bring: Roark, Gardenia and Maylene allow 4; Crasher Wake, Fantina, Byron and Candice allow 5. They refuse the battle until you deposit the extra Pokémon.

## [0.2.0]

### Added
- The summary screen colors stats raised by the Pokémon's nature red and stats lowered by it blue.
- EVs and IVs are shown in Summary Screen
- Vitamins no longer have a 100 EV Cap.
- Floaroma Mart now sells the status-curing Berries: Cheri, Chesto, Pecha, Rawst, Aspear, Persim and Lum.
- The Eterna City Herb Shop now sells the 17 damage-reducing Berries: the 16 that weaken a super-effective hit (Occa, Passho, Wacan, Rindo, Yache, Chople, Kebia, Shuca, Coba, Payapa, Tanga, Charti, Kasib, Haban, Colbur and Babiri) and Chilan, which weakens a Normal-type hit.
- Hearthome Mart now sells the Berries that activate at low HP: Liechi, Ganlon, Salac, Petaya, Apicot, Lansat, Starf, Micle and Custap.
- Canalave Mart now sells every fossil: Helix Fossil, Dome Fossil, Old Amber, Root Fossil, Claw Fossil, Skull Fossil and Armor Fossil.
- Eterna City Mart now sells every evolution item: all nine evolution stones, King's Rock, Metal Coat, Dragon Scale, Up-Grade, Dubious Disc, Protector, Electirizer, Magmarizer, Reaper Cloth, DeepSeaTooth, DeepSeaScale and NeverMeltIce. Every evolution item now costs ₽2000.
- The Veilstone Department Store 2F counter that sold X items now sells held battle items: Leftovers, Life Orb, Choice items, Focus Sash, weather rocks and more.
- The Veilstone Department Store 1F left counter now sells all 17 type-boosting held items (Silk Scarf, Charcoal, Mystic Water, etc.). Its Poké Balls, Repels, Escape Rope, Poké Doll and Mail moved to the right counter, alongside the medicine.
- Veilstone Department Store B1F now also sells Jaboca, Rowap, Enigma and Leppa Berries.
- Sunyshore Mart now sells the Odd Keystone, so Spiritomb can be encountered more than once.
- Pokémon exclusive to Diamond / Pearl are now available in the wild:
  - Murkrow and Misdreavus: Eterna Forest (night) and Lost Tower.
  - Stunky: Routes 206, 214 and 221.
  - Glameow: Routes 218 and 222.
  - Trapinch: Route 228.
  - Clamperl: Route 221 (Super Rod).

### Updated

- Battle Style Option is now SET by default.
- Button Mode is now L=A by default.
- Text Speed is now Fast by default.
- The game now runs 2x faster. Most delays in battle are now removed.
- Both sides of a battle now appears simultaneously, reducing the delay before the player can take an action.
- Progression HMs no longer require a Pokemon knowing the move, just the respective badge & HM / TM in your bag.
- Nidorina and Nidoqueen can now breed normally.
- Learnsets are now fully normalised, non-Legendary / Mythical / Unown Pokemon now caps out their learnset at level 60.
- Evolutions should now learns the level-up moves their pre-evolutions learn unless it exceeds the 20 move limit.
- Honey Trees no longer fail to produce an encounter once slathered. Munchlax can now be encountered normally under any tree.
- Feebas is now a normal Old Rod encounter in Twinleaf Town. The special Feebas tile mechanic is removed.
- The Great Marsh no longer has a random daily encounter rotation; its encounters are fixed.
- The Trophy Garden no longer rotates its Pokémon daily; the former daily Pokémon are now in its regular encounter table.
- Swarm encounters were rolled into the regular encounter tables.
- Turtwig, Chimchar and Piplup can now be encountered at Lake Verity (Lv5), replacing Bidoof, Solrock and Lunatone in its rarest grass slots.
- Charmander, Torchic and Cyndaquil can now be encountered in Oreburgh Mine B2F (Lv5), replacing Zubat, Geodude and Zubat in its rarest slots.
- Squirtle, Totodile and Mudkip can now be fished with the Old Rod on Route 218 (Lv5), replacing Magikarp in its rarest slots.
- Old Rod slot rates changed from 40/20/25/5/10% to 50/35/5/5/5%.
- Bulbasaur, Chikorita and Treecko can now be encountered on Route 207 (Lv5), replacing Geodude, Phanpy and Stantler in its rarest slots.
- Stantler moved to Route 203 (Lv5, replacing a Shinx slot) and Phanpy moved to Oreburgh Mine B1F (Lv8, replacing a Geodude slot).
- Riolu can now be encountered on Iron Island B3F (Lv5, rare).
- Drifloon now appears at night outside the Valley Windworks.
- Using the Odd Keystone on the Hallowed Tower (Route 209) now starts the Spiritomb encounter right away. Talking to 32 people in the Underground is no longer required.
- After the first Hall of Fame entry, the Old Chateau TV can be thumped for a Rotom as many times as you like (still at night only).

#### Moves
- All changed moves might have learnsets updates to accommodate.
- Implemented changes for a great number of moves. See README for more details.

### Removed

- Poké Radar has been removed, along with the Radar-only encounters.
- GBA cartridge (Dual-slot) encounters have been removed.

## [0.1.0]

### Added

- Added level caps based on various boss battles.
- In L=A Button Mode, L rapidly presses A and R rapidly presses B.
- Rare Candies can now be used in multiples at once (respecting level caps).
- Repels now have a reuse prompt.
- After entering the Hall of Fame, the player can encounter an infinite number of clones of the Pokémon in the lead slot in Sandgem Town Lab.
- The Pokédex has National Dex features from the start. Postgame content still unlocks when Prof. Oak upgrades your Pokédex.

### Updated

- All Land / Surfing / Rod encounter slots are normalised to scale down linearly to a minimum of 5%.
- The game now boots directly past the opening cutscene and the title screen, preserving the clear-save-data and soft-reset shortcuts.
- All text now prints 3x faster at every text speed setting (Slow, Medium, and Fast).
- Saving from the Start menu no longer asks for confirmation. The "saved the game" message no longer waits for the save jingle to finish.
- Writing the save to the cartridge is faster.
- Pokémon Center healing is faster and takes the same time regardless of party size.
- HM moves can be deleted normally.
- TMs are now reusable.
- Running is now the default once you have the Running Shoes. Hold **B** to walk instead.
- The new-game introduction is much shorter. You can now skip the first battle with the rival and decline going to Lake Verity.
- The catching tutorial on Route 202 is now optional, and Dawn/Lucas gives you 10 Poké Balls instead of 5.
- Reading the PC in Dawn/Lucas's room in Sandgem Town gives you 999 Rare Candies, and checking the trash can gives you 999 Master Balls.
- Fishing can no longer fail, but can still be cancelled.
- Simplified all evolution lines and replaced all trade evolutions; see [FEATURES.md](FEATURES.md) for details.
