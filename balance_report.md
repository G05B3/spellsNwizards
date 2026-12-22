# Balance report: AI vs AI

880 games: every deck against every other deck, 8 games per pairing in each seat order (16 per matchup). Same AI on both sides; responses to casts and attacks on. Fixed random seed, so a rerun gives the same games. Took 5 s.

**How games ended**: 878 by HP, 2 by Godhood (100 HP), 0 by deck-out, 0 hit the 400-turn cap (counted as draws). 14.7 rounds on average.

**Stack**: 16294 attacks, 135 stopped by a response; 443 responses to attacks, 511 responses to casts, 358 counters.

Read with care: each deck played only 160 games, so a win rate is about ±3.5% (one standard error). The AI is simple, so a deck that needs careful play can look weaker than it is.

## Decks

| Deck | Games | Win % | Win % going first | Win % going second | Draws | Avg rounds |
|---|---|---|---|---|---|---|
| Goblin Mayhem | 160 | **85%** | 86% | 84% | 0 | 10.1 |
| Arcane Menagerie | 160 | **71%** | 75% | 68% | 0 | 14.3 |
| Frost Legion | 160 | **69%** | 72% | 65% | 0 | 15.5 |
| Human Swarm | 160 | **65%** | 74% | 56% | 0 | 15.5 |
| Demon Pact | 160 | **48%** | 51% | 45% | 0 | 15.9 |
| Dragon Nest | 160 | **47%** | 52% | 41% | 0 | 10.9 |
| Elven Grove | 160 | **41%** | 51% | 30% | 0 | 15.2 |
| Sea Kingdom | 160 | **38%** | 44% | 32% | 0 | 15.0 |
| Spell Sling | 160 | **38%** | 39% | 38% | 0 | 12.5 |
| Undead Horde | 160 | **34%** | 38% | 31% | 0 | 21.9 |
| Reaper Cycling | 160 | **14%** | 18% | 10% | 0 | 15.1 |

Going first wins 55% of games overall.

## Matchups

Row deck's wins out of 16 against the column deck.

|  | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1. Goblin Mayhem | - | 7 | 13 | 13 | 15 | 14 | 16 | 14 | 14 | 14 | 16 |
| 2. Arcane Menagerie | 9 | - | 5 | 8 | 8 | 11 | 14 | 15 | 14 | 15 | 15 |
| 3. Frost Legion | 3 | 11 | - | 6 | 15 | 10 | 9 | 14 | 13 | 13 | 16 |
| 4. Human Swarm | 3 | 8 | 10 | - | 13 | 10 | 11 | 13 | 13 | 8 | 15 |
| 5. Demon Pact | 1 | 8 | 1 | 3 | - | 9 | 13 | 12 | 7 | 8 | 15 |
| 6. Dragon Nest | 2 | 5 | 6 | 6 | 7 | - | 6 | 9 | 10 | 12 | 12 |
| 7. Elven Grove | 0 | 2 | 7 | 5 | 3 | 10 | - | 5 | 8 | 12 | 13 |
| 8. Sea Kingdom | 2 | 1 | 2 | 3 | 4 | 7 | 11 | - | 8 | 10 | 13 |
| 9. Spell Sling | 2 | 2 | 3 | 3 | 9 | 6 | 8 | 8 | - | 7 | 13 |
| 10. Undead Horde | 2 | 1 | 3 | 8 | 8 | 4 | 4 | 6 | 9 | - | 10 |
| 11. Reaper Cycling | 0 | 1 | 0 | 1 | 1 | 4 | 3 | 3 | 3 | 6 | - |

## Cards: win rate when cast

For each card cast in 10+ player-games: how often the player who cast it won that game, next to the win rate of the deck(s) it was cast from. **Difference** is the useful column (sorted by it): above 0, games where the card got cast went better than that deck's usual; below 0, worse. It's a hint, not proof: a card that's only castable once you're ahead (or desperate) shifts it too, and cards in a single deck are measured against that deck only.

