# Balance report: AI vs AI

720 games: every deck against every other deck, 8 games per pairing in each seat order (16 per matchup). Same AI on both sides; responses to casts and attacks on. Fixed random seed, so a rerun gives the same games. Took 4 s.

**How games ended**: 717 by HP, 3 by Godhood (100 HP), 0 by deck-out, 0 hit the 400-turn cap (counted as draws). 14.6 rounds on average.

**Stack**: 13852 attacks, 77 stopped by a response; 355 responses to attacks, 393 responses to casts, 316 counters.

Read with care: each deck played only 144 games, so a win rate is about ±3.5% (one standard error). The AI is simple, so a deck that needs careful play can look weaker than it is.

## Decks

| Deck | Games | Win % | Win % going first | Win % going second | Draws | Avg rounds |
|---|---|---|---|---|---|---|
| Goblin Mayhem | 144 | **88%** | 90% | 86% | 0 | 10.1 |
| Human Swarm | 144 | **76%** | 88% | 65% | 0 | 15.5 |
| Frost Legion | 144 | **70%** | 71% | 69% | 0 | 13.4 |
| Arcane Menagerie | 144 | **58%** | 64% | 53% | 0 | 14.2 |
| Elven Grove | 144 | **47%** | 50% | 43% | 0 | 15.2 |
| Demon Pact | 144 | **44%** | 40% | 47% | 0 | 17.0 |
| Dragon Nest | 144 | **40%** | 44% | 35% | 0 | 12.5 |
| Sea Kingdom | 144 | **35%** | 36% | 33% | 0 | 13.1 |
| Undead Horde | 144 | **24%** | 25% | 24% | 0 | 20.7 |
| Reaper Cycling | 144 | **18%** | 21% | 15% | 0 | 13.9 |

Going first wins 53% of games overall.

## Matchups

Row deck's wins out of 16 against the column deck.

|  | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 |
|---|---|---|---|---|---|---|---|---|---|---|
| 1. Goblin Mayhem | - | 12 | 15 | 10 | 16 | 14 | 15 | 13 | 16 | 16 |
| 2. Human Swarm | 4 | - | 9 | 13 | 12 | 14 | 13 | 15 | 15 | 15 |
| 3. Frost Legion | 1 | 7 | - | 14 | 13 | 14 | 13 | 12 | 13 | 14 |
| 4. Arcane Menagerie | 6 | 3 | 2 | - | 10 | 7 | 10 | 15 | 15 | 16 |
| 5. Elven Grove | 0 | 4 | 3 | 6 | - | 10 | 8 | 10 | 12 | 14 |
| 6. Demon Pact | 2 | 2 | 2 | 9 | 6 | - | 9 | 12 | 9 | 12 |
| 7. Dragon Nest | 1 | 3 | 3 | 6 | 8 | 7 | - | 8 | 11 | 10 |
| 8. Sea Kingdom | 3 | 1 | 4 | 1 | 6 | 4 | 8 | - | 10 | 13 |
| 9. Undead Horde | 0 | 1 | 3 | 1 | 4 | 7 | 5 | 6 | - | 8 |
| 10. Reaper Cycling | 0 | 1 | 2 | 0 | 2 | 4 | 6 | 3 | 8 | - |

## Cards: win rate when cast

For each card cast in 10+ player-games: how often the player who cast it won that game, next to the win rate of the deck(s) it was cast from. **Difference** is the useful column (sorted by it): above 0, games where the card got cast went better than that deck's usual; below 0, worse. It's a hint, not proof: a card that's only castable once you're ahead (or desperate) shifts it too, and cards in a single deck are measured against that deck only.

