# Balance report: AI vs AI

880 games: every deck against every other deck, 8 games per pairing in each seat order (16 per matchup). Same AI on both sides; responses to casts and attacks on. Fixed random seed, so a rerun gives the same games. Took 6 s.

**How games ended**: 878 by HP, 0 by Godhood (100 HP), 0 by deck-out, 2 hit the 400-turn cap (counted as draws). 14.6 rounds on average.

**Stack**: 15632 attacks, 126 stopped by a response; 430 responses to attacks, 503 responses to casts, 358 counters.

Read with care: each deck played only 160 games, so a win rate is about ±3.5% (one standard error). The AI is simple, so a deck that needs careful play can look weaker than it is.

## Decks

| Deck | Games | Win % | Win % going first | Win % going second | Draws | Avg rounds |
|---|---|---|---|---|---|---|
| Goblin Mayhem | 160 | **87%** | 91% | 82% | 0 | 10.0 |
| Frost Legion | 160 | **68%** | 71% | 65% | 0 | 13.8 |
| Human Swarm | 160 | **67%** | 74% | 60% | 0 | 15.0 |
| Arcane Menagerie | 160 | **66%** | 69% | 64% | 0 | 13.3 |
| Dragon Nest | 160 | **50%** | 50% | 50% | 0 | 11.5 |
| Demon Pact | 160 | **46%** | 50% | 42% | 0 | 16.1 |
| Spell Sling | 160 | **44%** | 50% | 39% | 1 | 12.3 |
| Elven Grove | 160 | **41%** | 42% | 39% | 0 | 14.8 |
| Sea Kingdom | 160 | **36%** | 39% | 34% | 1 | 16.1 |
| Undead Horde | 160 | **32%** | 32% | 32% | 1 | 22.3 |
| Reaper Cycling | 160 | **11%** | 11% | 10% | 1 | 15.7 |

Going first wins 53% of games overall.

## Matchups

Row deck's wins out of 16 against the column deck.

|  | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1. Goblin Mayhem | - | 12 | 13 | 10 | 16 | 16 | 13 | 15 | 14 | 14 | 16 |
| 2. Frost Legion | 4 | - | 6 | 10 | 8 | 14 | 13 | 14 | 14 | 12 | 14 |
| 3. Human Swarm | 3 | 10 | - | 8 | 9 | 12 | 12 | 13 | 13 | 12 | 15 |
| 4. Arcane Menagerie | 6 | 6 | 8 | - | 11 | 7 | 10 | 12 | 16 | 14 | 16 |
| 5. Dragon Nest | 0 | 8 | 7 | 5 | - | 7 | 11 | 10 | 8 | 11 | 13 |
| 6. Demon Pact | 0 | 2 | 4 | 9 | 9 | - | 6 | 9 | 14 | 6 | 15 |
| 7. Spell Sling | 3 | 3 | 4 | 6 | 5 | 10 | - | 11 | 9 | 6 | 14 |
| 8. Elven Grove | 1 | 2 | 3 | 4 | 6 | 7 | 5 | - | 8 | 15 | 14 |
| 9. Sea Kingdom | 2 | 2 | 3 | 0 | 8 | 2 | 7 | 8 | - | 11 | 15 |
| 10. Undead Horde | 2 | 4 | 4 | 2 | 5 | 10 | 9 | 1 | 5 | - | 10 |
| 11. Reaper Cycling | 0 | 2 | 1 | 0 | 3 | 1 | 2 | 2 | 0 | 6 | - |

## Cards: win rate when cast

For each card cast in 10+ player-games: how often the player who cast it won that game, next to the win rate of the deck(s) it was cast from. **Difference** is the useful column (sorted by it): above 0, games where the card got cast went better than that deck's usual; below 0, worse. It's a hint, not proof: a card that's only castable once you're ahead (or desperate) shifts it too, and cards in a single deck are measured against that deck only.

