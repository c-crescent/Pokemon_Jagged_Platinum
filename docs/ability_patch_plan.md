# Ability patch: plan for 0.11

**Status:** scope agreed. Nothing is built. Each part gets its own plan and your OK before it is built. Part 1 is next.

**Goal:** match Generation 5 (Black and White, Black 2 and White 2), and nothing later. That covers which Pokémon have which Ability, the
new Abilities, and the old ones that changed.

The comparison uses Pokémon Showdown's Gen 5 data. In Gen 5 most Pokémon gained a third, "hidden" Ability, and nearly all of the gap is there.

## Decided

- All three parts are done, one at a time.
- Gen 5 only. That rules out Competitive (Gen 6) and Sharpness (Gen 9) from the first draft, and the made-up changes to weak Abilities.
- Legendary Pokémon are included.
- No item that switches Abilities, and no Bottle Caps.

## Rules

- **Nothing is taken away.** Gen 5 Abilities are added; the ones from the [balance pass](balance_design.md) stay (Mawile's Huge Power, Jynx's
  Snow Warning). Regular Abilities that the balance pass replaced don't come back.
- **Trainers don't change.** They use slot 1 unless their team asks for slot 2, and new Abilities go in neither unless that slot is empty.
- **Earlier stages match.** A Pokémon's earlier evolutions get their own Gen 5 Ability at the same time.

## The size of the gap

Counting the 264 fully evolved Pokémon:

| | Pokémon |
|---|---|
| Already have their hidden Ability | 24 |
| No hidden Ability in Gen 5 | 39 |
| Missing one that is already in our game (Part 1) | 97 |
| Missing one that is new to our game (Part 2) | 104 |

129 of the 201 missing ones already have two Abilities, so they need **a third slot**. The game has two today. The species data has two unused
bytes, so a third fits without making it bigger.

## Part 1: third slot and Abilities we already have

1. Add the third slot, and use it everywhere an Ability is picked: wild Pokémon, Eggs, evolution, Battle Frontier opponents, transfers from
   GBA games, and the trainer AI's guess at the player's Ability.
   Trainers get slot 1 today only because of how their Pokémon's personality value is made, so slot 1 has to be set directly.
2. Each of a Pokémon's Abilities is equally likely, so one in three with three. Pokémon already caught keep theirs, but it can change when
   they evolve.
3. Add these. "3rd" means it goes in the new slot; the others fill an empty second one.

| Ability | Pokémon |
|---|---|
| Anger Point | Camerupt (3rd) |
| Battle Armor | Marowak (3rd) |
| Chlorophyll | Venusaur, Leafeon |
| Cloud Nine | Altaria, Lickilicky (3rd) |
| Compound Eyes | Dustox |
| Damp | Parasect (3rd), Kingdra (3rd), Swampert |
| Dry Skin | Jynx |
| Early Bird | Sunflora (3rd) |
| Effect Spore | Vileplume |
| Flame Body | Rapidash (3rd), Moltres, Heatran |
| Flash Fire | Typhlosion, Entei |
| Frisk | Wigglytuff (3rd), Furret, Yanmega (3rd) |
| Gluttony | Victreebel, Snorlax (3rd), Swalot (3rd), Grumpig (3rd) |
| Guts | Flareon, Luxray (3rd) |
| Hydration | Lapras (3rd), Vaporeon, Gorebyss |
| Ice Body | Dewgong (3rd), Regice |
| Inner Focus | Hypno (3rd), Hitmonchan (3rd), Kangaskhan (3rd), Umbreon |
| Insomnia | Delibird (3rd) |
| Intimidate | Qwilfish (3rd) |
| Iron Fist | Ledian (3rd), Infernape |
| Keen Eye | Skuntank (3rd), Drapion (3rd) |
| Leaf Guard | Meganium |
| Lightning Rod | Seaking (3rd), Zapdos |
| Magic Guard | Alakazam (3rd) |
| Minus | Manectric (3rd) |
| Oblivious | Walrein (3rd) |
| Own Tempo | Ludicolo (3rd) |
| Plus | Ampharos |
| Poison Heal | Gliscor (3rd) |
| Pressure | Wailord (3rd) |
| Quick Feet | Jolteon, Linoone (3rd) |
| Rain Dish | Blastoise, Tentacruel (3rd), Pelipper (3rd) |
| Reckless | Staraptor, Rhyperior (3rd) |
| Rivalry | Beautifly (3rd) |
| Rough Skin | Garchomp |
| Sand Veil | Golem (3rd), Donphan |
| Shell Armor | Torkoal (3rd), Torterra |
| Skill Link | Ambipom (3rd) |
| Sniper | Beedrill (3rd), Ariados (3rd) |
| Snow Cloak | Articuno |
| Solar Power | Charizard |
| Soundproof | Bastiodon, Abomasnow |
| Speed Boost | Blaziken |
| Steadfast | Machamp (3rd), Hitmontop (3rd) |
| Storm Drain | Cradily |
| Sturdy | Relicanth (3rd), Regirock |
| Super Luck | Togekiss (3rd) |
| Swift Swim | Golduck (3rd), Poliwrath (3rd), Armaldo |
| Tangled Feet | Dodrio (3rd) |
| Technician | Breloom (3rd), Roserade (3rd) |
| Unaware | Clefable (3rd), Quagsire (3rd) |
| Unburden | Sceptile |
| Vital Spirit | Electivire, Magmortar |
| Volt Absorb | Raikou |
| Water Absorb | Suicune, Cacturne (3rd) |
| Water Veil | Mantine (3rd), Huntail, Floatzel, Lumineon (3rd) |

