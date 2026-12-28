# Ability patch: plan for 0.11

**Status:** All three parts are built.

**Goal:** bring Abilities up to Generation 5, plus Competitive from Gen 6, and use later games to decide who gets them. That covers which Pokémon have which Ability, the
new Abilities, and the old ones that changed.

The comparison uses Pokémon Showdown's Gen 5 data. In Gen 5 most Pokémon gained a third, "hidden" Ability, and nearly all of the gap is there.

## Decided

- All three parts are done, one at a time.
- **The Abilities themselves** come from Gen 5 or earlier, plus **Competitive** (Gen 6). **Which Pokémon get them** can come from any generation,
  including Mega and regional forms. Sharpness (Gen 9) and the made-up changes to weak Abilities are out.
- **Two Abilities per Pokémon, no third slot.** Where Gen 5 has a third, pick the two that matter most in battle.
- Legendary Pokémon are included.
- No item that switches Abilities, and no Bottle Caps.

## Rules

- **Only swap up.** An Ability is replaced only by one that is more useful in battle. The ones chosen in the
  [balance pass](balance_design.md) stay (Mawile's Huge Power, Jynx's Snow Warning).
- **Trainers don't change.** They use slot 1, so new Abilities go in slot 2. Exceptions are marked.
- **A free slot is always filled,** even with a weaker Ability. Not getting the best one every time is part of the reason to play again.
- **Earlier stages match.** A Pokémon's earlier evolutions get their own Gen 5 Ability at the same time.

## The size of the gap

Counting the 264 fully evolved Pokémon:

| | Pokémon |
|---|---|
| Already have their hidden Ability | 24 |
| No hidden Ability in Gen 5 | 39 |
| Missing one that is already in our game (Part 1) | 97 |
| Missing one that is new to our game (Part 2) | 104 |

129 of the 201 missing ones belong to Pokémon that already have two Abilities: 54 in Part 1 and 75 in Part 2. We stay with two slots, so each
of those is a swap or nothing.

## Part 1: Abilities we already have

Every Pokémon keeps to **two Abilities**. Curated for what matters in battle: 34 additions and 24 swaps.
48 earlier stages changed with them, wherever Gen 5 gives them the same Ability.

Each of a Pokémon's two Abilities is on half of the wild ones. Pokémon already caught keep theirs, but it can change when they evolve.

### Added to an empty second slot (34)

| Ability | Pokémon |
|---|---|
| Chlorophyll | Venusaur, Leafeon |
| Cloud Nine | Altaria |
| Compound Eyes | Dustox |
| Damp | Swampert |
| Effect Spore | Vileplume |
| Flame Body | Moltres, Heatran |
| Flash Fire | Typhlosion, Entei |
| Guts | Flareon |
| Hydration | Vaporeon, Gorebyss |
| Ice Body | Regice |
| Inner Focus | Umbreon |
| Iron Fist | Infernape |
| Lightning Rod | Zapdos |
| Plus | Ampharos |
| Quick Feet | Jolteon |
| Rain Dish | Blastoise |
| Reckless | Staraptor |
| Rough Skin | Garchomp |
| Shell Armor | Torterra |
| Snow Cloak | Articuno |
| Solar Power | Charizard |
| Speed Boost | Blaziken |
| Storm Drain | Cradily |
| Sturdy | Regirock |
| Swift Swim | Armaldo |
| Unburden | Sceptile |
| Vital Spirit | Electivire, Magmortar |
| Volt Absorb | Raikou |
| Water Absorb | Suicune |

**Filled later (14),** after the rule that a free slot is always filled:

| Pokémon | Second Ability |
|---|---|
| Victreebel | Gluttony |
| Jynx | Dry Skin |
| Abomasnow, Bastiodon | Soundproof |
| Furret, Dusknoir | Frisk |
| Donphan | Sand Veil |
| Huntail, Floatzel | Water Veil |
| Meganium | Leaf Guard |
| Weezing | Stench (Gen 8) |
| Zangoose | Immunity |
| Plusle | Lightning Rod (Gen 6) |
| Minun | Volt Absorb (Gen 6) |