| Card | Type | Cost | In decks | Times cast | Player-games cast | Win % when cast | Deck's win % | Difference | Damage dealt |
|---|---|---|---|---|---|---|---|---|---|
| Kraken | Creature | 6 | 1 | 11 | 11 | 82% | 36% | **+46** | 67 |
| Sea King | Creature | 5 | 1 | 32 | 31 | 68% | 36% | **+31** | 529 |
| Sea King's Trident | Spell | 3 | 1 | 36 | 31 | 68% | 36% | **+31** | 0 |
| Hoomus | Creature | 5 | 1 | 23 | 22 | 77% | 46% | **+31** | 197 |
| Goblin Horn | Spell | 4 | 2 | 55 | 52 | 85% | 57% | **+28** | 0 |
| Antidote | Spell | 1 | 2 | 19 | 19 | 63% | 39% | **+25** | 0 |
| Orym, the Keen Eye | Creature | 4 | 1 | 15 | 14 | 64% | 41% | **+24** | 187 |
| Bone Dragon | Creature | 5 | 2 | 69 | 63 | 57% | 35% | **+22** | 1252 |
| Electromancer | Creature | 4 | 3 | 137 | 127 | 68% | 48% | **+20** | 972 |
| Demonic Vex | Creature | 4 | 1 | 80 | 69 | 65% | 46% | **+19** | 1049 |
| Commander | Creature | 4 | 2 | 70 | 62 | 84% | 67% | **+16** | 558 |
| Elf Monk | Creature | 3 | 1 | 39 | 32 | 53% | 41% | **+12** | 115 |
| Knight | Creature | 3 | 2 | 183 | 146 | 79% | 68% | **+12** | 1509 |
| Ice Elemental | Creature | 2 | 1 | 116 | 87 | 78% | 66% | **+12** | 564 |
| Mana Coiler | Creature | 3 | 1 | 96 | 77 | 78% | 66% | **+12** | 679 |
| Blood Pact | Spell | 0 | 5 | 335 | 307 | 58% | 47% | **+11** | 0 |
| Elf Veteran | Creature | 3 | 1 | 90 | 62 | 52% | 41% | **+11** | 397 |
| Dragonslayer | Creature | 4 | 2 | 30 | 23 | 78% | 68% | **+11** | 250 |
| Bloodmoon Vampire | Creature | 5 | 1 | 52 | 40 | 42% | 32% | **+10** | 191 |
| Big Goblin | Creature | 4 | 1 | 31 | 28 | 96% | 87% | **+10** | 417 |
| Darkling | Creature | 3 | 1 | 132 | 95 | 56% | 46% | **+10** | 843 |
| Amnesia | Spell | 2 | 2 | 54 | 42 | 24% | 14% | **+10** | 0 |
| Paladin's Sword | Spell | 1 | 4 | 351 | 267 | 51% | 42% | **+9** | 0 |
| Mana Hoarder | Creature | 3 | 1 | 30 | 24 | 96% | 87% | **+9** | 117 |
| Thief | Creature | 3 | 1 | 62 | 49 | 76% | 67% | **+9** | 97 |
| Elf General | Creature | 3 | 1 | 66 | 57 | 49% | 41% | **+8** | 160 |
| Plague Bearer | Creature | 4 | 1 | 23 | 19 | 53% | 46% | **+6** | 45 |
| Archer | Creature | 2 | 2 | 255 | 196 | 73% | 67% | **+6** | 1216 |
| Harvester Crab | Creature | 3 | 1 | 38 | 34 | 41% | 36% | **+5** | 100 |
| Necromance | Spell | 3 | 1 | 129 | 89 | 37% | 32% | **+5** | 0 |
| Elf Druid | Creature | 3 | 1 | 83 | 62 | 45% | 41% | **+5** | 149 |
| Elf Mage | Creature | 3 | 1 | 127 | 100 | 45% | 41% | **+4** | 847 |
| Magic Spirit | Creature | 2 | 1 | 129 | 102 | 71% | 66% | **+4** | 952 |
| Mana Furnace | Artifact | 1 | 1 | 44 | 44 | 70% | 66% | **+4** | 0 |
| Dragon Egg | Creature | 2 | 1 | 162 | 135 | 54% | 50% | **+4** | 12 |
| Shoal Fish | Creature | 1 | 1 | 154 | 107 | 40% | 36% | **+4** | 704 |
| Flame Bearer | Creature | 4 | 1 | 33 | 28 | 50% | 46% | **+4** | 135 |
| Book of Wisdom | Spell | 2 | 3 | 84 | 69 | 29% | 26% | **+3** | 0 |
| Minion | Creature | 1 | 1 | 171 | 121 | 50% | 46% | **+3** | 555 |
| Skeleton Mage | Creature | 2 | 1 | 157 | 112 | 36% | 32% | **+3** | 42 |
| Warrior | Creature | 2 | 2 | 231 | 180 | 71% | 67% | **+3** | 1241 |
| Skeleton | Creature | 1 | 1 | 183 | 118 | 36% | 32% | **+3** | 1063 |
| Frostbite | Spell | 1 | 1 | 96 | 75 | 45% | 42% | **+3** | 0 |
| Healing Spirit | Creature | 2 | 1 | 121 | 84 | 69% | 66% | **+3** | 58 |
| Zombie | Creature | 3 | 1 | 156 | 105 | 35% | 32% | **+3** | 667 |
| Spear Goblin | Creature | 2 | 1 | 124 | 86 | 90% | 87% | **+3** | 977 |
| Counter | Spell | 2 | 6 | 359 | 294 | 39% | 36% | **+3** | 0 |
| Hobgoblin | Creature | 3 | 1 | 89 | 76 | 89% | 87% | **+3** | 1037 |
| Azroth | Creature | 4 | 1 | 51 | 41 | 49% | 46% | **+3** | 151 |
| Lightning Bolt | Spell | 1 | 4 | 693 | 418 | 50% | 48% | **+2** | 2656 |
| Brainstorm | Spell | 1 | 2 | 174 | 128 | 27% | 25% | **+2** | 0 |
| Collector Crab | Creature | 2 | 1 | 146 | 106 | 39% | 36% | **+2** | 396 |
| Goblin Chieftain | Creature | 3 | 1 | 51 | 46 | 89% | 87% | **+2** | 241 |
| Elf Warrior | Creature | 1 | 1 | 159 | 112 | 43% | 41% | **+2** | 1089 |
| Thought Reaper | Creature | 2 | 1 | 200 | 128 | 12% | 11% | **+2** | 972 |
| Blue Mage | Creature | 2 | 2 | 207 | 156 | 69% | 67% | **+2** | 1050 |
| Pyromancer | Creature | 4 | 3 | 62 | 57 | 51% | 49% | **+2** | 186 |
| Slime | Creature | 1 | 1 | 138 | 99 | 68% | 66% | **+1** | 279 |
| Reflecting Shield | Artifact | 3 | 2 | 35 | 35 | 31% | 30% | **+1** | 0 |
| Nature's Blessing | Spell | 2 | 3 | 357 | 275 | 65% | 64% | **+1** | 0 |
| Blighted Skeleton | Creature | 2 | 1 | 174 | 116 | 33% | 32% | **+0** | 492 |
| Soldier | Creature | 1 | 3 | 361 | 276 | 75% | 74% | **+0** | 1020 |
| Mermaid | Creature | 3 | 1 | 91 | 74 | 36% | 36% | **+0** | 246 |
| White Mage | Creature | 2 | 2 | 255 | 193 | 67% | 67% | **-0** | 119 |
| Shield Bearer | Creature | 3 | 1 | 142 | 97 | 10% | 11% | **-0** | 100 |
| Batgoyle | Creature | 3 | 1 | 43 | 38 | 66% | 66% | **-0** | 211 |
| Cursed Grove | Environment | 3 | 5 | 86 | 86 | 40% | 40% | **-1** | 0 |
| Fire Elemental | Creature | 2 | 1 | 112 | 87 | 66% | 66% | **-1** | 528 |
| Amalgamation | Creature | 4 | 1 | 13 | 11 | 45% | 46% | **-1** | 0 |
| Draining Song | Spell | 2 | 1 | 78 | 68 | 35% | 36% | **-1** | 284 |
| Fireball | Spell | 3 | 3 | 238 | 209 | 49% | 50% | **-1** | 1368 |
| Embers | Spell | 1 | 4 | 334 | 258 | 62% | 63% | **-1** | 0 |
| Remora | Creature | 2 | 1 | 103 | 86 | 35% | 36% | **-1** | 250 |
| Blight Imp | Creature | 3 | 1 | 109 | 87 | 45% | 46% | **-1** | 213 |
| Mana Burst | Spell | 0 | 2 | 248 | 180 | 52% | 54% | **-2** | 342 |
| Goblin Shaman | Creature | 2 | 1 | 124 | 93 | 85% | 87% | **-2** | 940 |
| Life Shield | Spell | 0 | 2 | 124 | 114 | 47% | 49% | **-2** | 0 |
| Arachna | Creature | 2 | 1 | 90 | 79 | 63% | 66% | **-3** | 0 |
| Magic Pumpkin | Creature | 3 | 2 | 141 | 93 | 17% | 20% | **-3** | 222 |
| Deep Sea Rock | Creature | 1 | 1 | 72 | 72 | 8% | 11% | **-3** | 9 |
| Goblin | Creature | 1 | 1 | 128 | 100 | 83% | 86% | **-3** | 519 |
| Nullify | Spell | 2 | 2 | 28 | 23 | 13% | 17% | **-4** | 0 |
| Paladin's Shield | Artifact | 1 | 3 | 145 | 145 | 25% | 29% | **-4** | 0 |
| Realm of Oblivion | Environment | 3 | 1 | 15 | 15 | 7% | 11% | **-4** | 10 |
| Ballista | Artifact | 1 | 2 | 77 | 77 | 55% | 59% | **-4** | 894 |
| Dragonsbane | Spell | 2 | 1 | 65 | 58 | 45% | 50% | **-5** | 186 |
| Cryomancer | Creature | 4 | 3 | 52 | 43 | 42% | 48% | **-6** | 346 |
| Tidal Wave | Spell | 3 | 2 | 126 | 107 | 36% | 41% | **-6** | 0 |
| Mind Mist | Spell | 4 | 1 | 70 | 57 | 2% | 11% | **-9** | 0 |
| Plague | Spell | 5 | 2 | 31 | 30 | 23% | 34% | **-10** | 0 |
| Leviathan Egg | Creature | 3 | 1 | 80 | 63 | 25% | 36% | **-11** | 59 |
| Void Staff | Artifact | 3 | 1 | 34 | 34 | 35% | 46% | **-11** | 0 |
| Disenchant | Spell | 2 | 3 | 15 | 15 | 20% | 33% | **-13** | 0 |
| Tidecaller | Creature | 3 | 1 | 62 | 47 | 21% | 36% | **-15** | 193 |
| Blood Moon | Environment | 3 | 1 | 10 | 10 | 50% | 68% | **-18** | 123 |
| Minimize | Spell | 3 | 2 | 65 | 61 | 15% | 45% | **-31** | 0 |