| Card | Type | Cost | In decks | Times cast | Player-games cast | Win % when cast | Deck's win % | Difference | Damage dealt |
|---|---|---|---|---|---|---|---|---|---|
| Kraken | Creature | 6 | 1 | 15 | 14 | 86% | 35% | **+51** | 130 |
| Deep Sea Kingdom | Environment | 3 | 1 | 10 | 10 | 80% | 35% | **+45** | 0 |
| Sea King | Creature | 5 | 1 | 28 | 24 | 75% | 35% | **+40** | 398 |
| Sea King's Trident | Spell | 3 | 1 | 39 | 38 | 74% | 35% | **+39** | 0 |
| Hoomus | Creature | 5 | 1 | 22 | 19 | 74% | 44% | **+30** | 233 |
| Amalgamation | Creature | 4 | 1 | 16 | 16 | 69% | 44% | **+25** | 0 |
| Wyvern | Creature | 6 | 1 | 16 | 14 | 64% | 40% | **+25** | 359 |
| Bone Dragon | Creature | 5 | 2 | 69 | 65 | 51% | 27% | **+23** | 1197 |
| Orym, the Keen Eye | Creature | 4 | 1 | 21 | 18 | 67% | 47% | **+20** | 141 |
| Toxic Vex | Creature | 6 | 1 | 14 | 13 | 62% | 44% | **+18** | 72 |
| Paladin's Sword | Spell | 1 | 4 | 312 | 227 | 64% | 47% | **+17** | 0 |
| Elf General | Creature | 3 | 1 | 75 | 64 | 62% | 47% | **+16** | 307 |
| Demonic Vex | Creature | 4 | 1 | 90 | 73 | 59% | 44% | **+15** | 1133 |
| Commander | Creature | 4 | 2 | 67 | 59 | 88% | 73% | **+15** | 655 |
| Dragon Egg | Creature | 2 | 1 | 81 | 68 | 54% | 40% | **+15** | 0 |
| Blood Pact | Spell | 0 | 4 | 194 | 183 | 66% | 52% | **+13** | 0 |
| Darkling | Creature | 3 | 1 | 107 | 83 | 57% | 44% | **+13** | 578 |
| Big Goblin | Creature | 4 | 1 | 41 | 37 | 100% | 88% | **+12** | 610 |
| Goblin Horn | Spell | 4 | 1 | 21 | 20 | 100% | 88% | **+12** | 0 |
| Amnesia | Spell | 2 | 2 | 51 | 44 | 32% | 20% | **+12** | 0 |
| King | Creature | 5 | 2 | 27 | 22 | 86% | 75% | **+12** | 0 |
| Elf Veteran | Creature | 3 | 1 | 73 | 57 | 58% | 47% | **+11** | 315 |
| Electromancer | Creature | 4 | 2 | 82 | 76 | 55% | 44% | **+11** | 804 |
| Collector Crab | Creature | 2 | 1 | 107 | 87 | 45% | 35% | **+10** | 378 |
| Elf Warrior | Creature | 1 | 1 | 109 | 82 | 56% | 47% | **+10** | 891 |
| Ice Elemental | Creature | 2 | 1 | 113 | 82 | 67% | 58% | **+9** | 442 |
| Knight | Creature | 3 | 2 | 169 | 136 | 82% | 74% | **+8** | 1499 |
| Cursed Grove | Environment | 3 | 4 | 60 | 60 | 52% | 44% | **+8** | 0 |
| Harvester Crab | Creature | 3 | 1 | 34 | 28 | 43% | 35% | **+8** | 94 |
| Minion | Creature | 1 | 1 | 104 | 78 | 51% | 44% | **+8** | 319 |
| Bloodmoon Vampire | Creature | 5 | 1 | 45 | 35 | 31% | 24% | **+7** | 309 |
| Mana Coiler | Creature | 3 | 1 | 85 | 69 | 65% | 58% | **+7** | 581 |
| Blighted Skeleton | Creature | 2 | 1 | 141 | 92 | 30% | 24% | **+6** | 381 |
| Necromance | Spell | 3 | 1 | 137 | 97 | 30% | 24% | **+6** | 0 |
| Shoal Fish | Creature | 1 | 1 | 109 | 75 | 40% | 35% | **+5** | 562 |
| Magic Pumpkin | Creature | 3 | 2 | 148 | 108 | 35% | 30% | **+5** | 441 |
| Mana Hoarder | Creature | 3 | 1 | 37 | 30 | 93% | 88% | **+5** | 149 |
| Counter | Spell | 2 | 6 | 316 | 271 | 42% | 37% | **+5** | 0 |
| Blue Mage | Creature | 2 | 2 | 216 | 167 | 78% | 74% | **+5** | 1203 |
| Magic Spirit | Creature | 2 | 1 | 105 | 78 | 63% | 58% | **+4** | 880 |
| Hobgoblin | Creature | 3 | 1 | 78 | 68 | 93% | 88% | **+4** | 1031 |
| Brainstorm | Spell | 1 | 1 | 112 | 80 | 22% | 18% | **+4** | 0 |
| Elf Mage | Creature | 3 | 1 | 98 | 79 | 51% | 47% | **+4** | 830 |
| Blight Imp | Creature | 3 | 1 | 92 | 69 | 48% | 44% | **+4** | 178 |
| Skeleton | Creature | 1 | 1 | 147 | 99 | 28% | 24% | **+4** | 984 |
| Thought Reaper | Creature | 2 | 1 | 156 | 105 | 22% | 18% | **+4** | 776 |
| Batgoyle | Creature | 3 | 1 | 73 | 58 | 62% | 58% | **+4** | 505 |
| Elf Druid | Creature | 3 | 1 | 86 | 70 | 50% | 47% | **+3** | 84 |
| Skeleton Mage | Creature | 2 | 1 | 144 | 94 | 28% | 24% | **+3** | 42 |
| Fire Elemental | Creature | 2 | 1 | 113 | 80 | 61% | 58% | **+3** | 496 |
| Lightning Bolt | Spell | 1 | 3 | 358 | 256 | 46% | 43% | **+3** | 1356 |
| Goblin Chieftain | Creature | 3 | 1 | 61 | 51 | 90% | 88% | **+2** | 273 |
| Elf Monk | Creature | 3 | 1 | 45 | 33 | 48% | 47% | **+2** | 153 |
| Warrior | Creature | 2 | 2 | 184 | 144 | 76% | 74% | **+2** | 1009 |
| Book of Wisdom | Spell | 2 | 3 | 81 | 71 | 25% | 24% | **+2** | 0 |
| Remora | Creature | 2 | 1 | 60 | 53 | 36% | 35% | **+1** | 145 |
| Archer | Creature | 2 | 2 | 198 | 152 | 74% | 73% | **+1** | 1013 |
| Frostbite | Spell | 1 | 1 | 74 | 61 | 48% | 47% | **+1** | 0 |
| Deep Sea Rock | Creature | 1 | 1 | 68 | 68 | 19% | 18% | **+1** | 24 |
| Slime | Creature | 1 | 1 | 119 | 78 | 59% | 58% | **+1** | 254 |
| Spear Goblin | Creature | 2 | 1 | 86 | 64 | 88% | 88% | **-1** | 584 |
| Soldier | Creature | 1 | 3 | 298 | 229 | 78% | 79% | **-1** | 842 |
| Flame Bearer | Creature | 4 | 1 | 29 | 28 | 43% | 44% | **-1** | 183 |
| Ballista | Artifact | 1 | 2 | 90 | 90 | 56% | 57% | **-1** | 976 |
| Fireball | Spell | 3 | 2 | 113 | 92 | 43% | 45% | **-1** | 700 |
| Paladin's Shield | Artifact | 1 | 3 | 106 | 106 | 29% | 31% | **-1** | 0 |
| White Mage | Creature | 2 | 2 | 215 | 160 | 71% | 73% | **-2** | 122 |
| Healing Spirit | Creature | 2 | 1 | 99 | 71 | 56% | 58% | **-2** | 68 |
| Mind Mist | Spell | 4 | 1 | 60 | 50 | 16% | 18% | **-2** | 0 |
| Dragonsbane | Spell | 2 | 1 | 67 | 56 | 38% | 40% | **-2** | 202 |
| Nature's Blessing | Spell | 2 | 3 | 337 | 257 | 67% | 70% | **-2** | 0 |
| Zombie | Creature | 3 | 1 | 124 | 87 | 22% | 24% | **-2** | 591 |
| Embers | Spell | 1 | 4 | 266 | 216 | 66% | 68% | **-2** | 0 |
| Thief | Creature | 3 | 1 | 56 | 44 | 73% | 76% | **-4** | 129 |
| Nullify | Spell | 2 | 2 | 34 | 26 | 19% | 23% | **-4** | 0 |
| Shield Bearer | Creature | 3 | 1 | 122 | 81 | 14% | 18% | **-4** | 66 |
| Arachna | Creature | 3 | 1 | 15 | 13 | 54% | 58% | **-4** | 0 |
| Draining Song | Spell | 2 | 1 | 48 | 47 | 30% | 35% | **-5** | 176 |
| Cryomancer | Creature | 4 | 2 | 45 | 38 | 37% | 42% | **-5** | 97 |
| Life Shield | Spell | 0 | 2 | 103 | 89 | 48% | 54% | **-5** | 0 |
| Disenchant | Spell | 2 | 3 | 15 | 15 | 27% | 32% | **-6** | 0 |
| Azroth | Creature | 4 | 1 | 44 | 37 | 38% | 44% | **-6** | 230 |
| Pyromancer | Creature | 4 | 2 | 29 | 28 | 36% | 42% | **-6** | 55 |
| Mana Furnace | Artifact | 1 | 1 | 44 | 44 | 52% | 58% | **-6** | 0 |
| Mermaid | Creature | 3 | 1 | 84 | 67 | 28% | 35% | **-6** | 146 |
| Goblin Shaman | Creature | 2 | 1 | 98 | 77 | 82% | 88% | **-6** | 782 |
| Goblin | Creature | 1 | 1 | 90 | 76 | 82% | 88% | **-7** | 353 |
| Tidecaller | Creature | 3 | 1 | 65 | 53 | 26% | 35% | **-8** | 253 |
| Reflecting Shield | Artifact | 3 | 2 | 43 | 43 | 28% | 36% | **-8** | 0 |
| Blacksmith | Creature | 3 | 1 | 29 | 29 | 34% | 44% | **-9** | 57 |
| Mana Burst | Spell | 1 | 1 | 58 | 46 | 48% | 58% | **-11** | 78 |
| Minimize | Spell | 3 | 1 | 23 | 23 | 30% | 44% | **-13** | 0 |
| Leviathan Egg | Creature | 3 | 1 | 70 | 63 | 21% | 35% | **-14** | 4 |
| Plague | Spell | 5 | 1 | 23 | 21 | 10% | 24% | **-15** | 0 |
| Void Staff | Artifact | 3 | 1 | 25 | 25 | 28% | 44% | **-16** | 0 |
| Plague Bearer | Creature | 4 | 1 | 21 | 18 | 22% | 44% | **-22** | 38 |