31 more earlier stages were filled too, such as Vulpix (Drought), Pikachu (Lightning Rod) and Dratini (Marvel Scale).

**One Ability only:** 46 Pokémon, such as Mew, Flygon, Rotom and Kecleon, have no second Ability from our pool in any game, so they stay as they are.

### Would need a third slot: swap (24)

| Pokémon | Loses | Gains | Why |
|---|---|---|---|
| Alakazam | Inner Focus | Magic Guard | Only attacks hurt it |
| Breloom | Effect Spore | Technician | Stronger Mach Punch and Bullet Seed |
| Roserade | Poison Point | Technician | Stronger Magical Leaf and Weather Ball (not Giga Drain, now 75 power) |
| Gliscor | Sand Veil | Poison Heal | Heals every turn with a Toxic Orb |
| Luxray | Rivalry | Guts | Stronger with a status problem, instead of depending on gender |
| Pelipper | Keen Eye | Rain Dish | Heals in the rain; wild ones with it don't bring their own |
| Tentacruel | Liquid Ooze | Rain Dish | Heals in the rain |
| Poliwrath | Damp | Swift Swim | Double Speed in rain |
| Golduck | Damp | Swift Swim | Double Speed in rain. Goes in slot 1, so trainers' Golduck get it |
| Seaking | Water Veil | Lightning Rod | Immune to Electric, which raises its Sp. Atk |
| Qwilfish | Poison Point | Intimidate | Lowers the foe's Attack |
| Clefable | Cute Charm | Unaware | Ignores the foe's stat boosts |
| Quagsire | Damp | Unaware | Ignores the foe's stat boosts |
| Togekiss | Hustle | Super Luck | Hustle does nothing for a special attacker |
| Rapidash | Run Away | Flame Body | Can burn on contact |
| Hitmonchan | Keen Eye | Inner Focus | Can't flinch |
| Lickilicky | Oblivious | Cloud Nine | Turns off weather |
| Ambipom | Pickup | Skill Link | Fury Swipes always hits five times |
| Ledian | Early Bird | Iron Fist | Stronger Mach Punch and Comet Punch |
| Dewgong | Hydration | Ice Body | Heals in hail |
| Lapras | Shell Armor | Hydration | Heals status problems in the rain |
| Delibird | Hustle | Insomnia | Same effect as its Vital Spirit: it can't fall asleep |
| Cacturne | Sand Veil | Water Absorb | Heals from Water moves. Goes in slot 1, so trainers' Cacturne get it |
| Relicanth | Swift Swim | Sturdy | Survives a knockout hit at full HP |

Ledian, Quagsire and Clefable had been left alone in the balance pass, and Technician for Breloom was dropped there. You approved all four here.

### Would need a third slot: no change (29)

| Pokémon | Keeps | Doesn't get |
|---|---|---|
| Beedrill | Technician, Swarm | Sniper |
| Wigglytuff | Magic Guard, Cute Charm | Frisk (gets Competitive in Part 2) |
| Parasect | Effect Spore, Dry Skin | Damp |
| Machamp | No Guard, Guts | Steadfast |
| Golem | Sturdy, Rock Head | Sand Veil |
| Dodrio | Reckless, Early Bird | Tangled Feet |
| Hypno | Insomnia, Bad Dreams | Inner Focus |
| Marowak | Rock Head, Lightning Rod | Battle Armor |
| Snorlax | Thick Fat, Immunity | Gluttony |
| Ariados | Intimidate, Insomnia | Sniper |
| Sunflora | Chlorophyll, Solar Power | Early Bird |
| Mantine | Water Absorb, Swift Swim | Water Veil |
| Kingdra | Swift Swim, Sniper | Damp |
| Hitmontop | Intimidate, Technician | Steadfast |
| Linoone | Pickup, Gluttony | Quick Feet |
| Beautifly | Tinted Lens, Swarm | Rivalry |
| Ludicolo | Swift Swim, Rain Dish | Own Tempo |
| Swalot | Liquid Ooze, Sticky Hold | Gluttony |
| Torkoal | Drought, White Smoke | Shell Armor |
| Grumpig | Thick Fat, Own Tempo | Gluttony |
| Walrein | Thick Fat, Ice Body | Oblivious |
| Skuntank | Aftermath, Stench | Keen Eye |
| Drapion | Battle Armor, Sniper | Keen Eye |
| Lumineon | Storm Drain, Swift Swim | Water Veil |
| Rhyperior | Solid Rock, Lightning Rod | Reckless |
| Kangaskhan | Scrappy, Early Bird | Inner Focus |
| Camerupt | Solid Rock, Magma Armor | Anger Point |
| Wailord | Water Veil, Oblivious | Pressure |
| Yanmega | Speed Boost, Tinted Lens | Frisk |

