# Balance report: AI vs AI

880 games: every deck against every other deck, 8 games per pairing in each seat order (16 per matchup). Same AI on both sides; responses to casts and attacks on. Fixed random seed, so a rerun gives the same games. Took 9 s.

**How games ended**: 878 by HP, 0 by Godhood (100 HP), 1 by deck-out, 1 hit the 400-turn cap (counted as draws). 14.7 rounds on average.

**Stack**: 15565 attacks, 156 stopped by a response; 478 responses to attacks, 551 responses to casts, 383 counters.

Read with care: each deck played only 160 games, so a win rate is about ±3.5% (one standard error). The AI is simple, so a deck that needs careful play can look weaker than it is.

## Decks

| Deck | Games | Win % | Win % going first | Win % going second | Draws | Avg rounds |
|---|---|---|---|---|---|---|
| Goblin Mayhem | 160 | **84%** | 88% | 80% | 0 | 9.3 |
| Human Swarm | 160 | **74%** | 75% | 72% | 0 | 15.6 |
| Frost Legion | 160 | **69%** | 71% | 68% | 0 | 15.7 |
| Arcane Menagerie | 160 | **66%** | 71% | 60% | 0 | 14.4 |
| Dragon Nest | 160 | **53%** | 58% | 49% | 0 | 11.3 |
| Demon Pact | 160 | **46%** | 50% | 41% | 1 | 17.5 |
| Elven Grove | 160 | **44%** | 46% | 42% | 0 | 15.8 |
| Sea Kingdom | 160 | **38%** | 41% | 35% | 0 | 15.0 |
| Spell Sling | 160 | **34%** | 42% | 26% | 0 | 12.4 |
| Undead Horde | 160 | **26%** | 31% | 21% | 0 | 19.3 |
| Reaper Cycling | 160 | **15%** | 20% | 10% | 1 | 15.3 |

Going first wins 54% of games overall.

## Matchups

Row deck's wins out of 16 against the column deck.

|  | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 1. Goblin Mayhem | - | 9 | 13 | 10 | 15 | 14 | 14 | 16 | 11 | 16 | 16 |
| 2. Human Swarm | 7 | - | 9 | 14 | 9 | 12 | 13 | 14 | 13 | 13 | 14 |
| 3. Frost Legion | 3 | 7 | - | 12 | 9 | 14 | 13 | 13 | 11 | 14 | 15 |
| 4. Arcane Menagerie | 6 | 2 | 4 | - | 10 | 11 | 12 | 16 | 14 | 16 | 14 |
| 5. Dragon Nest | 1 | 7 | 7 | 6 | - | 7 | 11 | 7 | 15 | 13 | 11 |
| 6. Demon Pact | 2 | 4 | 2 | 5 | 9 | - | 9 | 14 | 8 | 6 | 14 |
| 7. Elven Grove | 2 | 3 | 3 | 4 | 5 | 7 | - | 9 | 9 | 15 | 14 |
| 8. Sea Kingdom | 0 | 2 | 3 | 0 | 9 | 2 | 7 | - | 13 | 13 | 12 |
| 9. Spell Sling | 5 | 3 | 5 | 2 | 1 | 8 | 7 | 3 | - | 8 | 13 |
| 10. Undead Horde | 0 | 3 | 2 | 0 | 3 | 10 | 1 | 3 | 8 | - | 12 |
| 11. Reaper Cycling | 0 | 2 | 1 | 2 | 5 | 1 | 2 | 4 | 3 | 4 | - |

## Cards: win rate when cast

For each card cast in 10+ player-games: how often the player who cast it won that game, next to the win rate of the deck(s) it was cast from. **Difference** is the useful column (sorted by it): above 0, games where the card got cast went better than that deck's usual; below 0, worse. It's a hint, not proof: a card that's only castable once you're ahead (or desperate) shifts it too, and cards in a single deck are measured against that deck only.

