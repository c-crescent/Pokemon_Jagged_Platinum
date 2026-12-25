# Pokémon Jagged Platinum

This is a WIP ROM Hack based on the [Pokémon Platinum Disassembly](https://github.com/pret/pokeplatinum).

## Project Goals

- Ehance the game's experience with a variety of Quality of Life changes, mostly focused on speed during gameplay and reducing grind.
- Modernise the battle systems in certain places to reduce frustration while still keeping the gen 4 feel.
- Make it possible for the player to build a living dex in a single save file. Notably, all Pokémon except Legendary / sub-Legendary / Mythical will be available before the first Elite 4.
- Rebalance the game to highlight gen 4 Pokémon and give underpowered Pokémon more notable niches through availability and / or buffs, ultimately to give players more varied and unique tool set during the adventure.
- Increase the difficulty of the experience to make boss fights genuinely engaging and satisfying through the use of improved trainer AI, teambuilding, and movesets. The game is also built around hardmode (level caps, no items in battle, Set Mode)

## AI Disclaimer

A lot (about 80%) of the code in this project was written by Claude (Anthropic's AI model). All changes are directed, supervised, and tested manually by me.

# Features

## Quality of Life

- The game now boots directly past the opening cutscene and the title screen.
  - The clear-save-data shortcut (hold **B + Up + Select**) now works when held at
  boot, because the title screen that used to read it is no longer shown.
  - Soft reset (**L + R + Start + Select**) follows the same boot path and also
  skips the intro.
- Choosing New Game when you already have a save asks, with a simple Yes/No, whether to replace it. The old save is only erased the first time you save in the new game.
- All text now prints 3x faster at every text speed setting (Slow, Mid and Fast), including battle text and while A/B is held to speed text up.
- Saving from the Start menu no longer asks for confirmation. The "saved the game" message no longer waits for the save jingle to finish.
- Writing the save to the cartridge is faster: only the parts of the save that changed since the last save are rewritten, instead of the whole file. 
- Pokémon Center healing is faster and takes the same time regardless of party size.
- HM Moves can be deleted normally.
- TMs are now reuseable.
- Fog is gone from every map and Wayward Cave is no longer dark, so Defog and Flash are never needed to explore. Both moves can still be taught and used in battle, but they no longer appear in the party menu.
- Rotom's Room, where Rotom changes form, is always open on the first floor of the Galactic Eterna Building. No Secret Key or event is needed.
- Regirock, Regice, Registeel and Regigigas can be caught without an event. After the credits, catch the first three in their ruins, then bring them to Regigigas in Snowpoint Temple once Prof. Oak has upgraded your Pokédex.
- No legendary Pokémon roam. Mesprit and Cresselia are battled where you find them. Once Prof. Oak in Eterna City mentions the legendary birds, Articuno is on Mt. Coronet's snowy slopes, Zapdos on the island behind the Valley Windworks and Moltres in Victory Road 1F. They come back until you catch them.
- Latias, Latios, Kyogre, Groudon and Rayquaza can be caught after the credits. Catch Cresselia, then return to Fullmoon Island for Latias and Latios. Catch both for Kyogre (Mt. Coronet B1F, on the island in the lake) and Groudon (Stark Mountain, first room), then catch those two for Rayquaza (Pokémon League, below the waterfall).
- Raikou can be caught. After the Distortion World, talk to Prof. Rowan in Sandgem Town, then use Rock Climb at the west end of Route 208. It comes back until you catch it.
- Mewtwo can be caught. After the credits, it is in the far western room of Oreburgh Gate B1F, across the water and past the boulder, and it comes back until you catch it.
- Deoxys can be caught. After the credits, touch either meteorite in the southeastern pit of Veilstone City, and it comes back until you catch it.
- Suicune can be caught. After you tell Prof. Rowan about the Distortion World, it is on the Rock Climb ledge in the middle of Route 213, and it comes back until you catch it.
- Lugia and Ho-Oh can be caught after the credits. Tell Prof. Oak in Eterna City once you have caught Articuno, Zapdos and Moltres, and Lugia appears on the southern island of Route 220. Do the same with Raikou, Entei and Suicune, and Ho-Oh appears on the top floor of the Lost Tower. Both come back until you catch them.
- Darkrai can be caught without an event. After the credits and Prof. Oak's Pokédex upgrade, wake the sick boy in Canalave City with the Lunar Wing, then visit the Harbor Inn.
- Shaymin can be caught without an event. After the credits and Prof. Oak's Pokédex upgrade, meet Prof. Oak at the stone tablet on Route 224, then follow Seabreak Path to Flower Paradise.
- Arceus can be caught without an event. After the credits and Prof. Oak's Pokédex upgrade, bring all 16 Plates to the elder in Celestic Town for the Azure Flute, then play it as you enter the Spear Pillar. One of each Plate is also hidden in Stark Mountain, in case you missed or sold any.
- Manaphy can be obtained without an event. After Prof. Oak's Pokédex upgrade, listen to Mr. Backlot boast about his Trophy Garden at the Pokémon Mansion, and he offers you its Egg. Breed Manaphy with Ditto for Phione.
- Mew can be caught on Route 201 after the credits. Find it in disguise first: a Shroomish in the northwest corner of Route 203, a Buneary above the muddy slope on Route 209, then a Torchic across the water in Pastoria City.
- Celebi can be caught in Eterna Forest after the credits. Take the GS Ball from the shrine in Celestic Town, then touch the Moss Rock.
- Jirachi can be caught in the last room of the Solaceon Ruins after the credits.
- Entei can be caught on the Rock Climb ledge at the top of Route 211 East once you have told Prof. Rowan about the Distortion World. It comes back until you catch it.
- Running is now the default once you have the Running Shoes. Hold **B** to walk instead.
- The new-game introduction is much shorter. You can now skip the first battle with the rival and decline going to Lake Verity.
- The Pokédex has National Dex features from the start. Postgame content still unlocks when Prof. Oak upgrades your Pokédex.
- The catching tutorial on Route 202 is now optional, and Dawn/Lucas gives you 10 Poké Balls instead of 5.
- Reading the PC in Dawn/Lucas's room in Sandgem Town gives you 999 Rare Candies, and checking the trash can gives you 999 Master Balls.
- Fishing can no longer fail, but can still be cancelled.
- In L=A Button Mode, L turboes A and R turboes B.
- Rare Candies can now be used in multiples at once (respecting level caps).
- Catching a wild Pokémon gives the same Exp. and EVs as knocking it out (respecting level caps).
- Repels now have a reuse prompt.
- Poisoned Pokémon no longer lose HP while you walk.
- Press Select in the field to see which wild Pokémon are on the current map and which of them you have caught.
- Up to four Key Items can be registered. With more than one, **Y** opens a list that starts on the last one you used from it, so pressing **Y** twice uses it again.
- The party menu has a **Relearn** option for free level-up moves, once you've met your mother in Hearthome City's Contest Hall. A move learned this way keeps the share of PP the old one had left.
- Eggs hatch within 255 steps, whatever the species.
- The Day Care has a new Egg ready on the next step for any compatible pair.
- Press **Y** in the battle fight menu to see each move's category, base power and accuracy instead of its type and PP. Press it again to switch back.
- Press **Y** on the battle action menu (Fight, Bag, Pokémon, Run) to throw the last Poké Ball you used at a wild Pokémon, without opening the Bag.

## Balance
### Abilities
- Storm Drain and Lightning Rod now make the user immune to Water and Electric respectively, and raises the user's Special Attack by 1 stage when hit, like later gens.
### Mechanics
- Full paralysis chance is now 1 in 8 instead of 1 in 4, and now affects Magic Guard Pokemon
- Hail now boosts Ice types' Defence by 50%.
- Poison is now super effective against Water.
- Critical hits now do 1.5x damage instead of 2x (2.25x instead of 3x with Sniper).
- Critical hit chance now follows Gen 7 onwards: 1/24, then 1/8, 1/2 and always for each stage (was 1/16, 1/8, 1/4, 1/3 and 1/2).
- Burn now takes 1/16 of max HP per turn instead of 1/8. It still halves physical damage.
### Moves

- Acid
  - BP: 60(+20)
  - Now a viable mid game move.

- Aqua Tail
  - BP: 100(+10)
  - Now a viable alternative to Waterfall.
    
- Air Slash
  - BP: 80(+5)
  * Now more inline with other mid-late game moves.
 
- Arm Thrust
  - BP: 25(+10)
  - Normalised all 2-5 multihit moves to be viable.

- Astonish
  - BP: 35(+5)
  - Improve physical ghost moves.

- Barrage
  - BP: 30(+15)
  - Acc: 100(+15)
  - Class: Special
  - Now a viable normal coverage move for being an exclusive move.

- Bone Rush
  - Acc: 100(+20)
  - PP: 20(+10)

- Bug Buzz
  - BP: 95(+5)
  - Now a standard late game special Bug move.

- Bullet Seed
  - BP: 25(+15)
  - PP: 20(-10)

- Chatter
  - BP: 200(+140)
  - Chatot-specific buff.

- Comet Punch
  - BP: 25(+7)
  - Acc: 100(+15)
  - PP: 20(+5)

- Crab Hammer
  - BP: 120(+30)
  - Now a viable signature move.
    
- Defog
  - Now also clears hazards from the user's side.
  - Another viable hazard control move.

- Dizzy Punch
  - BP: 75(+5)
  - Eff%: 50(+30)
  - Normalise mid-tier Punch moves. Now maybe worth using.

- Double Slap
  - BP: 30(+15)
  - Acc: 100(+15)
  - PP: 30(+20)
  - Now a Double Kick clone.

- Dragon Rush
  - BP: 60(-40)
  - Acc: 100(+25)
  - PP: 25(+15)
  - Eff%: 30(+10)
  - Now an early-mid game physical Dragon equivalent of Bite.

- Drain Punch
  - BP: 75(+15)
  - Normalise mid-tier Punch moves.

- Earth Power
  - BP: 100(+10)
  - Now special equivalent of Earthquake.
  
- Fire Fang
  - BP: 70(+5)
  - Universal buffs to Fang moves.

- Fury Attack
  - BP: 25(+10)
  - Acc: 100(+15)

- Fury Swipes
  - BP: 15(-3)
  - Acc: 90(+10)
  - PP: 20(+5)
  - Now hits 3 times with increasing damage similar to Triple Kick.
  - Distinct from Fury Atttack, an early-mid game Normal move, caps at 90.

- Ice Fang
  - BP: 70(+5)
 
- Icicle Crash (formerly Avalanche)
  * BP: 85(+25)
  * Acc: 90(-10)
  * Priority: 0(+4)
  * Now has a 30% flinch chance and no other special effects.
  * Renamed from Avalanche: a stronger physical Ice move was needed, so it now plays the part of Icicle Crash.
 
- Icicle Spear
  - BP: 25(+15)
  - PP: 20(-10)

- Knock Off
  - BP: 65(+40)
  - PP: 10(-10)
  - Effect: Now also does 50% more damage when the target has an item.
  - Now is similar to modern Knock Off.

- Leech Life
  - BP: 40(+20)
  - Class: Special
  - Now an early game special Bug move.
    
- Mega Punch
  - BP: 75(-5)
  - Acc: 100(+15)
  - Normalise mid-tier Punch moves.

* Mud Bomb
  * BP: 80(+15)
  * Acc: 95(+10)
  * Now a viable late game move.
    
- Mud-Slap
  - BP: 35(+15)
  - Now a viable early-game move.

- Pin Missile
  - BP: 25(+11)
  - Acc: 100(+15)

- Poison Fang
  - BP: 70(+20)
  - Acc: 95(-5)
  - Eff%: 10(-20)
  - Now similar to elemental Fang moves.
    
- Power Gem
  - BP: 95(+25)
  - Now a standard late game move.

- Psycho Cut
  - BP: 75(+5)
  - Now a standard mid-late game move.

- Rapid Spin
  - BP: 50(+30)
  - Now also raises the user's speed by 1 stage.
  - Better hazard control and viable as a setup move.

- Rock Blast
  - Acc: 100(+20)
  - PP: 20(+10)

- Rock Slide
  - Acc: 95(+5)
  - Slightly improve physical Rock moves accuracy.

- Rock Throw
  - Acc: 95(+5)
  - Slightly improve physical Rock moves accuracy.

- Rock Tomb
  - Acc: 90(+10)
  - Slightly improve physical Rock moves accuracy.

- Shadow Claw
  - BP: 85(+5)
  - Improve physical ghost moves.

- Shadow Punch
  - BP: 75(+15)
  - Improve physical ghost moves. Normalise mid-tier Punch moves.

- Sludge
  - BP: 90(+25)
  - Now a viable late game move

- Sludge Bomb
  - BP: 120(+30)
  - Acc: 90(-10)
  - PP: 5(-5)
  - Now a viable ultra-tier move.

- Smelling Salt
  - BP: 45(-15)
  - Type: Psychic (was Normal)
  - Now an early game physical Psychic move.

- Smog:
  - BP: 45(+25)
  - Now a viable early game move.

- Snarl (formerly Assurance)
  - BP: 55(+5)
  - Acc: 95(-5)
  - PP: 15(+5)
  - Class: Special
  - Replaces Assurance with Snarl: hits all adjacent opponents and lowers their Special Attack by 1 stage.
  - Now a viable early-mid game move.

- Spark
  - BP: 55(-10)
  - PP: 25(+5)
  - Nerfed to be distinct from Thunder Fang. Physical Electric types now get Volt Tackle to compensate in late game.

- Spike Cannon
  - BP: 25(+5)
  - PP: 20(+5)
  - Type: Water
  - Now a viable STAB for Cloyster.

- Stone Edge
  - Acc: 85(+5)
  - Slightly improve physical Rock moves accuracy.

- Sucker Punch
  - BP: 75(-5)
  - Normalise mid-tier Punch moves.

- Thunder Fang
  - BP: 70(+5)

- Triple Kick
  - BP: 20(+10)
  - Now does a viable amount of damage, caps at 120.
 
- Twineedle
  - BP: 45(+25)
  - Now an actual move worth using.

- Zen Headbutt
  - BP: 100(+20)
  - Now an ultra-tier move.


### Accuracy pass

Later-generation power, PP and accuracy were applied to these moves, then accuracy was re-tuned:
- Damaging moves under 110 BP hit 100% of the time, or 95% when they have a strong secondary effect (flinch, Defense drop, spread, HP halving).
- Recharge moves, Sp. Atk-dropping nukes, delayed attacks and legendary signature moves hit 100% of the time.
- Trapping moves (Wrap, Bind, Clamp, Fire Spin, Sand Tomb, Whirlpool, Magma Storm) are 90% accurate.
- Moves at 110 BP or more keep some risk. One-hit KO moves, DynamicPunch, Zap Cannon and the sleep, confusion and powder status moves are unchanged so Spore stays unique.

| Move | Change |
|---|---|
| Aeroblast | Acc 95 → 100 |
| Air Cutter | BP 55 → 60, Acc 95 → 100 |
| Aqua Tail | Acc 90 → 100 |
| Bind | Acc 75 → 90 |
| Blast Burn | Acc 90 → 100 |
| Blaze Kick | Acc 90 → 100 |
| Blizzard | BP 120 → 110, Acc 70 → 80 |
| Bone Club | Acc 85 → 95 |
| Bonemerang | Acc 90 → 100 |
| Bounce | Acc 85 → 100 |
| Charge Beam | Acc 90 → 100 |
| Clamp | Acc 75 → 90, PP 10 → 15 |
| Cotton Spore | Acc 85 → 100 |
| Crabhammer | Acc 85 → 90 |
| Cross Chop | Acc 80 → 100 |
| Crush Claw | Acc 95 → 100 |
| Cut | Acc 95 → 100 |
| Disable | Acc 80 → 100 |
| Doom Desire | BP 120 → 140, Acc 85 → 100 |
| Double Hit | Acc 90 → 100 |
| Draco Meteor | BP 140 → 130, Acc 90 → 100 |
| Egg Bomb | Acc 75 → 100 |
| Fire Blast | BP 120 → 110 |
| Fire Fang | Acc 95 → 100 |
| Fire Spin | BP 15 → 35, Acc 70 → 90 |
| Fly | Acc 95 → 100 |
| Focus Blast | Acc 70 → 75 |
| Frenzy Plant | Acc 90 → 100 |
| Fury Cutter | BP 10 → 40, Acc 95 → 100 |
| Fury Swipes | Acc 90 → 100 |
| Future Sight | BP 80 → 120, Acc 90 → 100, PP 15 → 10 |
| Giga Impact | Acc 90 → 100 |
| Glare | Acc 75 → 100 |
| Gunk Shot | Acc 70 → 80 |
| Hammer Arm | Acc 90 → 100 |
| Head Smash | Acc 80 → 85 |
| Heat Wave | BP 100 → 95, Acc 90 → 95 |
| Hi Jump Kick | BP 100 → 130, PP 20 → 10 |
| Hydro Cannon | Acc 90 → 100 |
| Hydro Pump | BP 120 → 110, Acc 80 → 85 |
| Hyper Beam | Acc 90 → 100 |
| Hyper Fang | Acc 90 → 100 |
| Ice Ball | Acc 90 → 100 |
| Ice Fang | Acc 95 → 100 |
| Icicle Crash | Acc 90 → 95 |
| Icy Wind | Acc 95 → 100 |
| Iron Tail | Acc 75 → 95 |
| Jump Kick | BP 85 → 100, Acc 95 → 100, PP 25 → 10 |
| Leaf Storm | BP 140 → 130, Acc 90 → 100 |
| Magma Storm | BP 120 → 100, Acc 70 → 90 |
| Mega Kick | Acc 75 → 85 |
| Metal Claw | Acc 95 → 100 |
| Metal Sound | Acc 85 → 100 |
| Meteor Mash | BP 100 → 90, Acc 85 → 100 |
| Mirror Shot | Acc 85 → 100 |
| Mud Bomb | Acc 95 → 100 |
| Mud Shot | Acc 95 → 100 |
| Muddy Water | BP 95 → 90, Acc 85 → 100 |
| Octazooka | Acc 85 → 100 |
| Overheat | BP 140 → 130, Acc 90 → 100 |
| Poison Fang | Acc 95 → 100 |
| Poison Gas | Acc 55 → 100 |
| Present | Acc 90 → 100 |
| Psycho Boost | Acc 90 → 100 |
| Psycho Shift | Acc 90 → 100 |
| Psywave | Acc 80 → 100 |
| Razor Leaf | Acc 95 → 100 |
| Roar of Time | Acc 90 → 100 |
| Rock Climb | Acc 85 → 100 |
| Rock Throw | Acc 95 → 100 |
| Rock Tomb | Acc 90 → 100 |
| Rock Wrecker | Acc 90 → 100 |
| Rolling Kick | Acc 85 → 95 |
| Rollout | Acc 90 → 100 |
| Sacred Fire | Acc 95 → 100 |
| Sand Tomb | BP 15 → 35, Acc 70 → 90 |
| Scary Face | Acc 90 → 100 |
| Screech | Acc 85 → 100 |
| Sky Attack | Acc 90 → 95 |
| Sky Uppercut | Acc 90 → 100 |
| Slam | Acc 75 → 100 |
| Smog | Acc 70 → 100 |
| Snarl | Acc 95 → 100 |
| SonicBoom | Acc 90 → 100 |
| Spacial Rend | Acc 95 → 100 |
| Steel Wing | Acc 90 → 100 |
| String Shot | Acc 95 → 100 |
| Submission | Acc 80 → 100 |
| Super Fang | Acc 90 → 95 |
| Swagger | Acc 90 → 85 |
| Tackle | BP 35 → 40, Acc 95 → 100 |
| Take Down | Acc 85 → 100 |
| Thunder | BP 120 → 110, Acc 70 → 80 |
| Thunder Fang | Acc 95 → 100 |
| Toxic | Acc 85 → 90 |
| Triple Kick | Acc 90 → 100 |
| Whirlpool | BP 15 → 35, Acc 70 → 90 |
| Will-O-Wisp | Acc 75 → 85 |
| Wrap | Acc 85 → 90 |
| Zen Headbutt | Acc 90 → 95 |

## Living Dex

- After entering the Hall of Fame, the player can encounter an infinite number of clones of the Pokémon in the lead slot in Sandgem Town Lab.
- Shiny odds are 1 in 1024, up from 1 in 8192.
- Each Poké Radar patch is also 8x likelier to be shiny: 1 in 1000 at a chain of 1, up to 1 in 25 at a chain of 40.
- All Land / Surfing / Rod encounter slots normalised to scale down linearly to a minimum of 5%.

### Evolutions

Simplified all evolution lines and relaced all trade evolutions.

- Most baby Pokemon (Azurill, Bonsly, Budew, Happiny, Chingling, Cleffa, Igglybuff, Mime Jr., Munchlax, Pichu, Togepi) now evolve at 10.
- Nosepass, Piloswine, Sneasel, Gligar, and Magneton now evolve at 36.
- Tangela and Yanma now evolve at 33.
- Golbat now evolves at 30.
- Aipom now evolves at 28.
- Buneary, Riolu, and Munchlax now evolve at 20.
- Chansey now evolves at 42.
- All trade evolutions with held items (Politoed, Slowking, Steelix, Rhyperior, Kindra, Scizor, Electivire, Magmortar, Porygon 2, Porgyon-Z, Dusknoir, Huntail, Gorebyss) now evolve when leveling up with their specific item held.
- Feebas now evolves at 20.
- Graveler now evolves at 36.
- Lickitung now evolves at 38.
- Machoke now evolves at 40.
- Kadabra now evolves at 42.
- Haunter now evolves at 44.
- Eevee
  - evolves to Leafeon with Leaf Stone
  - evolves to Glaceon with NeverMeltIce, used like a stone
  - evolves to Umbreon with Dusk Stone
  - evolves to Espeon with Dawn Stone

## Difficulty

- Added a level caps according to various boss battles.