### Changes after looking at later generations (built)

Gen 6 to 9 gave some Pokémon a better Ability that is in our pool, either on the Pokémon itself or on its Mega or regional form. These eight need
no new code. The ones that need a new Ability are in Part 2.

| Pokémon | Now | Would become | From |
|---|---|---|---|
| Swampert | Torrent, Damp | Torrent, **Swift Swim** | Mega Swampert |
| Ampharos | Static, Plus | Static, **Mold Breaker** | Mega Ampharos |
| Beedrill | Technician, Swarm | Technician, **Adaptability** | Mega Beedrill |
| Lucario | Steadfast, Inner Focus | Inner Focus, **Adaptability** | Mega Lucario |
| Houndoom | Flash Fire, Early Bird | Flash Fire, **Solar Power** | Mega Houndoom |
| Mewtwo | Pressure | Pressure, **Insomnia** | Mega Mewtwo Y |
| Gallade | Steadfast | Steadfast, **Inner Focus** | Mega Gallade |
| Manectric | Lightning Rod, Static | Lightning Rod, **Intimidate** | Mega Manectric |

**Looked at and left alone:**

- Raikou, Entei and Suicune (Inner Focus) and Zapdos (Static): what they got in Part 1 is better.
- Charizard (Drought), Venusaur (Thick Fat), Starmie (Huge Power), Clefable (Magic Bounce), Aggron (Filter), Staraptor
  (Contrary), Sceptile (Lightning Rod), Alakazam (Trace), Raichu (No Guard), Heracross (Skill Link) and Gyarados (Mold Breaker): they are already
  strong with what they have, or their planned Ability fits better.
- Forms with a different type, such as Alolan Ninetales, mostly don't fit our version.

## Part 2: new Abilities

**Built.** Curated the same way as Part 1, also looking at Gen 6 to 9: 26 of the 32 Abilities, for 29 Pokémon with a free slot and 45 swaps.
A free slot is always filled, even when the new Ability is the weaker one. Earlier stages follow wherever they officially have the same
Ability, and get their own where they differ, such as Rattled for Magikarp and Clamperl or Overcoat for Shelgon.

### New Abilities (26)