| Card | Type | Cost | In decks | Times cast | Player-games cast | Win % when cast | Deck's win % | Difference | Damage dealt |
|---|---|---|---|---|---|---|---|---|---|
| Kraken | Creature | 6 | 1 | 14 | 11 | 91% | 38% | **+53** | 80 |
| Sea King's Trident | Spell | 3 | 1 | 39 | 33 | 79% | 38% | **+41** | 0 |
| Orym, the Keen Eye | Creature | 4 | 1 | 14 | 13 | 85% | 44% | **+40** | 177 |
| Sea King | Creature | 5 | 1 | 34 | 30 | 73% | 38% | **+35** | 434 |
| Goblin Horn | Spell | 4 | 2 | 55 | 52 | 87% | 54% | **+32** | 0 |
| Demonic Vex | Creature | 4 | 1 | 77 | 64 | 77% | 46% | **+31** | 774 |
| Amalgamation | Creature | 4 | 1 | 12 | 12 | 75% | 46% | **+29** | 0 |
| Bone Dragon | Creature | 5 | 2 | 61 | 55 | 56% | 30% | **+27** | 1233 |
| Hoomus | Creature | 4 | 1 | 30 | 28 | 71% | 46% | **+26** | 220 |
| Antidote | Spell | 1 | 2 | 15 | 15 | 67% | 41% | **+25** | 0 |
| Electromancer | Creature | 4 | 3 | 129 | 122 | 71% | 47% | **+24** | 830 |
| Amnesia | Spell | 2 | 2 | 41 | 34 | 41% | 17% | **+24** | 0 |
| Elf Veteran | Creature | 3 | 1 | 72 | 60 | 62% | 44% | **+17** | 313 |
| Blood Pact | Spell | 0 | 5 | 321 | 291 | 59% | 44% | **+16** | 0 |
| Paladin's Sword | Spell | 1 | 4 | 346 | 267 | 59% | 44% | **+15** | 0 |
| Elf Monk | Creature | 3 | 1 | 45 | 34 | 59% | 44% | **+14** | 133 |
| Elf General | Creature | 3 | 1 | 96 | 74 | 57% | 44% | **+12** | 343 |
| Dragonslayer | Creature | 4 | 2 | 43 | 36 | 83% | 71% | **+12** | 336 |
| Big Goblin | Creature | 4 | 1 | 26 | 25 | 96% | 84% | **+12** | 427 |
| Book of Wisdom | Spell | 2 | 3 | 79 | 68 | 35% | 24% | **+12** | 0 |
| Harvester Crab | Creature | 3 | 1 | 46 | 37 | 49% | 38% | **+11** | 61 |
| Knight | Creature | 3 | 2 | 194 | 157 | 82% | 72% | **+10** | 1711 |
| Hobgoblin | Creature | 3 | 1 | 77 | 67 | 94% | 84% | **+10** | 980 |
| Commander | Creature | 4 | 2 | 86 | 71 | 82% | 72% | **+10** | 496 |
| Brainstorm | Spell | 1 | 2 | 163 | 127 | 32% | 22% | **+10** | 0 |
| Mana Coiler | Creature | 3 | 1 | 92 | 69 | 75% | 66% | **+10** | 570 |
| Necromancer's Scythe | Artifact | 6 | 1 | 14 | 14 | 36% | 26% | **+9** | 0 |
| Collector Crab | Creature | 2 | 1 | 142 | 103 | 47% | 38% | **+8** | 373 |
| Goblin Chieftain | Creature | 3 | 1 | 60 | 52 | 90% | 84% | **+7** | 307 |
| Void Staff | Artifact | 3 | 1 | 25 | 25 | 52% | 46% | **+6** | 0 |
| Realm of Oblivion | Environment | 3 | 1 | 19 | 19 | 21% | 15% | **+6** | 11 |
| Zombie | Creature | 3 | 1 | 102 | 78 | 32% | 26% | **+6** | 484 |
| Shoal Fish | Creature | 1 | 1 | 149 | 110 | 44% | 38% | **+6** | 779 |
| Fire Elemental | Creature | 2 | 1 | 118 | 90 | 71% | 66% | **+5** | 574 |
| Darkling | Creature | 3 | 1 | 129 | 95 | 51% | 46% | **+5** | 667 |
| Elf Mage | Creature | 3 | 1 | 111 | 84 | 49% | 44% | **+4** | 790 |
| Cursed Grove | Environment | 3 | 5 | 75 | 75 | 44% | 40% | **+4** | 0 |
| Skeleton | Creature | 1 | 1 | 154 | 112 | 30% | 26% | **+4** | 933 |
| Batgoyle | Creature | 3 | 1 | 60 | 49 | 69% | 66% | **+4** | 334 |
| Magic Spirit | Creature | 2 | 1 | 139 | 100 | 69% | 66% | **+3** | 922 |
| Dragon Egg | Creature | 2 | 1 | 156 | 131 | 56% | 53% | **+3** | 8 |
| Thought Reaper | Creature | 2 | 1 | 209 | 131 | 18% | 15% | **+3** | 1117 |
| Heal Force | Spell | 1 | 1 | 22 | 21 | 48% | 44% | **+3** | 0 |
| Warrior | Creature | 2 | 2 | 254 | 193 | 75% | 72% | **+3** | 1365 |
| Ice Elemental | Creature | 2 | 1 | 134 | 99 | 69% | 66% | **+3** | 574 |
| Disenchant | Spell | 2 | 3 | 18 | 18 | 39% | 36% | **+3** | 0 |
| Skeleton Mage | Creature | 2 | 1 | 159 | 106 | 29% | 26% | **+3** | 66 |
| Mermaid | Creature | 3 | 1 | 99 | 78 | 41% | 38% | **+3** | 204 |
| Minion | Creature | 1 | 1 | 106 | 93 | 48% | 46% | **+3** | 443 |
| Blue Mage | Creature | 2 | 2 | 224 | 179 | 74% | 72% | **+3** | 1173 |
| Counter | Spell | 2 | 6 | 384 | 316 | 41% | 39% | **+3** | 0 |
| Lightning Bolt | Spell | 1 | 5 | 852 | 540 | 54% | 51% | **+3** | 3316 |
| Thief | Creature | 3 | 1 | 62 | 46 | 76% | 74% | **+2** | 106 |
| Flame Bearer | Creature | 3 | 1 | 89 | 71 | 48% | 46% | **+2** | 477 |
| Paladin's Shield | Artifact | 1 | 3 | 152 | 152 | 31% | 29% | **+2** | 0 |
| Elf Warrior | Creature | 1 | 1 | 174 | 122 | 46% | 44% | **+2** | 1060 |
| Blighted Skeleton | Creature | 2 | 1 | 160 | 109 | 28% | 26% | **+1** | 415 |
| Archer | Creature | 2 | 2 | 274 | 199 | 73% | 72% | **+1** | 1241 |
| Fireball | Spell | 3 | 3 | 249 | 200 | 48% | 47% | **+1** | 1368 |
| Necromance | Spell | 3 | 1 | 100 | 73 | 27% | 26% | **+1** | 0 |
| Arachna | Creature | 2 | 1 | 80 | 72 | 67% | 66% | **+1** | 0 |
| Elf Druid | Creature | 3 | 1 | 94 | 71 | 45% | 44% | **+1** | 108 |
| Mana Hoarder | Creature | 3 | 1 | 26 | 25 | 84% | 84% | **+0** | 123 |
| Shield Bearer | Creature | 3 | 1 | 127 | 81 | 15% | 15% | **-0** | 85 |
| Slime | Creature | 1 | 1 | 128 | 92 | 65% | 66% | **-0** | 275 |
| White Mage | Creature | 2 | 2 | 261 | 191 | 71% | 72% | **-0** | 122 |
| Life Shield | Spell | 0 | 2 | 121 | 107 | 48% | 48% | **-1** | 0 |
| Azroth | Creature | 4 | 1 | 20 | 18 | 44% | 46% | **-1** | 78 |
| Spear Goblin | Creature | 2 | 1 | 112 | 86 | 83% | 84% | **-1** | 1081 |
| Bloodmoon Vampire | Creature | 5 | 1 | 45 | 36 | 25% | 26% | **-1** | 225 |
| Healing Spirit | Creature | 2 | 1 | 110 | 81 | 64% | 66% | **-1** | 78 |
| Remora | Creature | 2 | 1 | 80 | 71 | 37% | 38% | **-2** | 168 |
| Tidecaller | Creature | 3 | 1 | 67 | 52 | 37% | 38% | **-2** | 281 |
| Deep Sea Rock | Creature | 1 | 1 | 78 | 78 | 14% | 16% | **-2** | 12 |
| Nature's Blessing | Spell | 2 | 3 | 364 | 267 | 64% | 66% | **-2** | 0 |
| Cryomancer | Creature | 4 | 3 | 42 | 35 | 46% | 48% | **-2** | 213 |
| Ballista | Artifact | 1 | 2 | 77 | 77 | 56% | 58% | **-2** | 864 |
| Soldier | Creature | 1 | 2 | 234 | 179 | 69% | 72% | **-3** | 643 |
| Nullify | Spell | 2 | 2 | 40 | 31 | 16% | 19% | **-3** | 0 |
| Magic Pumpkin | Creature | 3 | 2 | 147 | 95 | 20% | 23% | **-3** | 313 |
| Reflecting Shield | Artifact | 3 | 2 | 43 | 43 | 42% | 45% | **-3** | 0 |
| Frostbite | Spell | 1 | 1 | 132 | 94 | 41% | 45% | **-4** | 0 |
| Goblin | Creature | 1 | 1 | 125 | 92 | 79% | 84% | **-4** | 542 |
| Blight Imp | Creature | 3 | 1 | 88 | 68 | 41% | 46% | **-4** | 217 |
| Mind Mist | Spell | 4 | 1 | 55 | 48 | 10% | 15% | **-5** | 0 |
| Goblin Shaman | Creature | 2 | 1 | 109 | 79 | 78% | 83% | **-5** | 597 |
| Embers | Spell | 1 | 3 | 372 | 279 | 56% | 61% | **-5** | 0 |
| Draining Song | Spell | 2 | 1 | 84 | 71 | 32% | 38% | **-6** | 328 |
| Mana Burst | Spell | 0 | 2 | 260 | 185 | 41% | 48% | **-6** | 358 |
| Pyromancer | Creature | 4 | 3 | 89 | 81 | 38% | 45% | **-7** | 278 |
| Fated Meteor | Spell | 5 | 3 | 12 | 12 | 33% | 40% | **-7** | 180 |
| Minimize | Spell | 3 | 2 | 67 | 63 | 30% | 38% | **-7** | 0 |
| Plague Bearer | Creature | 3 | 1 | 78 | 63 | 37% | 46% | **-9** | 170 |
| Blood Moon | Environment | 3 | 1 | 20 | 20 | 60% | 69% | **-9** | 301 |
| Mana Furnace | Artifact | 1 | 1 | 57 | 57 | 53% | 66% | **-13** | 0 |
| Plague | Spell | 3 | 3 | 147 | 134 | 19% | 32% | **-14** | 0 |
| Dragonsbane | Spell | 2 | 1 | 52 | 47 | 38% | 53% | **-15** | 150 |
| Leviathan Egg | Creature | 3 | 1 | 80 | 59 | 20% | 38% | **-18** | 45 |
| Tidal Wave | Spell | 3 | 2 | 124 | 106 | 17% | 36% | **-19** | 0 |

