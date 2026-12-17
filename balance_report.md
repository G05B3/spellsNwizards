# Balance report: AI vs AI

720 games: every deck against every other deck, 8 games per pairing in each seat order (16 per matchup). Same AI on both sides; responses to casts and attacks on. Fixed random seed, so a rerun gives the same games. Took 2 s.

**How games ended**: 718 by HP, 0 by Godhood (100 HP), 0 by deck-out, 2 hit the 400-turn cap (counted as draws). 16.9 rounds on average.

**Stack**: 15448 attacks, 94 stopped by a response; 373 responses to attacks, 380 responses to casts, 325 counters.

Read with care: each deck played only 144 games, so a win rate is about ±3.5% (one standard error). The AI is simple, so a deck that needs careful play can look weaker than it is.

## Decks

| Deck | Games | Win % | Win % going first | Win % going second | Draws | Avg rounds |
|---|---|---|---|---|---|---|
| Human Swarm | 144 | **83%** | 88% | 79% | 0 | 16.2 |
| Goblin Mayhem | 144 | **78%** | 79% | 78% | 0 | 13.3 |
| Frost Legion | 144 | **72%** | 82% | 61% | 0 | 15.0 |
| Arcane Menagerie | 144 | **68%** | 71% | 65% | 0 | 16.8 |
| Elven Grove | 144 | **51%** | 54% | 49% | 0 | 18.1 |
| Demon Pact | 144 | **48%** | 56% | 40% | 0 | 19.3 |
| Sea Kingdom | 144 | **35%** | 40% | 29% | 0 | 15.1 |
| Dragon Nest | 144 | **33%** | 36% | 29% | 0 | 13.7 |
| Undead Horde | 144 | **27%** | 31% | 24% | 2 | 23.5 |
| Reaper Cycling | 144 | **3%** | 3% | 4% | 2 | 18.0 |

Going first wins 54% of games overall.

## Matchups

Row deck's wins out of 16 against the column deck.

|  | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|---|---|---|---|---|---|---|---|---|---|---|
| 1. Human Swarm | - | 11 | 11 | 10 | 14 | 12 | 15 | 15 | 16 | 16 |
| 2. Goblin Mayhem | 5 | - | 7 | 9 | 16 | 14 | 15 | 16 | 15 | 16 |
| 3. Frost Legion | 5 | 9 | - | 11 | 12 | 13 | 13 | 12 | 14 | 14 |
| 4. Arcane Menagerie | 6 | 7 | 5 | - | 9 | 10 | 15 | 15 | 15 | 16 |
| 5. Elven Grove | 2 | 0 | 4 | 7 | - | 10 | 10 | 13 | 12 | 16 |
| 6. Demon Pact | 4 | 2 | 3 | 6 | 6 | - | 11 | 12 | 10 | 15 |
| 7. Sea Kingdom | 1 | 1 | 3 | 1 | 6 | 5 | - | 7 | 10 | 16 |
| 8. Dragon Nest | 1 | 0 | 4 | 1 | 3 | 4 | 9 | - | 10 | 15 |
| 9. Undead Horde | 0 | 1 | 2 | 1 | 4 | 6 | 6 | 6 | - | 13 |
| 10. Reaper Cycling | 0 | 0 | 2 | 0 | 0 | 1 | 0 | 1 | 1 | - |

## Cards: win rate when cast

For each card cast in 10+ player-games: how often the player who cast it won that game, next to the win rate of the deck(s) it was cast from. **Difference** is the useful column (sorted by it): above 0, games where the card got cast went better than that deck's usual; below 0, worse. It's a hint, not proof: a card that's only castable once you're ahead (or desperate) shifts it too, and cards in a single deck are measured against that deck only.