| Ability | Effect | Fills a free slot | Swap |
|---|---|---|---|
| Analytic | 30% stronger when moving last |  | Starmie |
| Competitive | Sp. Atk rises by 2 when a foe lowers a stat | Empoleon, Milotic | Wigglytuff, Articuno |
| Contrary | Stat rises and drops are swapped |  | Spinda |
| Cursed Body | 30% chance to disable a move that hits it | Gengar | Banette, Froslass |
| Defiant | Attack rises by 2 when a foe lowers a stat |  | Primeape, Purugly, Farfetch'd |
| Harvest | 50% chance each turn to regrow its Berry, always in sun | Exeggutor | Tropius |
| Healer | 30% chance each turn to cure its partner | Bellossom |  |
| Imposter | Transforms into the foe on entering |  | Ditto |
| Infiltrator | Ignores Reflect, Light Screen and Safeguard | Crobat, Spiritomb, Seviper, Ninjask | Jumpluff |
| Light Metal | Weighs half | Metagross, Registeel |  |
| Magic Bounce | Sends status moves back | Espeon | Xatu, Absol |
| Moxie | Attack rises after a knockout | Gyarados, Salamence | Pinsir, Heracross, Honchkrow, Mightyena |
| Multiscale | Half damage at full HP | Dragonite, Lugia |  |
| Overcoat | No damage from sandstorm or hail | Forretress | Wormadam |
| Pickpocket | Steals the item of a foe that touches it, if it has none | Weavile | Shiftry |
| Poison Touch | 30% chance to poison on contact |  | Muk, Toxicroak |
| Prankster | Status moves go first |  | Sableye, Volbeat, Illumise, Banette |
| Rattled | Speed rises when hit by Bug, Dark or Ghost |  | Dunsparce |
| Regenerator | Heals a third of its HP when switching out | Ho-Oh | Slowbro, Slowking, Tangrowth, Corsola |
| Sand Force | Ground, Rock and Steel moves 30% stronger in sand | Hippowdon | Gastrodon, Dugtrio, Steelix, Garchomp |
| Sand Rush | Double Speed in sand |  | Sandslash |
| Sap Sipper | Immune to Grass, which raises its Attack |  | Stantler, Girafarig |
| Sheer Force | Moves with an added effect lose it and hit 30% harder | Feraligatr, Rampardos | Nidoking, Nidoqueen, Tauros, Kingler, Camerupt |
| Telepathy | Not hurt by its partner's moves | Dialga, Palkia, Giratina, Medicham, Wobbuffet | Gardevoir |
| Unnerve | Foes can't eat Berries | Tyranitar, Masquerain |  |
| Weak Armor | Physical hits lower Defense and raise Speed |  | Omastar, Kabutops |

### Swaps (45)

| Pokémon | Loses | Gains | Why |
|---|---|---|---|
| Slowbro | Oblivious | Regenerator | Heals when switching out |
| Slowking | Oblivious | Regenerator | Heals when switching out |
| Tangrowth | Leaf Guard | Regenerator | Heals when switching out |
| Corsola | Natural Cure | Regenerator | Heals when switching out |
| Pinsir | Hyper Cutter | Moxie | Snowballs after a knockout |
| Heracross | Swarm | Moxie | Snowballs after a knockout |
| Honchkrow | Insomnia | Moxie | Snowballs after a knockout |
| Mightyena | Quick Feet | Moxie | Snowballs after a knockout |
| Nidoking | Rivalry | Sheer Force | Stronger Earth Power, Poison Jab and TM moves |
| Nidoqueen | Rivalry | Sheer Force | Stronger Earth Power, Body Slam and Crunch |
| Tauros | Anger Point | Sheer Force | Stronger Zen Headbutt and Rock Slide |
| Kingler | Shell Armor | Sheer Force | A small gain, on moves such as Stomp |
| Xatu | Early Bird | Magic Bounce | Bounces entry hazards, Toxic and Leech Seed |
| Sableye | Stall | Prankster | Recover and Will-O-Wisp go first. It also swaps Keen Eye for Magic Bounce (Mega Sableye) |
| Volbeat | Illuminate | Prankster | Thunder Wave, Encore and Tail Glow go first |
| Illumise | Oblivious | Prankster | Wish and Thunder Wave go first |
| Primeape | Anger Point | Defiant | Punishes Intimidate |
| Purugly | Own Tempo | Defiant | Punishes Intimidate |
| Farfetch'd | Inner Focus | Defiant | Punishes Intimidate |
| Wigglytuff | Cute Charm | Competitive | Punishes stat drops (Gen 6) |
| Stantler | Frisk | Sap Sipper | A Grass immunity that raises Attack |
| Girafarig | Inner Focus | Sap Sipper | A Grass immunity |
| Jumpluff | Leaf Guard | Infiltrator | Gets past screens and Safeguard |
| Starmie | Illuminate | Analytic | A small gain, because it is fast |
| Gastrodon | Sticky Hold | Sand Force | For sand teams |
| Dugtrio | Sand Veil | Sand Force | For sand teams |
| Sandslash | Sand Veil | Sand Rush | For sand teams |
| Omastar | Shell Armor | Weak Armor | Faster after a physical hit |
| Kabutops | Battle Armor | Weak Armor | Faster after a physical hit |
| Absol | Pressure | Magic Bounce | Bounces entry hazards, Toxic and Leech Seed (Mega Absol) |
| Steelix | Rock Head | Sand Force | For sand teams, and it learns Sandstorm (Mega Steelix) |
| Camerupt | Magma Armor | Sheer Force | Stronger Fire Blast and Earth Power (Mega Camerupt) |
| Articuno | Snow Cloak | Competitive | Punishes stat drops (Galarian Articuno). Replaces its Part 1 pick |
| Muk | Sticky Hold | Poison Touch | Poisons with its own contact moves |
| Toxicroak | Anticipation | Poison Touch | Poisons with its own contact moves |
| Shiftry | Early Bird | Pickpocket | Steals an item after using its own |
| Tropius | Solar Power | Harvest | Keeps regrowing its Berry in sun |
| Banette | Insomnia, Frisk | Cursed Body, Prankster | Disables moves that hit it, or its status moves go first (Mega Banette) |
| Garchomp | Sand Veil | Sand Force | Stronger in sand instead of harder to hit (Mega Garchomp) |
| Froslass | Snow Cloak | Cursed Body | Can disable the move that hits it |
| Spinda | Own Tempo | Contrary | Superpower and Psycho Boost raise its stats instead |
| Gardevoir | Synchronize | Telepathy | For double battles: its partner can use Earthquake or Discharge |
| Ditto | Shadow Tag | Imposter | Transforms at once, without spending a turn |
| Wormadam | Anticipation | Overcoat | No sandstorm or hail damage |
| Dunsparce | Run Away | Rattled | Slow, so the Speed helps |