## Part 2: new Abilities

31 Abilities, added a few at a time and tested in the emulator. Each needs code, a description, and a check of what the trainer AI should know.

| Ability | Effect | Pokémon |
|---|---|---|
| Analytic | 30% stronger when moving last | Starmie (3rd), Magnezone (3rd), Porygon-Z (3rd) |
| Big Pecks | Defense can't be lowered | Pidgeot (3rd), Chatot (3rd) |
| Contrary | Stat rises and drops are swapped | Shuckle (3rd), Spinda (3rd) |
| Cursed Body | 30% chance to disable a move that hits it | Banette (3rd), Froslass (3rd) |
| Defiant | Attack rises by 2 when a foe lowers a stat | Primeape (3rd), Farfetch'd (3rd), Empoleon, Purugly (3rd) |
| Flare Boost | Special moves 50% stronger while burned | Drifblim (3rd) |
| Harvest | 50% chance each turn to regrow its Berry, always in sun | Exeggutor, Tropius (3rd) |
| Healer | 30% chance each turn to cure its partner | Bellossom, Blissey (3rd) |
| Heavy Metal | Weighs double | Aggron (3rd), Bronzong (3rd) |
| Imposter | Transforms into the foe on entering | Ditto (3rd) |
| Infiltrator | Ignores Reflect, Light Screen and Safeguard | Crobat, Jumpluff (3rd), Ninjask, Seviper, Spiritomb |
| Justified | Attack rises when hit by a Dark move | Arcanine (3rd), Absol (3rd), Lucario (3rd), Gallade |
| Light Metal | Weighs half | Scizor (3rd), Metagross, Registeel |
| Magic Bounce | Sends status moves back | Xatu (3rd), Espeon |
| Moody | Each turn, one stat rises by 2 and another drops by 1 | Octillery (3rd), Smeargle (3rd), Glalie (3rd), Bibarel (3rd) |
| Moxie | Attack rises after a knockout | Pinsir (3rd), Gyarados, Heracross (3rd), Mightyena (3rd), Salamence, Honchkrow (3rd) |
| Multiscale | Half damage at full HP | Dragonite, Lugia |
| Overcoat | No damage from sandstorm or hail | Cloyster (3rd), Forretress, Wormadam (3rd) |
| Pickpocket | Steals the item of a foe that touches it, if it has none | Shiftry (3rd), Weavile |
| Poison Touch | 30% chance to poison on contact | Muk (3rd), Toxicroak (3rd) |
| Prankster | Status moves go first | Sableye (3rd), Volbeat (3rd), Illumise (3rd) |
| Rattled | Speed rises when hit by Bug, Dark or Ghost | Sudowoodo (3rd), Dunsparce (3rd), Granbull (3rd) |
| Regenerator | Heals a third of its HP when switching out | Slowbro (3rd), Slowking (3rd), Corsola (3rd), Ho-Oh, Tangrowth (3rd) |
| Sand Force | Ground, Rock and Steel moves 30% stronger in sand | Dugtrio (3rd), Gastrodon (3rd), Hippowdon, Probopass (3rd) |
| Sand Rush | Double Speed in sand | Sandslash (3rd) |
| Sap Sipper | Immune to Grass, which raises its Attack | Azumarill (3rd), Girafarig (3rd), Stantler (3rd), Miltank (3rd) |
| Sheer Force | Moves with an added effect lose it and hit 30% harder | Nidoqueen (3rd), Nidoking (3rd), Kingler (3rd), Tauros (3rd), Feraligatr, Steelix (3rd), Hariyama (3rd), Mawile (3rd), Rampardos |
| Telepathy | Not hurt by its partner's moves | Wobbuffet, Gardevoir (3rd), Medicham, Dialga, Palkia, Giratina |
| Unnerve | Foes can't eat Berries | Arbok (3rd), Persian (3rd), Aerodactyl (3rd), Mewtwo, Ursaring (3rd), Houndoom (3rd), Tyranitar, Masquerain, Vespiquen (3rd) |
| Weak Armor | Physical hits lower Defense and raise Speed | Omastar (3rd), Kabutops (3rd), Magcargo (3rd), Skarmory (3rd) |
| Wonder Skin | Status moves hit it only half the time | Venomoth (3rd), Delcatty (3rd) |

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