| Card | Type | Cost | In decks | Times cast | Player-games cast | Win % when cast | Deck's win % | Difference | Damage dealt |
|---|---|---|---|---|---|---|---|---|---|
| Kraken | Creature | 6 | 1 | 10 | 10 | 100% | 35% | **+65** | 129 |
| Lich | Creature | 8 | 1 | 14 | 14 | 79% | 27% | **+51** | 131 |
| Grand Wizard | Creature | 6 | 1 | 12 | 12 | 75% | 33% | **+42** | 210 |
| Wyvern | Creature | 6 | 1 | 32 | 32 | 69% | 33% | **+36** | 642 |
| Sea King's Trident | Spell | 3 | 1 | 39 | 33 | 70% | 35% | **+35** | 0 |
| Sea King | Creature | 5 | 1 | 23 | 22 | 68% | 35% | **+33** | 443 |
| Amalgamation | Creature | 4 | 1 | 36 | 29 | 79% | 48% | **+31** | 0 |
| Demonic Vex | Creature | 4 | 1 | 66 | 56 | 70% | 48% | **+22** | 820 |
| Necromancer's Scythe | Artifact | 6 | 1 | 21 | 21 | 48% | 27% | **+21** | 0 |
| Hoomus | Creature | 5 | 1 | 35 | 31 | 68% | 48% | **+20** | 243 |
| Bone Dragon | Creature | 6 | 2 | 36 | 34 | 47% | 29% | **+18** | 538 |
| Big Goblin | Creature | 4 | 1 | 17 | 15 | 93% | 78% | **+15** | 191 |
| Elf Veteran | Creature | 3 | 1 | 73 | 51 | 63% | 51% | **+11** | 326 |
| Orym, the Keen Eye | Creature | 4 | 1 | 17 | 16 | 62% | 51% | **+11** | 114 |
| Commander | Creature | 4 | 2 | 87 | 81 | 89% | 78% | **+11** | 721 |
| Electromancer | Creature | 4 | 2 | 82 | 72 | 49% | 38% | **+11** | 795 |
| Elf General | Creature | 3 | 1 | 114 | 89 | 61% | 51% | **+9** | 433 |
| Minion | Creature | 1 | 1 | 92 | 72 | 57% | 48% | **+9** | 321 |
| Skeleton | Creature | 1 | 1 | 111 | 82 | 35% | 27% | **+8** | 735 |
| Goblin Chieftain | Creature | 3 | 1 | 53 | 45 | 87% | 78% | **+8** | 275 |
| King | Creature | 5 | 2 | 17 | 15 | 87% | 79% | **+8** | 0 |
| Paladin's Sword | Spell | 1 | 4 | 304 | 239 | 51% | 44% | **+8** | 0 |
| Book of Wisdom | Spell | 2 | 3 | 11 | 10 | 40% | 32% | **+8** | 0 |
| Blighted Skeleton | Creature | 2 | 1 | 122 | 92 | 35% | 27% | **+8** | 346 |
| Shoal Fish | Creature | 1 | 1 | 121 | 85 | 42% | 35% | **+8** | 639 |
| Knight | Creature | 3 | 2 | 196 | 156 | 85% | 78% | **+7** | 1914 |
| Necromance | Spell | 3 | 1 | 99 | 77 | 34% | 27% | **+7** | 0 |
| Blight Imp | Creature | 3 | 1 | 74 | 61 | 54% | 48% | **+6** | 125 |
| Skeleton Mage | Creature | 2 | 1 | 118 | 85 | 33% | 27% | **+6** | 30 |
| Bloodmoon Vampire | Creature | 5 | 1 | 74 | 59 | 32% | 27% | **+5** | 539 |
| Darkling | Creature | 3 | 1 | 87 | 66 | 53% | 48% | **+5** | 635 |
| Elf Warrior | Creature | 1 | 1 | 139 | 94 | 56% | 51% | **+5** | 1114 |
| Zombie | Creature | 3 | 1 | 122 | 85 | 31% | 27% | **+4** | 558 |
| Hobgoblin | Creature | 3 | 1 | 100 | 83 | 82% | 78% | **+3** | 1096 |
| Azroth | Creature | 4 | 1 | 49 | 41 | 51% | 48% | **+3** | 185 |
| Lightning Bolt | Spell | 1 | 3 | 351 | 257 | 47% | 44% | **+3** | 1352 |
| Disenchant | Spell | 2 | 3 | 17 | 17 | 29% | 27% | **+3** | 0 |
| Blue Mage | Creature | 2 | 2 | 172 | 136 | 81% | 79% | **+2** | 947 |
| Counter | Spell | 2 | 6 | 325 | 281 | 39% | 37% | **+2** | 0 |
| Thought Reaper | Creature | 2 | 1 | 131 | 92 | 5% | 3% | **+2** | 534 |
| Cursed Statue | Creature | 6 | 1 | 14 | 10 | 70% | 68% | **+2** | 109 |
| Collector Crab | Creature | 2 | 1 | 106 | 82 | 37% | 35% | **+2** | 295 |
| Elf Monk | Creature | 3 | 1 | 47 | 32 | 53% | 51% | **+2** | 92 |
| Elf Mage | Creature | 3 | 1 | 120 | 89 | 53% | 51% | **+1** | 1004 |
| Batgoyle | Creature | 3 | 1 | 67 | 52 | 69% | 68% | **+1** | 568 |
| Mana Coiler | Creature | 3 | 1 | 103 | 73 | 68% | 68% | **+0** | 679 |
| Brainstorm | Spell | 1 | 1 | 35 | 29 | 3% | 3% | **-0** | 0 |
| Soldier | Creature | 1 | 3 | 335 | 248 | 79% | 79% | **-0** | 980 |
| Spear Goblin | Creature | 2 | 1 | 109 | 83 | 78% | 78% | **-0** | 837 |
| Deep Sea Rock | Creature | 1 | 1 | 32 | 32 | 3% | 3% | **-0** | 12 |
| Slime | Creature | 1 | 1 | 135 | 95 | 67% | 68% | **-1** | 306 |
| Thief | Creature | 3 | 1 | 79 | 57 | 82% | 83% | **-1** | 179 |
| Life Shield | Spell | 0 | 2 | 93 | 79 | 37% | 38% | **-1** | 0 |
| Archer | Creature | 2 | 2 | 223 | 164 | 76% | 77% | **-1** | 991 |
| Nullify | Spell | 2 | 2 | 37 | 34 | 21% | 22% | **-1** | 0 |
| Mermaid | Creature | 3 | 1 | 66 | 54 | 33% | 35% | **-1** | 124 |
| Cursed Grove | Environment | 3 | 4 | 85 | 85 | 47% | 49% | **-2** | 0 |
| Goblin | Creature | 1 | 1 | 101 | 82 | 77% | 78% | **-2** | 319 |
| Fire Elemental | Creature | 2 | 1 | 127 | 89 | 66% | 68% | **-2** | 554 |
| Embers | Spell | 1 | 4 | 358 | 264 | 67% | 69% | **-2** | 0 |
| Magic Spirit | Creature | 2 | 1 | 136 | 91 | 66% | 68% | **-2** | 1050 |
| Shield Bearer | Creature | 3 | 1 | 98 | 79 | 1% | 3% | **-2** | 159 |
| Warrior | Creature | 2 | 2 | 217 | 160 | 76% | 79% | **-2** | 1243 |
| Frostbite | Spell | 1 | 1 | 77 | 67 | 49% | 52% | **-2** | 0 |
| Elf Druid | Creature | 3 | 1 | 104 | 76 | 49% | 51% | **-3** | 217 |
| Magic Pumpkin | Creature | 3 | 2 | 160 | 118 | 25% | 28% | **-3** | 121 |
| Ice Elemental | Creature | 2 | 1 | 113 | 85 | 65% | 68% | **-3** | 458 |
| Goblin Shaman | Creature | 2 | 1 | 123 | 92 | 75% | 78% | **-3** | 709 |
| Dragonsbane | Spell | 2 | 1 | 52 | 48 | 29% | 33% | **-3** | 156 |
| Mind Mist | Spell | 4 | 1 | 60 | 54 | 0% | 3% | **-3** | 0 |
| White Mage | Creature | 2 | 2 | 215 | 162 | 73% | 77% | **-4** | 134 |
| Paladin's Shield | Artifact | 1 | 3 | 114 | 114 | 25% | 30% | **-4** | 0 |
| Cryomancer | Creature | 4 | 2 | 40 | 36 | 31% | 36% | **-5** | 116 |
| Nature's Blessing | Spell | 2 | 3 | 359 | 252 | 65% | 71% | **-7** | 0 |
| Healing Spirit | Creature | 2 | 1 | 140 | 85 | 61% | 68% | **-7** | 86 |
| Remora | Creature | 2 | 1 | 68 | 54 | 28% | 35% | **-7** | 157 |
| Pyromancer | Creature | 4 | 2 | 57 | 50 | 28% | 35% | **-7** | 102 |
| Plague | Spell | 5 | 1 | 48 | 46 | 20% | 27% | **-8** | 0 |
| Blacksmith | Creature | 3 | 1 | 70 | 65 | 40% | 48% | **-8** | 100 |
| Harvester Crab | Creature | 3 | 1 | 53 | 45 | 27% | 35% | **-8** | 83 |
| Mana Hoarder | Creature | 3 | 1 | 73 | 54 | 70% | 78% | **-8** | 266 |
| Goblin Horn | Spell | 4 | 1 | 12 | 10 | 70% | 78% | **-8** | 0 |
| Draining Song | Spell | 2 | 1 | 63 | 57 | 25% | 35% | **-10** | 240 |
| Ballista | Artifact | 1 | 2 | 124 | 124 | 44% | 55% | **-10** | 1488 |
| Reflecting Shield | Artifact | 3 | 2 | 61 | 61 | 25% | 36% | **-11** | 0 |
| Leviathan Egg | Creature | 3 | 1 | 88 | 66 | 23% | 35% | **-12** | 53 |
| Fireball | Spell | 3 | 2 | 100 | 87 | 26% | 39% | **-12** | 609 |
| Minimize | Spell | 3 | 1 | 35 | 34 | 35% | 48% | **-13** | 0 |
| Arachna | Creature | 3 | 1 | 35 | 27 | 52% | 68% | **-16** | 0 |
| Tidecaller | Creature | 3 | 1 | 66 | 57 | 18% | 35% | **-17** | 232 |
| Mana Furnace | Artifact | 1 | 1 | 46 | 46 | 50% | 68% | **-18** | 0 |
| Mana Burst | Spell | 1 | 1 | 69 | 49 | 49% | 68% | **-19** | 146 |
| Tidal Wave | Spell | 4 | 1 | 15 | 15 | 7% | 35% | **-28** | 0 |