**Slots:** new Abilities go in slot 2, so trainers don't get them. The exceptions, where trainers' Pokémon change too: Garchomp (Sand Force),
Banette and Shuppet (Cursed Body), Sableye (Magic Bounce), the Slowpoke line (Own Tempo), and Lucario and Riolu (Inner Focus).

**How they work here:**

- Everything follows the Gen 5 rules, with Weak Armor raising Speed by one stage and Prankster working on Dark types.
- Sheer Force doesn't stop the flinch from King's Rock, only the move's own effect. Boosted moves take no Life Orb recoil; all others still do.
- Pickpocket follows the rule for Thief: a trainer's or wild Pokémon can't steal your item, except in the Battle Frontier.
- A move that hits both foes, such as Growl, is sent back at its user only, like Magic Coat here.
- 16 moves that Gen 5 made reflectable are reflectable now, by Magic Bounce and Magic Coat: Spikes, Toxic Spikes, Stealth Rock, Roar, Whirlwind,
  Taunt, Torment, Disable, Encore, Embargo, Heal Block, Defog, Spite, Foresight, Odor Sleuth and Miracle Eye.
- Trainers don't know your Pokémon's Ability until it shows. After that they stop using moves it absorbs, sends back or profits from.

### No change (32)

| Pokémon | Keeps | Doesn't get |
|---|---|---|
| Magnezone | Sturdy, Magnet Pull | Analytic |
| Porygon-Z | Adaptability, Download | Analytic |
| Pidgeot | No Guard, Tangled Feet | Big Pecks |
| Chatot | Scrappy, Tangled Feet | Big Pecks |
| Shuckle | Sturdy, Gluttony | Contrary |
| Drifblim | Unburden, Aftermath | Flare Boost |
| Blissey | Natural Cure, Serene Grace | Healer |
| Aggron | Sturdy, Rock Head | Heavy Metal |
| Bronzong | Levitate, Heatproof | Heavy Metal |
| Arcanine | Intimidate, Flash Fire | Justified |
| Scizor | Technician, Swarm | Light Metal |
| Octillery | Sniper, Suction Cups | Moody |
| Smeargle | Technician, Own Tempo | Moody |
| Glalie | Refrigerate, Ice Body | Moody |
| Bibarel | Simple, Unaware | Moody |
| Cloyster | Skill Link, Shell Armor | Overcoat |
| Sudowoodo | Sturdy, Rock Head | Rattled |
| Granbull | Intimidate, Quick Feet | Rattled |
| Probopass | Sturdy, Magnet Pull | Sand Force |
| Azumarill | Huge Power, Thick Fat | Sap Sipper |
| Miltank | Thick Fat, Scrappy | Sap Sipper |
| Hariyama | Thick Fat, Guts | Sheer Force |
| Mawile | Huge Power, Intimidate | Sheer Force |
| Arbok | Intimidate, Shed Skin | Unnerve |
| Persian | Technician, Limber | Unnerve |
| Aerodactyl | Rock Head, Pressure | Unnerve |
| Ursaring | Guts, Quick Feet | Unnerve |
| Vespiquen | Intimidate, Pressure | Unnerve |
| Magcargo | Solid Rock, Flame Body | Weak Armor |
| Skarmory | Sturdy, Keen Eye | Weak Armor |
| Venomoth | Tinted Lens, Shield Dust | Wonder Skin |
| Delcatty | Normalize, Cute Charm | Wonder Skin |