## Most cast

| Card | Times cast | Damage dealt |
|---|---|---|
| Lightning Bolt | 358 | 1356 |
| Nature's Blessing | 337 | 0 |
| Counter | 316 | 0 |
| Paladin's Sword | 312 | 0 |
| Soldier | 298 | 842 |
| Embers | 266 | 0 |
| Blue Mage | 216 | 1203 |
| White Mage | 215 | 122 |
| Archer | 198 | 1013 |
| Blood Pact | 194 | 0 |
| Warrior | 184 | 1009 |
| Knight | 169 | 1499 |
| Thought Reaper | 156 | 776 |
| Magic Pumpkin | 148 | 441 |
| Skeleton | 147 | 984 |
| Skeleton Mage | 144 | 42 |
| Blighted Skeleton | 141 | 381 |
| Necromance | 137 | 0 |
| Zombie | 124 | 591 |
| Shield Bearer | 122 | 66 |

## In a deck but never or rarely cast (under 5 times)

- Snow Storm (5 mana, in 1 deck): cast 0 times
- Graveyard (3 mana, in 1 deck): cast 1 times
- Vampiric Rite (3 mana, in 1 deck): cast 0 times
- Armored Dragon (7 mana, in 2 decks): cast 4 times
- Flaming Dragon (7 mana, in 1 deck): cast 0 times
- Wise Dragon (7 mana, in 1 deck): cast 0 times
- Ancient Dragon (7 mana, in 1 deck): cast 2 times
- Blood Moon (3 mana, in 1 deck): cast 1 times
- Spirit Haven (6 mana, in 2 decks): cast 2 times
- Underworld Wasteland (4 mana, in 2 decks): cast 0 times
- Dragon's Den (3 mana, in 1 deck): cast 3 times
- Scorched Lands (4 mana, in 2 decks): cast 2 times
- Swamp King (6 mana, in 1 deck): cast 1 times
- Purify (2 mana, in 1 deck): cast 2 times
- Cursed Statue (6 mana, in 1 deck): cast 4 times
- Void Zone (5 mana, in 2 decks): cast 2 times
- Dragon King (7 mana, in 1 deck): cast 1 times
- Heal Force (3 mana, in 1 deck): cast 1 times
- Fated Meteor (6 mana, in 1 deck): cast 0 times
- Curse Transfer (3 mana, in 1 deck): cast 0 times
- Realm of Oblivion (3 mana, in 1 deck): cast 4 times

## Not in any deck (no data)

Vampire, Royal Guard, Kraken's Tentacle, Leviathan, Undertow, Minotaur, Ancient Hydra, Scare, Soul Collector, Guardian Angel, Soul Offering, Soul Burst