## Most cast

| Card | Times cast | Damage dealt |
|---|---|---|
| Lightning Bolt | 693 | 2656 |
| Soldier | 361 | 1020 |
| Counter | 359 | 0 |
| Nature's Blessing | 357 | 0 |
| Paladin's Sword | 351 | 0 |
| Blood Pact | 335 | 0 |
| Embers | 334 | 0 |
| White Mage | 255 | 119 |
| Archer | 255 | 1216 |
| Mana Burst | 248 | 342 |
| Fireball | 238 | 1368 |
| Warrior | 231 | 1241 |
| Blue Mage | 207 | 1050 |
| Thought Reaper | 200 | 972 |
| Knight | 183 | 1509 |
| Skeleton | 183 | 1063 |
| Blighted Skeleton | 174 | 492 |
| Brainstorm | 174 | 0 |
| Minion | 171 | 555 |
| Dragon Egg | 162 | 12 |

## In a deck but never or rarely cast (under 5 times)

- King (5 mana, in 2 decks): cast 3 times
- Snow Storm (4 mana, in 2 decks): cast 0 times
- Graveyard (3 mana, in 1 deck): cast 1 times
- Vampiric Rite (3 mana, in 1 deck): cast 0 times
- Armored Dragon (7 mana, in 2 decks): cast 1 times
- Flaming Dragon (7 mana, in 1 deck): cast 0 times
- Wise Dragon (7 mana, in 1 deck): cast 0 times
- Ancient Dragon (7 mana, in 1 deck): cast 1 times
- Spirit Haven (4 mana, in 3 decks): cast 4 times
- Underworld Wasteland (4 mana, in 2 decks): cast 1 times
- Dragon's Den (3 mana, in 1 deck): cast 1 times
- Scorched Lands (4 mana, in 3 decks): cast 1 times
- Grand Wizard (6 mana, in 1 deck): cast 3 times
- Swamp King (6 mana, in 1 deck): cast 1 times
- Purify (2 mana, in 1 deck): cast 1 times
- Cursed Statue (6 mana, in 1 deck): cast 1 times
- Ancient Treant (5 mana, in 1 deck): cast 4 times
- Void Zone (5 mana, in 2 decks): cast 1 times
- Dragon King (7 mana, in 1 deck): cast 0 times
- Heal Force (3 mana, in 1 deck): cast 3 times
- Fated Meteor (6 mana, in 3 decks): cast 4 times
- Curse Transfer (3 mana, in 1 deck): cast 1 times
- Rebirth (4 mana, in 1 deck): cast 3 times

## Not in any deck (no data)

Vampire, Royal Guard, Blacksmith, Kraken's Tentacle, Leviathan, Undertow, Minotaur, Ancient Hydra, Scare, Soul Collector, Guardian Angel, Soul Offering, Soul Burst