### Abilities left out (6)

- **Big Pecks:** almost never matters.
- **Flare Boost:** only Drifblim, whose Unburden and Aftermath are better.
- **Heavy Metal:** weight rarely matters.
- **Justified:** Lucario, Absol and Gallade each have a better one from later games.
- **Moody:** random stat rises, widely seen as unfair.
- **Wonder Skin:** random, and no better than what Venomoth and Delcatty have.

Eight more belong only to newer Pokémon (Mummy, Teravolt, Turboblaze, Iron Barbs, Zen Mode, Defeatist, Illusion, Victory Star). Friend Guard is
only on Pokémon that still evolve, such as Clefairy.

### Build order

Each group is built, given its descriptions and trainer AI checks, and tested in the emulator before the next one.

1. **Damage, Speed and immunity:** Sheer Force, Multiscale, Analytic, Sand Force, Sand Rush, Telepathy, Overcoat, Infiltrator, Light Metal.
2. **After a hit:** Moxie, Weak Armor, Sap Sipper, Poison Touch, Cursed Body, Pickpocket, Rattled.
3. **Stats and status moves:** Defiant, Competitive, Contrary, Prankster, Magic Bounce.
4. **Switching, items and turns:** Regenerator, Harvest, Healer, Unnerve, Imposter.

## Part 3: old Abilities that changed in Gen 5

Sturdy, Stench, Lightning Rod and Storm Drain already matched. These six were built and now work as in Gen 5:

| Ability | Before | Now |
|---|---|---|
| Plus, Minus | Need the other one as a partner | Also work with a partner that has the same one |
| Synchronize | Bad poison is passed on as normal poison | Passed on as bad poison |
| Pickup | Finds items after battle | Also picks up an item another Pokémon used up that turn, if it holds none. Items knocked off or eaten by Pluck or Bug Bite don't count |
| Flash Fire | Doesn't work while frozen | Always works |
| Soundproof | Blocks a partner's Heal Bell | Lets Heal Bell through |
| Wonder Guard | Fire Fang gets through by mistake | Fire Fang is blocked like any other move, and Shadow Force can always start its first turn |

**Not worth matching:** Simple works out almost the same. Leaf Guard, Anger Point and Magic Guard only got slightly weaker.

**Later:** a trainer rebalance in the next minor version gives trainers' Pokémon some of the new Abilities.

**Different on purpose, and staying:** Normalize, Color Change, Plus and Minus (double instead of 1.5x), Toxic Boost (double instead of 1.5x) and
Flower Gift.