## Most cast

| Card | Times cast | Damage dealt |
|---|---|---|
| Nature's Blessing | 359 | 0 |
| Embers | 358 | 0 |
| Lightning Bolt | 351 | 1352 |
| Soldier | 335 | 980 |
| Counter | 325 | 0 |
| Paladin's Sword | 304 | 0 |
| Archer | 223 | 991 |
| Warrior | 217 | 1243 |
| White Mage | 215 | 134 |
| Knight | 196 | 1914 |
| Blue Mage | 172 | 947 |
| Magic Pumpkin | 160 | 121 |
| Healing Spirit | 140 | 86 |
| Elf Warrior | 139 | 1114 |
| Magic Spirit | 136 | 1050 |
| Slime | 135 | 306 |
| Thought Reaper | 131 | 534 |
| Fire Elemental | 127 | 554 |
| Ballista | 124 | 1488 |
| Goblin Shaman | 123 | 709 |

## In a deck but never or rarely cast (under 5 times)

- Dragonslayer (5 mana, in 2 decks): cast 3 times
- Snow Storm (5 mana, in 1 deck): cast 0 times
- Graveyard (3 mana, in 1 deck): cast 2 times
- Vampiric Rite (3 mana, in 1 deck): cast 0 times
- Flaming Dragon (7 mana, in 1 deck): cast 3 times
- Wise Dragon (7 mana, in 1 deck): cast 3 times
- Ancient Dragon (8 mana, in 1 deck): cast 1 times
- Blood Moon (3 mana, in 1 deck): cast 2 times
- Spirit Haven (6 mana, in 2 decks): cast 0 times
- Underworld Wasteland (4 mana, in 2 decks): cast 0 times
- Dragon's Den (3 mana, in 1 deck): cast 1 times
- Scorched Lands (4 mana, in 2 decks): cast 0 times
- Swamp (3 mana, in 1 deck): cast 0 times
- Swamp King (6 mana, in 1 deck): cast 0 times
- Purify (2 mana, in 1 deck): cast 0 times
- Void Zone (7 mana, in 2 decks): cast 1 times
- Antidote (1 mana, in 2 decks): cast 3 times
- Dragon Egg (2 mana, in 1 deck): cast 3 times
- Heal Force (3 mana, in 1 deck): cast 4 times
- Deep Sea Kingdom (3 mana, in 1 deck): cast 0 times
- Fated Meteor (8 mana, in 1 deck): cast 0 times
- Curse Transfer (6 mana, in 1 deck): cast 0 times
- Realm of Oblivion (3 mana, in 1 deck): cast 0 times
- Blood Pact (0 mana, in 3 decks): cast 0 times

## Not in any deck (no data)

Vampire, Void Staff, Royal Guard, Kraken's Tentacle, Leviathan, Undertow, Minotaur, Ancient Hydra, Scare, Soul Collector, Guardian Angel, Soul Offering, Soul Burst
