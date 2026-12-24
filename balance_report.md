# Balance report: AI vs AI

1056 games: every deck against every other deck, 8 games per pairing in each seat order (16 per matchup). Same AI on both sides; responses to casts and attacks on. Fixed random seed, so a rerun gives the same games. Took 7 s.

**How games ended**: 1052 by HP, 1 by Godhood (100 HP), 0 by deck-out, 3 hit the 400-turn cap (counted as draws). 14.9 rounds on average.

**Stack**: 17258 attacks, 164 stopped by a response; 641 responses to attacks, 713 responses to casts, 511 counters.

Read with care: each deck played only 176 games, so a win rate is about ±3.5% (one standard error). The AI is simple, so a deck that needs careful play can look weaker than it is.

## Decks

| Deck | Games | Win % | Win % going first | Win % going second | Draws | Avg rounds |
|---|---|---|---|---|---|---|
| Goblin Mayhem | 176 | **85%** | 88% | 82% | 0 | 10.0 |
| Arcane Menagerie | 176 | **70%** | 73% | 67% | 0 | 14.1 |
| Human Swarm | 176 | **69%** | 76% | 61% | 0 | 14.5 |
| Frost Legion | 176 | **68%** | 74% | 61% | 0 | 14.4 |
| Dragon Nest | 176 | **51%** | 61% | 40% | 0 | 11.7 |
| Undead Horde | 176 | **45%** | 41% | 49% | 0 | 19.8 |
| Burn Counters | 176 | **43%** | 42% | 44% | 3 | 19.5 |
| Elven Grove | 176 | **42%** | 44% | 40% | 0 | 15.6 |
| Demon Pact | 176 | **40%** | 42% | 39% | 0 | 16.2 |
| Sea Kingdom | 176 | **36%** | 41% | 32% | 0 | 14.6 |
| Spell Sling | 176 | **36%** | 35% | 38% | 2 | 14.2 |
| Reaper Cycling | 176 | **14%** | 17% | 10% | 1 | 14.1 |

Going first wins 53% of games overall.

## Matchups

Row deck's wins out of 16 against the column deck.

|  | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1. Goblin Mayhem | - | 10 | 11 | 13 | 13 | 14 | 13 | 15 | 15 | 15 | 14 | 16 |
| 2. Arcane Menagerie | 6 | - | 6 | 5 | 12 | 15 | 13 | 13 | 7 | 16 | 14 | 16 |
| 3. Human Swarm | 5 | 10 | - | 7 | 8 | 8 | 13 | 15 | 12 | 16 | 11 | 16 |
| 4. Frost Legion | 3 | 11 | 9 | - | 9 | 9 | 12 | 14 | 13 | 13 | 12 | 14 |
| 5. Dragon Nest | 3 | 4 | 8 | 7 | - | 13 | 4 | 10 | 9 | 9 | 11 | 11 |
| 6. Undead Horde | 2 | 1 | 8 | 7 | 3 | - | 12 | 6 | 11 | 7 | 12 | 10 |
| 7. Burn Counters | 3 | 3 | 3 | 4 | 12 | 4 | - | 5 | 11 | 9 | 8 | 14 |
| 8. Elven Grove | 1 | 3 | 1 | 2 | 6 | 10 | 11 | - | 8 | 8 | 11 | 13 |
| 9. Demon Pact | 1 | 9 | 4 | 3 | 7 | 5 | 5 | 8 | - | 9 | 4 | 16 |
| 10. Sea Kingdom | 1 | 0 | 0 | 3 | 7 | 9 | 7 | 8 | 7 | - | 9 | 13 |
| 11. Spell Sling | 2 | 2 | 5 | 4 | 5 | 4 | 6 | 5 | 12 | 7 | - | 12 |
| 12. Reaper Cycling | 0 | 0 | 0 | 2 | 5 | 6 | 1 | 3 | 0 | 3 | 4 | - |

## Cards: win rate when cast

For each card cast in 10+ player-games: how often the player who cast it won that game, next to the win rate of the deck(s) it was cast from. **Difference** is the useful column (sorted by it): above 0, games where the card got cast went better than that deck's usual; below 0, worse. It's a hint, not proof: a card that's only castable once you're ahead (or desperate) shifts it too, and cards in a single deck are measured against that deck only.

