# Ability patch: plan for 0.11

**Status:** Part 1 is built. Part 2 is next. Each part gets its own plan and your OK before it is built.

**Goal:** match Generation 5 (Black and White, Black 2 and White 2), plus Competitive from Gen 6. That covers which Pokémon have which Ability, the
new Abilities, and the old ones that changed.

The comparison uses Pokémon Showdown's Gen 5 data. In Gen 5 most Pokémon gained a third, "hidden" Ability, and nearly all of the gap is there.

## Decided

- All three parts are done, one at a time.
- Gen 5 only, with one exception: **Competitive** (Gen 6). Sharpness (Gen 9) and the made-up changes to weak Abilities are out.
- **Two Abilities per Pokémon, no third slot.** Where Gen 5 has a third, pick the two that matter most in battle.
- Legendary Pokémon are included.
- No item that switches Abilities, and no Bottle Caps.

## Rules

- **Only swap up.** An Ability is replaced only by one that is more useful in battle. The ones chosen in the
  [balance pass](balance_design.md) stay (Mawile's Huge Power, Jynx's Snow Warning).
- **Trainers don't change.** They use slot 1, so new Abilities go in slot 2. Exceptions are marked.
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

**Left out (9),** because half of the wild ones would lose a better Ability:

- Jynx and Abomasnow always bring hail now, and Furret always has Adaptability.
- Donphan and Bastiodon always have Sturdy, which beats Sand Veil and Soundproof.
- Victreebel (Gluttony), Huntail and Floatzel (Water Veil) and Meganium (Leaf Guard) would gain almost nothing.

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

### Would need a third slot: no change (30)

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
| Manectric | Lightning Rod, Static | Minus |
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

## Part 2: new Abilities

32 Abilities, added a few at a time and tested in the emulator. Each needs code, a description, and a check of what the trainer AI should know.

| Ability | Effect | Pokémon |
|---|---|---|
| Analytic | 30% stronger when moving last | Starmie, Magnezone, Porygon-Z |
| Big Pecks | Defense can't be lowered | Pidgeot, Chatot |
| Competitive | Sp. Atk rises by 2 when a foe lowers a stat | Milotic, Wigglytuff (replaces Cute Charm) |
| Contrary | Stat rises and drops are swapped | Shuckle, Spinda |
| Cursed Body | 30% chance to disable a move that hits it | Banette, Froslass |
| Defiant | Attack rises by 2 when a foe lowers a stat | Primeape, Farfetch'd, Empoleon, Purugly |
| Flare Boost | Special moves 50% stronger while burned | Drifblim |
| Harvest | 50% chance each turn to regrow its Berry, always in sun | Exeggutor, Tropius |
| Healer | 30% chance each turn to cure its partner | Bellossom, Blissey |
| Heavy Metal | Weighs double | Aggron, Bronzong |
| Imposter | Transforms into the foe on entering | Ditto |
| Infiltrator | Ignores Reflect, Light Screen and Safeguard | Crobat, Jumpluff, Ninjask, Seviper, Spiritomb |
| Justified | Attack rises when hit by a Dark move | Arcanine, Absol, Lucario, Gallade |
| Light Metal | Weighs half | Scizor, Metagross, Registeel |
| Magic Bounce | Sends status moves back | Xatu, Espeon |
| Moody | Each turn, one stat rises by 2 and another drops by 1 | Octillery, Smeargle, Glalie, Bibarel |
| Moxie | Attack rises after a knockout | Pinsir, Gyarados, Heracross, Mightyena, Salamence, Honchkrow |
| Multiscale | Half damage at full HP | Dragonite, Lugia |
| Overcoat | No damage from sandstorm or hail | Cloyster, Forretress, Wormadam |
| Pickpocket | Steals the item of a foe that touches it, if it has none | Shiftry, Weavile |
| Poison Touch | 30% chance to poison on contact | Muk, Toxicroak |
| Prankster | Status moves go first | Sableye, Volbeat, Illumise |
| Rattled | Speed rises when hit by Bug, Dark or Ghost | Sudowoodo, Dunsparce, Granbull |
| Regenerator | Heals a third of its HP when switching out | Slowbro, Slowking, Corsola, Ho-Oh, Tangrowth |
| Sand Force | Ground, Rock and Steel moves 30% stronger in sand | Dugtrio, Gastrodon, Hippowdon, Probopass |
| Sand Rush | Double Speed in sand | Sandslash |
| Sap Sipper | Immune to Grass, which raises its Attack | Azumarill, Girafarig, Stantler, Miltank |
| Sheer Force | Moves with an added effect lose it and hit 30% harder | Nidoqueen, Nidoking, Kingler, Tauros, Feraligatr, Steelix, Hariyama, Mawile, Rampardos |
| Telepathy | Not hurt by its partner's moves | Wobbuffet, Gardevoir, Medicham, Dialga, Palkia, Giratina |
| Unnerve | Foes can't eat Berries | Arbok, Persian, Aerodactyl, Mewtwo, Ursaring, Houndoom, Tyranitar, Masquerain, Vespiquen |
| Weak Armor | Physical hits lower Defense and raise Speed | Omastar, Kabutops, Magcargo, Skarmory |
| Wonder Skin | Status moves hit it only half the time | Venomoth, Delcatty |

- **Still to curate:** 75 of these Pokémon already have two Abilities. Part 2's own plan decides each swap.
- **Likely to skip:** Heavy Metal and Light Metal, because weight only matters for Low Kick and Grass Knot.
- **Your earlier choices to look at again:** Ditto's Imposter was turned down for Shadow Tag.
- **Sableye** gets Prankster in Gen 5, which would close the open question in the balance pass.
- **Left out:** eight belong only to newer Pokémon (Mummy, Teravolt, Turboblaze, Iron Barbs, Zen Mode, Defeatist, Illusion, Victory Star).
  Friend Guard is only on Pokémon that still evolve, such as Clefairy.

## Part 3: old Abilities that changed in Gen 5

Sturdy, Stench, Lightning Rod and Storm Drain already match. These still work as in Gen 4:

| Ability | Now | In Gen 5 |
|---|---|---|
| Plus, Minus | Need the other one as a partner | Also work with a partner that has the same one |
| Synchronize | Bad poison is passed on as normal poison | Passed on as bad poison |
| Pickup | Finds items after battle | Also picks up an item used in battle that turn |
| Flash Fire | Doesn't work while frozen | Always works |
| Soundproof | Blocks a partner's Heal Bell | Lets Heal Bell through |
| Wonder Guard | Fire Fang gets through by mistake | Fire Fang is blocked like any other move |

**Not worth matching:** Simple works out almost the same. Leaf Guard, Anger Point and Magic Guard only got slightly weaker.

**Different on purpose, and staying:** Normalize, Color Change, Plus and Minus (double instead of 1.5x), Toxic Boost (double instead of 1.5x) and
Flower Gift.