## Most cast

| Card | Times cast | Damage dealt |
|---|---|---|
| Lightning Bolt | 852 | 3316 |
| Counter | 384 | 0 |
| Embers | 372 | 0 |
| Nature's Blessing | 364 | 0 |
| Paladin's Sword | 346 | 0 |
| Blood Pact | 321 | 0 |
| Archer | 274 | 1241 |
| White Mage | 261 | 122 |
| Mana Burst | 260 | 358 |
| Warrior | 254 | 1365 |
| Fireball | 249 | 1368 |
| Soldier | 234 | 643 |
| Blue Mage | 224 | 1173 |
| Thought Reaper | 209 | 1117 |
| Knight | 194 | 1711 |
| Elf Warrior | 174 | 1060 |
| Brainstorm | 163 | 0 |
| Blighted Skeleton | 160 | 415 |
| Skeleton Mage | 159 | 66 |
| Dragon Egg | 156 | 8 |

## In a deck but never or rarely cast (under 5 times)

- King (6 mana, in 2 decks): cast 3 times
- Snow Storm (4 mana, in 2 decks): cast 0 times
- Vampiric Rite (3 mana, in 1 deck): cast 0 times
- Armored Dragon (7 mana, in 2 decks): cast 0 times
- Flaming Dragon (7 mana, in 1 deck): cast 0 times
- Wise Dragon (7 mana, in 1 deck): cast 0 times
- Ancient Dragon (7 mana, in 1 deck): cast 2 times
- Spirit Haven (4 mana, in 3 decks): cast 2 times
- Underworld Wasteland (4 mana, in 2 decks): cast 0 times
- Dragon's Den (3 mana, in 1 deck): cast 1 times
- Scorched Lands (4 mana, in 3 decks): cast 3 times
- Grand Wizard (6 mana, in 1 deck): cast 3 times
- Swamp King (6 mana, in 1 deck): cast 1 times
- Purify (2 mana, in 1 deck): cast 1 times
- Ancient Treant (5 mana, in 1 deck): cast 2 times
- Void Zone (5 mana, in 1 deck): cast 1 times
- Dragon King (7 mana, in 1 deck): cast 0 times
- Curse Transfer (3 mana, in 1 deck): cast 0 times
- Rebirth (4 mana, in 1 deck): cast 4 times

## Not in any deck (no data)

Vampire, Royal Guard, Blacksmith, Kraken's Tentacle, Leviathan, Undertow, Minotaur, Ancient Hydra, Scare, Soul Collector, Guardian Angel, Soul Offering, Soul Burst