| Card | Type | Cost | In decks | Times cast | Player-games cast | Win % when cast | Deck's win % | Difference | Damage dealt |
|---|---|---|---|---|---|---|---|---|---|
| Antidote | Spell | 1 | 2 | 21 | 18 | 83% | 40% | **+43** | 0 |
| Flaming Dragon | Creature | 7 | 2 | 18 | 18 | 83% | 43% | **+40** | 501 |
| Orym, the Keen Eye | Creature | 4 | 1 | 18 | 16 | 75% | 42% | **+33** | 199 |
| Sea King's Trident | Spell | 3 | 1 | 44 | 42 | 69% | 36% | **+33** | 0 |
| Wyvern | Creature | 6 | 1 | 13 | 11 | 82% | 51% | **+31** | 380 |
| Kraken | Creature | 6 | 1 | 16 | 15 | 67% | 36% | **+30** | 78 |
| Goblin Horn | Spell | 4 | 2 | 61 | 57 | 82% | 52% | **+30** | 0 |
| Sea King | Creature | 5 | 1 | 31 | 29 | 66% | 36% | **+29** | 432 |
| Demonic Vex | Creature | 4 | 1 | 63 | 57 | 68% | 40% | **+28** | 590 |
| Hoomus | Creature | 4 | 1 | 37 | 35 | 60% | 40% | **+20** | 249 |
| Heal Force | Spell | 1 | 1 | 27 | 23 | 61% | 42% | **+19** | 0 |
| Harvester Crab | Creature | 3 | 1 | 48 | 42 | 55% | 36% | **+18** | 87 |
| Electromancer | Creature | 4 | 3 | 132 | 129 | 64% | 46% | **+18** | 868 |
| Dragonslayer | Creature | 4 | 2 | 31 | 29 | 86% | 68% | **+18** | 244 |
| Commander | Creature | 4 | 2 | 87 | 74 | 85% | 68% | **+17** | 512 |
| Elf Veteran | Creature | 3 | 1 | 89 | 67 | 58% | 42% | **+16** | 352 |
| Elf Monk | Creature | 3 | 1 | 38 | 31 | 58% | 42% | **+16** | 66 |
| Big Goblin | Creature | 4 | 1 | 24 | 23 | 100% | 85% | **+15** | 380 |
| Vampire | Creature | 3 | 1 | 96 | 82 | 60% | 45% | **+15** | 827 |
| Knight | Creature | 3 | 2 | 154 | 127 | 82% | 68% | **+14** | 1276 |
| Paladin's Sword | Spell | 1 | 4 | 377 | 295 | 56% | 43% | **+13** | 0 |
| Elf General | Creature | 3 | 1 | 95 | 78 | 54% | 42% | **+12** | 313 |
| Blood Pact | Spell | 0 | 6 | 452 | 407 | 55% | 43% | **+12** | 0 |
| Bone Dragon | Creature | 5 | 2 | 57 | 52 | 56% | 46% | **+10** | 1151 |
| Amnesia | Spell | 2 | 2 | 44 | 37 | 27% | 17% | **+10** | 0 |
| Amalgamation | Creature | 4 | 1 | 17 | 16 | 50% | 40% | **+10** | 0 |
| Necromance | Spell | 3 | 1 | 127 | 94 | 53% | 45% | **+8** | 0 |
| Azroth | Creature | 4 | 2 | 86 | 75 | 51% | 42% | **+8** | 317 |
| Collector Crab | Creature | 2 | 1 | 149 | 104 | 44% | 36% | **+8** | 380 |
| Nullify | Spell | 2 | 3 | 51 | 48 | 38% | 30% | **+7** | 0 |
| Brainstorm | Spell | 1 | 3 | 233 | 192 | 34% | 28% | **+7** | 0 |
| Bloodmoon Vampire | Creature | 5 | 1 | 41 | 33 | 52% | 45% | **+7** | 252 |
| Batgoyle | Creature | 3 | 1 | 77 | 58 | 76% | 70% | **+6** | 419 |
| Hobgoblin | Creature | 3 | 1 | 90 | 73 | 90% | 85% | **+6** | 940 |
| Mana Coiler | Creature | 3 | 1 | 105 | 82 | 76% | 70% | **+6** | 638 |
| Flame Bearer | Creature | 3 | 2 | 251 | 193 | 48% | 42% | **+6** | 1485 |
| Book of Wisdom | Spell | 2 | 3 | 55 | 55 | 38% | 33% | **+5** | 0 |
| Magic Spirit | Creature | 2 | 1 | 153 | 108 | 75% | 70% | **+5** | 1104 |
| Counter | Spell | 2 | 7 | 514 | 430 | 47% | 42% | **+5** | 0 |
| Elf Warrior | Creature | 1 | 1 | 184 | 137 | 47% | 42% | **+5** | 1088 |
| Skeleton | Creature | 1 | 1 | 191 | 130 | 49% | 45% | **+4** | 1270 |
| Goblin Chieftain | Creature | 3 | 1 | 75 | 63 | 89% | 85% | **+4** | 346 |
| Fireball | Spell | 3 | 4 | 358 | 298 | 50% | 46% | **+4** | 2046 |
| Shoal Fish | Creature | 1 | 1 | 168 | 127 | 39% | 36% | **+3** | 869 |
| Archer | Creature | 2 | 2 | 269 | 194 | 71% | 68% | **+3** | 1242 |
| Life Shield | Spell | 0 | 3 | 177 | 158 | 47% | 44% | **+3** | 0 |
| Blighted Skeleton | Creature | 2 | 1 | 163 | 115 | 48% | 45% | **+3** | 443 |
| Blight Imp | Creature | 3 | 2 | 214 | 163 | 45% | 42% | **+3** | 470 |
| Elf Druid | Creature | 3 | 1 | 112 | 85 | 45% | 42% | **+3** | 128 |
| Elf Mage | Creature | 3 | 1 | 120 | 94 | 45% | 42% | **+3** | 853 |
| Fire Elemental | Creature | 2 | 1 | 145 | 109 | 72% | 70% | **+3** | 600 |
| Warrior | Creature | 2 | 2 | 239 | 181 | 71% | 68% | **+2** | 1320 |
| Thought Reaper | Creature | 2 | 1 | 221 | 150 | 16% | 14% | **+2** | 1300 |
| Blue Mage | Creature | 2 | 2 | 267 | 204 | 71% | 68% | **+2** | 1447 |
| Realm of Oblivion | Environment | 3 | 1 | 19 | 19 | 16% | 14% | **+2** | 13 |
| Lightning Bolt | Spell | 1 | 6 | 1109 | 727 | 55% | 53% | **+2** | 4284 |
| Darkling | Creature | 3 | 1 | 125 | 97 | 42% | 40% | **+2** | 598 |
| Zombie | Creature | 3 | 1 | 137 | 97 | 46% | 45% | **+2** | 605 |
| Dragon Egg | Creature | 2 | 1 | 175 | 148 | 52% | 51% | **+1** | 4 |
| Spear Goblin | Creature | 2 | 1 | 150 | 113 | 86% | 85% | **+1** | 1356 |
| Cryomancer | Creature | 4 | 3 | 56 | 51 | 47% | 47% | **+0** | 270 |
| Soldier | Creature | 1 | 2 | 253 | 194 | 69% | 68% | **+0** | 759 |
| Reflecting Shield | Artifact | 3 | 3 | 72 | 72 | 44% | 44% | **+0** | 0 |
| Arachna | Creature | 2 | 1 | 74 | 63 | 70% | 70% | **-0** | 2 |
| Skeleton Mage | Creature | 2 | 1 | 170 | 116 | 45% | 45% | **-0** | 33 |
| Thief | Creature | 3 | 1 | 66 | 51 | 69% | 69% | **-0** | 132 |
| Ice Elemental | Creature | 2 | 1 | 143 | 105 | 70% | 70% | **-0** | 514 |
| Goblin Shaman | Creature | 2 | 1 | 127 | 98 | 84% | 85% | **-1** | 572 |
| Nature's Blessing | Spell | 2 | 3 | 375 | 285 | 62% | 63% | **-1** | 0 |
| Deep Sea Rock | Creature | 1 | 2 | 251 | 209 | 31% | 32% | **-1** | 18 |
| Ballista | Artifact | 1 | 2 | 90 | 90 | 53% | 55% | **-1** | 1048 |
| Mana Hoarder | Creature | 3 | 1 | 38 | 36 | 83% | 85% | **-1** | 204 |
| White Mage | Creature | 2 | 2 | 288 | 212 | 67% | 68% | **-2** | 132 |
| Embers | Spell | 1 | 4 | 576 | 420 | 51% | 53% | **-2** | 0 |
| Paladin's Shield | Artifact | 1 | 4 | 238 | 238 | 32% | 34% | **-2** | 0 |
| Goblin | Creature | 1 | 1 | 146 | 102 | 82% | 84% | **-2** | 612 |
| Mermaid | Creature | 3 | 1 | 124 | 87 | 34% | 36% | **-2** | 233 |
| Minion | Creature | 1 | 1 | 133 | 110 | 38% | 40% | **-2** | 476 |
| Healing Spirit | Creature | 2 | 1 | 120 | 87 | 67% | 70% | **-3** | 86 |
| Slime | Creature | 1 | 1 | 145 | 105 | 67% | 70% | **-3** | 278 |
| Mana Furnace | Artifact | 1 | 1 | 60 | 60 | 67% | 70% | **-3** | 0 |
| Mana Burst | Spell | 0 | 2 | 304 | 218 | 47% | 51% | **-3** | 419 |
| Draining Song | Spell | 2 | 1 | 80 | 69 | 32% | 36% | **-4** | 288 |
| Remora | Creature | 2 | 1 | 95 | 82 | 32% | 36% | **-5** | 147 |
| Pyromancer | Creature | 4 | 4 | 173 | 147 | 39% | 45% | **-5** | 517 |
| Fated Meteor | Spell | 5 | 4 | 17 | 16 | 38% | 43% | **-6** | 290 |
| Dragonsbane | Spell | 2 | 1 | 71 | 62 | 44% | 51% | **-7** | 195 |
| Shield Bearer | Creature | 3 | 1 | 127 | 92 | 7% | 14% | **-7** | 101 |
| Leviathan Egg | Creature | 3 | 1 | 88 | 72 | 29% | 36% | **-7** | 43 |
| Mind Mist | Spell | 4 | 1 | 55 | 48 | 6% | 14% | **-7** | 0 |
| Frostbite | Spell | 1 | 1 | 132 | 100 | 34% | 43% | **-9** | 0 |
| Magic Pumpkin | Creature | 3 | 2 | 137 | 98 | 15% | 25% | **-10** | 160 |
| Tidecaller | Creature | 3 | 1 | 66 | 53 | 26% | 36% | **-10** | 320 |
| Plague Bearer | Creature | 3 | 1 | 100 | 79 | 30% | 40% | **-10** | 217 |
| Disenchant | Spell | 2 | 3 | 15 | 15 | 20% | 32% | **-12** | 0 |
| Void Staff | Artifact | 3 | 1 | 28 | 28 | 29% | 40% | **-12** | 0 |
| Cursed Grove | Environment | 3 | 5 | 77 | 77 | 34% | 47% | **-13** | 0 |
| Blood Moon | Environment | 3 | 2 | 37 | 37 | 38% | 53% | **-15** | 373 |
| Plague | Spell | 3 | 3 | 131 | 117 | 24% | 41% | **-17** | 0 |
| Tidal Wave | Spell | 3 | 2 | 135 | 115 | 18% | 36% | **-18** | 0 |
| Minimize | Spell | 3 | 2 | 64 | 62 | 15% | 37% | **-23** | 0 |