| Card | Type | Cost | In decks | Times cast | Player-games cast | Win % when cast | Deck's win % | Difference | Damage dealt |
|---|---|---|---|---|---|---|---|---|---|
| Lich | Creature | 8 | 1 | 19 | 17 | 88% | 34% | **+54** | 144 |
| Kraken | Creature | 6 | 1 | 10 | 10 | 80% | 38% | **+42** | 57 |
| Sea King | Creature | 5 | 1 | 40 | 33 | 79% | 38% | **+41** | 548 |
| Orym, the Keen Eye | Creature | 4 | 1 | 11 | 10 | 80% | 41% | **+39** | 141 |
| Sea King's Trident | Spell | 3 | 1 | 36 | 35 | 69% | 38% | **+30** | 0 |
| Hoomus | Creature | 5 | 1 | 28 | 28 | 79% | 48% | **+30** | 222 |
| Antidote | Spell | 1 | 2 | 16 | 16 | 69% | 40% | **+29** | 0 |
| Necromancer's Scythe | Artifact | 6 | 1 | 10 | 10 | 60% | 34% | **+26** | 0 |
| Goblin Horn | Spell | 4 | 2 | 71 | 68 | 78% | 54% | **+24** | 0 |
| Harvester Crab | Creature | 3 | 1 | 42 | 34 | 59% | 38% | **+21** | 128 |
| Bone Dragon | Creature | 5 | 2 | 75 | 69 | 57% | 36% | **+21** | 1526 |
| Demonic Vex | Creature | 4 | 1 | 85 | 71 | 66% | 48% | **+18** | 1128 |
| Swamp | Environment | 3 | 2 | 11 | 11 | 73% | 55% | **+18** | 0 |
| Electromancer | Creature | 4 | 3 | 115 | 112 | 62% | 44% | **+18** | 740 |
| Commander | Creature | 4 | 2 | 73 | 63 | 84% | 67% | **+17** | 490 |
| Elf General | Creature | 3 | 1 | 93 | 77 | 57% | 41% | **+17** | 333 |
| Azroth | Creature | 4 | 1 | 27 | 25 | 64% | 48% | **+16** | 87 |
| Elf Veteran | Creature | 3 | 1 | 91 | 62 | 56% | 41% | **+16** | 472 |
| Dragonslayer | Creature | 4 | 2 | 41 | 34 | 79% | 67% | **+13** | 395 |
| Bloodmoon Vampire | Creature | 5 | 1 | 48 | 45 | 47% | 34% | **+12** | 225 |
| Darkling | Creature | 3 | 1 | 114 | 82 | 60% | 48% | **+12** | 758 |
| Cursed Grove | Environment | 3 | 5 | 69 | 69 | 52% | 41% | **+11** | 0 |
| Blood Pact | Spell | 0 | 5 | 303 | 273 | 57% | 46% | **+11** | 0 |
| Draining Song | Spell | 2 | 1 | 82 | 71 | 48% | 38% | **+10** | 320 |
| Paladin's Sword | Spell | 1 | 4 | 377 | 296 | 52% | 42% | **+10** | 0 |
| Book of Wisdom | Spell | 2 | 3 | 71 | 68 | 35% | 27% | **+8** | 0 |
| Counter | Spell | 2 | 6 | 358 | 310 | 48% | 40% | **+8** | 0 |
| Knight | Creature | 3 | 2 | 182 | 152 | 75% | 67% | **+8** | 1433 |
| Amnesia | Spell | 2 | 2 | 48 | 39 | 26% | 19% | **+7** | 0 |
| Blue Mage | Creature | 2 | 2 | 209 | 161 | 73% | 67% | **+6** | 1047 |
| Batgoyle | Creature | 3 | 1 | 57 | 48 | 77% | 71% | **+6** | 317 |
| Necromance | Spell | 3 | 1 | 133 | 97 | 40% | 34% | **+6** | 0 |
| Archer | Creature | 2 | 2 | 239 | 175 | 72% | 67% | **+5** | 1108 |
| Fire Elemental | Creature | 2 | 1 | 148 | 106 | 76% | 71% | **+5** | 824 |
| Dragon Egg | Creature | 2 | 1 | 154 | 129 | 52% | 47% | **+5** | 9 |
| Mana Coiler | Creature | 3 | 1 | 97 | 75 | 76% | 71% | **+5** | 620 |
| Hobgoblin | Creature | 3 | 1 | 83 | 66 | 89% | 85% | **+4** | 822 |
| Lightning Bolt | Spell | 1 | 4 | 703 | 439 | 51% | 47% | **+4** | 2680 |
| Collector Crab | Creature | 2 | 1 | 153 | 109 | 42% | 38% | **+4** | 444 |
| Flame Bearer | Creature | 4 | 1 | 32 | 29 | 52% | 48% | **+4** | 169 |
| Skeleton | Creature | 1 | 1 | 172 | 119 | 38% | 34% | **+3** | 1139 |
| Arachna | Creature | 2 | 1 | 82 | 67 | 75% | 71% | **+3** | 0 |
| Skeleton Mage | Creature | 2 | 1 | 168 | 114 | 38% | 34% | **+3** | 44 |
| Elf Monk | Creature | 3 | 1 | 40 | 30 | 43% | 41% | **+3** | 73 |
| Disenchant | Spell | 2 | 3 | 20 | 20 | 35% | 33% | **+2** | 0 |
| Zombie | Creature | 3 | 1 | 135 | 101 | 37% | 34% | **+2** | 667 |
| Nullify | Spell | 2 | 2 | 44 | 39 | 28% | 26% | **+2** | 0 |
| Blighted Skeleton | Creature | 2 | 1 | 173 | 119 | 36% | 34% | **+2** | 510 |
| Elf Warrior | Creature | 1 | 1 | 161 | 111 | 42% | 41% | **+2** | 996 |
| Big Goblin | Creature | 4 | 1 | 33 | 30 | 87% | 85% | **+2** | 502 |
| Fireball | Spell | 3 | 3 | 249 | 208 | 50% | 48% | **+2** | 1410 |
| Thought Reaper | Creature | 2 | 1 | 197 | 134 | 15% | 14% | **+1** | 1022 |
| Brainstorm | Spell | 1 | 2 | 150 | 123 | 24% | 23% | **+1** | 0 |
| Slime | Creature | 1 | 1 | 123 | 94 | 72% | 71% | **+1** | 271 |
| Shoal Fish | Creature | 1 | 1 | 141 | 108 | 39% | 38% | **+1** | 582 |
| Elf Mage | Creature | 3 | 1 | 109 | 90 | 41% | 41% | **+0** | 689 |
| Ice Elemental | Creature | 2 | 1 | 143 | 99 | 72% | 71% | **+0** | 576 |
| Minion | Creature | 1 | 1 | 168 | 130 | 48% | 48% | **+0** | 596 |
| Cryomancer | Creature | 4 | 3 | 45 | 41 | 44% | 44% | **+0** | 189 |
| Blight Imp | Creature | 3 | 1 | 105 | 79 | 48% | 48% | **-0** | 216 |
| Spear Goblin | Creature | 2 | 1 | 111 | 86 | 85% | 85% | **-0** | 1024 |
| Soldier | Creature | 1 | 3 | 364 | 281 | 73% | 73% | **-0** | 1069 |
| Mana Burst | Spell | 0 | 2 | 275 | 197 | 53% | 54% | **-1** | 383 |
| Magic Spirit | Creature | 2 | 1 | 117 | 84 | 70% | 71% | **-1** | 972 |
| Mermaid | Creature | 3 | 1 | 78 | 65 | 37% | 38% | **-1** | 179 |
| Warrior | Creature | 2 | 2 | 252 | 185 | 65% | 67% | **-1** | 1286 |
| White Mage | Creature | 2 | 2 | 281 | 196 | 65% | 67% | **-2** | 137 |
| Goblin Shaman | Creature | 2 | 1 | 106 | 82 | 83% | 85% | **-2** | 927 |
| Blood Moon | Environment | 3 | 1 | 12 | 12 | 67% | 69% | **-2** | 180 |
| Healing Spirit | Creature | 2 | 1 | 113 | 84 | 69% | 71% | **-2** | 58 |
| Magic Pumpkin | Creature | 3 | 2 | 157 | 107 | 21% | 23% | **-2** | 433 |
| Void Staff | Artifact | 3 | 1 | 33 | 33 | 45% | 48% | **-3** | 0 |
| Realm of Oblivion | Environment | 3 | 1 | 19 | 19 | 11% | 14% | **-3** | 13 |
| Embers | Spell | 1 | 4 | 338 | 264 | 59% | 63% | **-3** | 0 |
| Thief | Creature | 3 | 1 | 69 | 52 | 62% | 65% | **-3** | 110 |
| Remora | Creature | 2 | 1 | 98 | 78 | 35% | 38% | **-4** | 167 |
| Goblin Chieftain | Creature | 3 | 1 | 59 | 54 | 81% | 85% | **-4** | 278 |
| Nature's Blessing | Spell | 2 | 3 | 355 | 267 | 59% | 63% | **-4** | 0 |
| Goblin | Creature | 1 | 1 | 141 | 104 | 80% | 84% | **-4** | 665 |
| Paladin's Shield | Artifact | 1 | 3 | 174 | 174 | 26% | 30% | **-4** | 0 |
| Tidecaller | Creature | 3 | 1 | 51 | 42 | 33% | 38% | **-5** | 197 |
| Elf Druid | Creature | 3 | 1 | 96 | 70 | 36% | 41% | **-5** | 117 |
| Life Shield | Spell | 0 | 2 | 124 | 110 | 42% | 47% | **-5** | 0 |
| Deep Sea Rock | Creature | 1 | 1 | 67 | 67 | 9% | 15% | **-6** | 26 |
| Shield Bearer | Creature | 3 | 1 | 148 | 102 | 8% | 14% | **-6** | 101 |
| Reflecting Shield | Artifact | 3 | 2 | 43 | 43 | 40% | 46% | **-6** | 0 |
| Frostbite | Spell | 1 | 1 | 126 | 95 | 35% | 41% | **-7** | 0 |
| Ballista | Artifact | 1 | 2 | 87 | 87 | 52% | 59% | **-7** | 1028 |
| Pyromancer | Creature | 4 | 3 | 71 | 64 | 38% | 44% | **-7** | 228 |
| Dragonsbane | Spell | 2 | 1 | 50 | 46 | 39% | 47% | **-8** | 144 |
| Plague Bearer | Creature | 4 | 1 | 25 | 23 | 39% | 48% | **-9** | 47 |
| Mana Furnace | Artifact | 1 | 1 | 44 | 44 | 61% | 71% | **-10** | 0 |
| Mind Mist | Spell | 4 | 1 | 59 | 52 | 4% | 14% | **-10** | 0 |
| Mana Hoarder | Creature | 3 | 1 | 30 | 24 | 75% | 85% | **-10** | 132 |
| Tidal Wave | Spell | 3 | 2 | 116 | 100 | 28% | 38% | **-10** | 0 |
| Plague | Spell | 3 | 2 | 123 | 110 | 24% | 36% | **-12** | 0 |
| Leviathan Egg | Creature | 3 | 1 | 76 | 59 | 25% | 38% | **-13** | 21 |
| Amalgamation | Creature | 4 | 1 | 17 | 17 | 35% | 48% | **-13** | 0 |
| Minimize | Spell | 3 | 2 | 67 | 65 | 22% | 42% | **-20** | 0 |
| Fated Meteor | Spell | 5 | 3 | 13 | 13 | 8% | 42% | **-34** | 220 |