## Most cast

| Card | Times cast | Damage dealt |
|---|---|---|
| Lightning Bolt | 1109 | 4284 |
| Embers | 576 | 0 |
| Counter | 514 | 0 |
| Blood Pact | 452 | 0 |
| Paladin's Sword | 377 | 0 |
| Nature's Blessing | 375 | 0 |
| Fireball | 358 | 2046 |
| Mana Burst | 304 | 419 |
| White Mage | 288 | 132 |
| Archer | 269 | 1242 |
| Blue Mage | 267 | 1447 |
| Soldier | 253 | 759 |
| Flame Bearer | 251 | 1485 |
| Deep Sea Rock | 251 | 18 |
| Warrior | 239 | 1320 |
| Paladin's Shield | 238 | 0 |
| Brainstorm | 233 | 0 |
| Thought Reaper | 221 | 1300 |
| Blight Imp | 214 | 470 |
| Skeleton | 191 | 1270 |

## In a deck but never or rarely cast (under 5 times)

- King (6 mana, in 2 decks): cast 2 times
- Snow Storm (4 mana, in 2 decks): cast 0 times
- Graveyard (3 mana, in 1 deck): cast 4 times
- Vampiric Rite (3 mana, in 2 decks): cast 4 times
- Armored Dragon (7 mana, in 2 decks): cast 1 times
- Wise Dragon (7 mana, in 1 deck): cast 1 times
- Ancient Dragon (7 mana, in 1 deck): cast 2 times
- Spirit Haven (4 mana, in 3 decks): cast 3 times
- Underworld Wasteland (4 mana, in 2 decks): cast 1 times
- Dragon's Den (3 mana, in 1 deck): cast 1 times
- Scorched Lands (4 mana, in 4 decks): cast 4 times
- Grand Wizard (6 mana, in 1 deck): cast 3 times
- Swamp King (6 mana, in 1 deck): cast 0 times
- Purify (2 mana, in 1 deck): cast 0 times
- Cursed Statue (6 mana, in 1 deck): cast 3 times
- Ancient Treant (5 mana, in 1 deck): cast 4 times
- Void Zone (5 mana, in 1 deck): cast 0 times
- Dragon King (7 mana, in 1 deck): cast 0 times
- Deep Sea Kingdom (3 mana, in 1 deck): cast 2 times
- Curse Transfer (3 mana, in 1 deck): cast 2 times
- Rebirth (4 mana, in 1 deck): cast 4 times

## Not in any deck (no data)

Royal Guard, Blacksmith, Kraken's Tentacle, Leviathan, Undertow, Minotaur, Ancient Hydra, Scare, Soul Collector, Guardian Angel, Soul Offering, Soul Burst