## Most cast

| Card | Times cast | Damage dealt |
|---|---|---|
| Lightning Bolt | 703 | 2680 |
| Paladin's Sword | 377 | 0 |
| Soldier | 364 | 1069 |
| Counter | 358 | 0 |
| Nature's Blessing | 355 | 0 |
| Embers | 338 | 0 |
| Blood Pact | 303 | 0 |
| White Mage | 281 | 137 |
| Mana Burst | 275 | 383 |
| Warrior | 252 | 1286 |
| Fireball | 249 | 1410 |
| Archer | 239 | 1108 |
| Blue Mage | 209 | 1047 |
| Thought Reaper | 197 | 1022 |
| Knight | 182 | 1433 |
| Paladin's Shield | 174 | 0 |
| Blighted Skeleton | 173 | 510 |
| Skeleton | 172 | 1139 |
| Skeleton Mage | 168 | 44 |
| Minion | 168 | 596 |

## In a deck but never or rarely cast (under 5 times)

- Snow Storm (4 mana, in 2 decks): cast 0 times
- Graveyard (3 mana, in 1 deck): cast 2 times
- Vampiric Rite (3 mana, in 1 deck): cast 0 times
- Armored Dragon (7 mana, in 2 decks): cast 2 times
- Flaming Dragon (7 mana, in 1 deck): cast 0 times
- Wise Dragon (7 mana, in 1 deck): cast 0 times
- Ancient Dragon (7 mana, in 1 deck): cast 1 times
- Spirit Haven (4 mana, in 3 decks): cast 1 times
- Underworld Wasteland (4 mana, in 2 decks): cast 0 times
- Dragon's Den (3 mana, in 1 deck): cast 1 times
- Scorched Lands (4 mana, in 3 decks): cast 1 times
- Grand Wizard (6 mana, in 1 deck): cast 2 times
- Swamp King (6 mana, in 1 deck): cast 1 times
- Purify (2 mana, in 1 deck): cast 3 times
- Cursed Statue (6 mana, in 1 deck): cast 3 times
- Ancient Treant (5 mana, in 1 deck): cast 2 times
- Void Zone (5 mana, in 2 decks): cast 2 times
- Dragon King (7 mana, in 1 deck): cast 0 times
- Heal Force (3 mana, in 1 deck): cast 1 times
- Curse Transfer (3 mana, in 1 deck): cast 0 times

## Not in any deck (no data)

Vampire, Royal Guard, Blacksmith, Kraken's Tentacle, Leviathan, Undertow, Minotaur, Ancient Hydra, Scare, Soul Collector, Guardian Angel, Soul Offering, Soul Burst
