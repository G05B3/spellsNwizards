# Balance report: AI vs AI

1248 games: every deck against every other deck, 8 games per pairing in each seat order (16 per matchup). Same AI on both sides; responses to casts and attacks on. Fixed random seed, so a rerun gives the same games. Took 4 s.

**How games ended**: 1242 by HP, 1 by Godhood (100 HP), 0 by deck-out, 5 hit the 400-turn cap (counted as draws). 17.0 rounds on average.

**Stack**: 25719 attacks, 293 stopped by a response; 762 responses to attacks, 764 responses to casts, 665 counters.

Read with care: each deck played only 192 games, so a win rate is about ±3.5% (one standard error). The AI is simple, so a deck that needs careful play can look weaker than it is.

## Claude's reading (written by hand: `make balance` regenerates everything below but not this section)

- **The spread between decks is wide**: Human Swarm and Frost Legion win 81%, while Undead Horde (30%), Sea Kingdom (33%) and Dragon Nest (35%) lose most games. Reaper Cycling wins 4%: it has only 10 creatures, and the AI can't play a discard / cycling deck (Blood Pact never cast, Brainstorm rarely). That's mostly an AI limit, so judge that deck by playing it yourself.
- **Going first** wins 53%: fine.
- **Humans are still the strongest** after your Knight / Commander nerf: Commander +14, King +21, Knight +8, and Human Swarm beats or ties every deck.
- **Big creatures stand out** (Lich, Kraken, Wyvern, Bone Dragon, Armored Dragon +27 over 4 decks). Part of that is selection (you only get to 6+ mana in longer games, often when you're ahead), but Armored Dragon is in 4 decks, so it's the cleanest signal. The weak decks may also simply lack cheap creatures to survive until then.
- **Underperformers** (cast often, games went worse than the deck's usual): Void Staff −25 (it also locks its owner's spells), Plague −24 (5 mana for Poison), Ballista −15 (despite the 2nd-most damage of any card), Tidal Wave −14, Cursed Grove −12 (in 6 decks), Scare −12, Healing Spirit −11. Some of this can be the AI casting them at bad moments.
- **Never or rarely cast**: Dragon's Den, Fated Meteor, Curse Transfer, Realm of Oblivion, Purify, Blood Pact (0), Snow Storm (1), Void Zone (2), Spirit Haven (4) and other expensive environments. Likely an AI blind spot (it judges environments by simulating only to its next turn), so this says little about the cards themselves.
- **Attack responses happen**: 762 responses to 25,719 attacks, and 293 attacks stopped. Counter is the AI's favourite response by far (665 of 764 responses to casts).
- **No data** for the newest cards (Soul Collector, Guardian Angel, Soul Offering, Soul Burst) and a few others: they aren't in any deck.

## Decks

| Deck | Games | Win % | Win % going first | Win % going second | Draws | Avg rounds |
|---|---|---|---|---|---|---|
| Human Swarm | 192 | **81%** | 84% | 78% | 1 | 17.5 |
| Frost Legion | 192 | **81%** | 83% | 78% | 0 | 15.7 |
| Goblin Mayhem | 192 | **73%** | 75% | 71% | 0 | 14.9 |
| Arcane Menagerie | 192 | **68%** | 72% | 64% | 0 | 14.1 |
| Dragon's Hoard | 192 | **56%** | 62% | 50% | 0 | 15.2 |
| Elven Grove | 192 | **52%** | 55% | 48% | 0 | 15.7 |
| Mythic Arena | 192 | **49%** | 54% | 44% | 0 | 16.4 |
| Demon Pact | 192 | **44%** | 47% | 42% | 1 | 19.9 |
| Dragon Hatcher | 192 | **42%** | 46% | 39% | 2 | 19.6 |
| Dragon Nest | 192 | **35%** | 36% | 33% | 0 | 15.3 |
| Sea Kingdom | 192 | **33%** | 36% | 29% | 1 | 16.0 |
| Undead Horde | 192 | **30%** | 30% | 29% | 2 | 23.1 |
| Reaper Cycling | 192 | **4%** | 6% | 2% | 3 | 17.1 |

Going first wins 53% of games overall.

## Matchups

Row deck's wins out of 16 against the column deck.

|  | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| 1. Human Swarm | - | 9 | 10 | 12 | 11 | 12 | 13 | 13 | 14 | 16 | 16 | 14 | 16 |
| 2. Frost Legion | 7 | - | 9 | 14 | 13 | 13 | 12 | 14 | 15 | 14 | 15 | 14 | 15 |
| 3. Goblin Mayhem | 6 | 7 | - | 6 | 9 | 14 | 12 | 12 | 13 | 15 | 16 | 15 | 15 |
| 4. Arcane Menagerie | 4 | 2 | 10 | - | 12 | 10 | 14 | 10 | 13 | 11 | 15 | 14 | 15 |
| 5. Dragon's Hoard | 5 | 3 | 7 | 4 | - | 9 | 8 | 9 | 10 | 12 | 13 | 13 | 15 |
| 6. Elven Grove | 4 | 3 | 2 | 6 | 7 | - | 9 | 12 | 6 | 11 | 11 | 13 | 15 |
| 7. Mythic Arena | 3 | 4 | 4 | 2 | 8 | 7 | - | 9 | 10 | 11 | 8 | 12 | 16 |
| 8. Demon Pact | 3 | 2 | 4 | 6 | 7 | 4 | 7 | - | 9 | 11 | 7 | 9 | 16 |
| 9. Dragon Hatcher | 2 | 1 | 3 | 3 | 6 | 10 | 6 | 6 | - | 9 | 10 | 10 | 15 |
| 10. Dragon Nest | 0 | 2 | 1 | 5 | 4 | 5 | 5 | 5 | 7 | - | 8 | 10 | 15 |
| 11. Sea Kingdom | 0 | 1 | 0 | 1 | 3 | 5 | 8 | 9 | 6 | 8 | - | 8 | 14 |
| 12. Undead Horde | 1 | 2 | 1 | 2 | 3 | 3 | 4 | 7 | 6 | 6 | 8 | - | 14 |
| 13. Reaper Cycling | 0 | 1 | 1 | 1 | 1 | 1 | 0 | 0 | 0 | 1 | 1 | 1 | - |

## Cards: win rate when cast

For each card cast in 10+ player-games: how often the player who cast it won that game, next to the win rate of the deck(s) it was cast from. **Difference** is the useful column (sorted by it): above 0, games where the card got cast went better than that deck's usual; below 0, worse. It's a hint, not proof: a card that's only castable once you're ahead (or desperate) shifts it too, and cards in a single deck are measured against that deck only.

| Card | Type | Cost | In decks | Times cast | Player-games cast | Win % when cast | Deck's win % | Difference | Damage dealt |
|---|---|---|---|---|---|---|---|---|---|
| Lich | Creature | 8 | 1 | 16 | 16 | 75% | 30% | **+45** | 130 |
| Kraken | Creature | 6 | 1 | 18 | 18 | 78% | 33% | **+45** | 142 |
| Wyvern | Creature | 6 | 1 | 46 | 42 | 76% | 35% | **+41** | 863 |
| Sea King's Trident | Spell | 3 | 1 | 29 | 28 | 68% | 33% | **+35** | 0 |
| Bone Dragon | Creature | 6 | 2 | 60 | 58 | 64% | 31% | **+33** | 969 |
| Sea King | Creature | 5 | 1 | 43 | 37 | 65% | 33% | **+32** | 544 |
| Dragon Egg | Creature | 2 | 2 | 28 | 21 | 71% | 41% | **+30** | 6 |
| Armored Dragon | Creature | 7 | 4 | 74 | 67 | 79% | 52% | **+27** | 2095 |
| Amalgamation | Creature | 4 | 1 | 50 | 42 | 69% | 44% | **+25** | 0 |
| Minotaur | Creature | 5 | 1 | 20 | 19 | 74% | 49% | **+25** | 221 |
| Hoomus | Creature | 5 | 1 | 37 | 29 | 66% | 44% | **+21** | 346 |
| King | Creature | 5 | 4 | 43 | 40 | 92% | 72% | **+21** | 9 |
| Demonic Vex | Creature | 4 | 1 | 108 | 76 | 64% | 44% | **+20** | 1455 |
| Flame Bearer | Creature | 4 | 1 | 13 | 11 | 64% | 44% | **+19** | 102 |
| Elf General | Creature | 3 | 1 | 109 | 91 | 69% | 52% | **+18** | 458 |
| Grand Wizard | Creature | 6 | 1 | 33 | 32 | 50% | 35% | **+15** | 445 |
| Commander | Creature | 4 | 3 | 136 | 117 | 85% | 70% | **+14** | 1299 |
| Wise Dragon | Creature | 7 | 2 | 15 | 15 | 60% | 46% | **+14** | 110 |
| Brainstorm | Spell | 1 | 1 | 28 | 23 | 17% | 4% | **+13** | 0 |
| Big Goblin | Creature | 4 | 1 | 39 | 33 | 85% | 73% | **+12** | 326 |
| Flaming Dragon | Creature | 7 | 2 | 19 | 16 | 62% | 51% | **+12** | 178 |
| Paladin's Sword | Spell | 1 | 4 | 409 | 312 | 48% | 37% | **+11** | 0 |
| Skeleton | Creature | 1 | 1 | 163 | 110 | 40% | 30% | **+10** | 1189 |
| Hobgoblin | Creature | 3 | 1 | 135 | 107 | 82% | 73% | **+9** | 1452 |
| Orym, the Keen Eye | Creature | 4 | 1 | 25 | 23 | 61% | 52% | **+9** | 264 |
| Darkling | Creature | 3 | 1 | 117 | 88 | 52% | 44% | **+8** | 750 |
| Knight | Creature | 3 | 3 | 358 | 281 | 78% | 71% | **+8** | 3185 |
| Necromance | Spell | 3 | 1 | 136 | 107 | 36% | 30% | **+7** | 0 |
| Harvester Crab | Creature | 3 | 1 | 91 | 66 | 39% | 33% | **+7** | 243 |
| Dragonsbane | Spell | 2 | 1 | 77 | 68 | 41% | 35% | **+6** | 243 |
| Bloodmoon Vampire | Creature | 5 | 1 | 115 | 95 | 36% | 30% | **+6** | 689 |
| Toxic Vex | Creature | 6 | 1 | 10 | 10 | 50% | 44% | **+6** | 35 |
| Minion | Creature | 1 | 1 | 154 | 114 | 50% | 44% | **+6** | 489 |
| Ice Elemental | Creature | 2 | 2 | 292 | 226 | 59% | 54% | **+6** | 1512 |
| Electromancer | Creature | 4 | 2 | 138 | 125 | 42% | 37% | **+5** | 1388 |
| Collector Crab | Creature | 2 | 1 | 167 | 123 | 37% | 33% | **+5** | 408 |
| Azroth | Creature | 4 | 2 | 101 | 90 | 48% | 43% | **+4** | 352 |
| Skeleton Mage | Creature | 2 | 1 | 186 | 129 | 34% | 30% | **+4** | 27 |
| Antidote | Spell | 1 | 3 | 16 | 12 | 42% | 38% | **+4** | 0 |
| Fire Elemental | Creature | 2 | 2 | 309 | 236 | 57% | 53% | **+4** | 1590 |
| Deep Sea Rock | Creature | 1 | 1 | 43 | 43 | 9% | 5% | **+4** | 15 |
| Life Shield | Spell | 0 | 1 | 56 | 51 | 8% | 4% | **+4** | 0 |
| Blighted Skeleton | Creature | 2 | 1 | 164 | 124 | 33% | 30% | **+3** | 459 |
| Shoal Fish | Creature | 1 | 1 | 123 | 97 | 36% | 33% | **+3** | 529 |
| Arachna | Creature | 3 | 1 | 41 | 34 | 71% | 68% | **+3** | 0 |
| Goblin Chieftain | Creature | 3 | 1 | 76 | 66 | 76% | 73% | **+3** | 259 |
| Archer | Creature | 2 | 3 | 487 | 353 | 76% | 73% | **+3** | 2355 |
| Rebirth | Spell | 4 | 2 | 22 | 21 | 52% | 50% | **+3** | 0 |
| Counter | Spell | 2 | 9 | 668 | 567 | 44% | 42% | **+3** | 0 |
| Remora | Creature | 2 | 1 | 91 | 74 | 35% | 33% | **+2** | 169 |
| Magic Spirit | Creature | 2 | 2 | 311 | 234 | 57% | 55% | **+2** | 1942 |
| Elf Warrior | Creature | 1 | 1 | 148 | 108 | 54% | 52% | **+2** | 1258 |
| Mermaid | Creature | 3 | 1 | 88 | 72 | 35% | 33% | **+2** | 253 |
| Nullify | Spell | 2 | 2 | 61 | 53 | 19% | 17% | **+2** | 0 |
| Thought Reaper | Creature | 2 | 1 | 131 | 100 | 6% | 4% | **+2** | 615 |
| Lightning Bolt | Spell | 1 | 6 | 852 | 634 | 51% | 50% | **+2** | 3320 |
| Goblin Shaman | Creature | 2 | 1 | 160 | 118 | 75% | 73% | **+2** | 818 |
| Draining Song | Spell | 3 | 1 | 66 | 59 | 34% | 33% | **+1** | 236 |
| Shield Bearer | Creature | 3 | 2 | 278 | 198 | 28% | 27% | **+1** | 200 |
| Elf Druid | Creature | 3 | 1 | 121 | 96 | 52% | 52% | **+1** | 215 |
| Zombie | Creature | 3 | 1 | 170 | 126 | 30% | 30% | **+0** | 693 |
| Goblin Horn | Spell | 4 | 1 | 39 | 30 | 73% | 73% | **+0** | 0 |
| Warrior | Creature | 2 | 4 | 669 | 478 | 67% | 67% | **+0** | 3842 |
| Batgoyle | Creature | 3 | 1 | 109 | 87 | 68% | 68% | **+0** | 689 |
| Spear Goblin | Creature | 2 | 1 | 147 | 107 | 73% | 73% | **-0** | 882 |
| Elf Mage | Creature | 3 | 1 | 148 | 113 | 51% | 52% | **-0** | 1215 |
| Elf Monk | Creature | 3 | 1 | 54 | 41 | 51% | 52% | **-0** | 168 |
| Soldier | Creature | 1 | 5 | 832 | 603 | 67% | 68% | **-1** | 2176 |
| Mana Coiler | Creature | 3 | 1 | 117 | 96 | 67% | 68% | **-1** | 805 |
| Blue Mage | Creature | 2 | 2 | 353 | 254 | 80% | 81% | **-1** | 1841 |
| Magic Pumpkin | Creature | 3 | 3 | 379 | 281 | 33% | 35% | **-2** | 300 |
| Slime | Creature | 1 | 1 | 156 | 121 | 66% | 68% | **-2** | 367 |
| Mind Mist | Spell | 4 | 1 | 93 | 83 | 2% | 4% | **-2** | 0 |
| Goblin | Creature | 1 | 1 | 159 | 117 | 71% | 73% | **-2** | 448 |
| White Mage | Creature | 2 | 2 | 326 | 231 | 79% | 81% | **-2** | 154 |
| Elf Veteran | Creature | 3 | 1 | 84 | 65 | 49% | 52% | **-2** | 319 |
| Embers | Spell | 1 | 6 | 759 | 581 | 62% | 65% | **-3** | 0 |
| Disenchant | Spell | 2 | 5 | 44 | 44 | 34% | 37% | **-3** | 0 |
| Mana Hoarder | Creature | 3 | 2 | 243 | 190 | 62% | 65% | **-3** | 749 |
| Nature's Blessing | Spell | 2 | 4 | 616 | 442 | 62% | 65% | **-4** | 0 |
| Paladin's Shield | Artifact | 1 | 5 | 249 | 249 | 36% | 40% | **-4** | 0 |
| Blight Imp | Creature | 3 | 1 | 112 | 90 | 40% | 44% | **-4** | 200 |
| Minimize | Spell | 3 | 1 | 54 | 48 | 40% | 44% | **-5** | 0 |
| Reflecting Shield | Artifact | 3 | 2 | 64 | 64 | 31% | 36% | **-5** | 0 |
| Mana Burst | Spell | 1 | 1 | 84 | 69 | 62% | 68% | **-5** | 148 |
| Leviathan Egg | Creature | 3 | 1 | 124 | 88 | 27% | 33% | **-6** | 44 |
| Blacksmith | Creature | 3 | 1 | 79 | 75 | 39% | 44% | **-6** | 148 |
| Fireball | Spell | 3 | 2 | 135 | 112 | 37% | 42% | **-6** | 861 |
| Frostbite | Spell | 1 | 2 | 155 | 140 | 42% | 48% | **-6** | 0 |
| Undertow | Spell | 1 | 1 | 163 | 116 | 43% | 49% | **-6** | 0 |
| Thief | Creature | 3 | 1 | 101 | 71 | 75% | 81% | **-7** | 228 |
| Mana Furnace | Artifact | 1 | 1 | 61 | 61 | 61% | 68% | **-7** | 0 |
| Tidecaller | Creature | 3 | 1 | 81 | 66 | 26% | 33% | **-7** | 201 |
| Cryomancer | Creature | 4 | 2 | 113 | 100 | 30% | 38% | **-8** | 293 |
| Pyromancer | Creature | 4 | 2 | 113 | 101 | 29% | 37% | **-9** | 214 |
| Royal Guard | Creature | 2 | 1 | 141 | 100 | 40% | 49% | **-9** | 49 |
| Necromancer's Scythe | Artifact | 6 | 1 | 20 | 20 | 20% | 30% | **-10** | 0 |
| Healing Spirit | Creature | 3 | 1 | 54 | 39 | 56% | 68% | **-11** | 30 |
| Scare | Spell | 1 | 1 | 136 | 96 | 30% | 42% | **-12** | 0 |
| Cursed Grove | Environment | 3 | 6 | 152 | 152 | 40% | 52% | **-12** | 0 |
| Tidal Wave | Spell | 4 | 1 | 17 | 16 | 19% | 33% | **-14** | 0 |
| Ballista | Artifact | 1 | 2 | 161 | 161 | 42% | 57% | **-15** | 1924 |
| Plague | Spell | 5 | 2 | 131 | 108 | 13% | 37% | **-24** | 0 |
| Void Staff | Artifact | 3 | 1 | 26 | 26 | 31% | 56% | **-25** | 0 |

## Most cast

| Card | Times cast | Damage dealt |
|---|---|---|
| Lightning Bolt | 852 | 3320 |
| Soldier | 832 | 2176 |
| Embers | 759 | 0 |
| Warrior | 669 | 3842 |
| Counter | 668 | 0 |
| Nature's Blessing | 616 | 0 |
| Archer | 487 | 2355 |
| Paladin's Sword | 409 | 0 |
| Magic Pumpkin | 379 | 300 |
| Knight | 358 | 3185 |
| Blue Mage | 353 | 1841 |
| White Mage | 326 | 154 |
| Magic Spirit | 311 | 1942 |
| Fire Elemental | 309 | 1590 |
| Ice Elemental | 292 | 1512 |
| Shield Bearer | 278 | 200 |
| Paladin's Shield | 249 | 0 |
| Mana Hoarder | 243 | 749 |
| Skeleton Mage | 186 | 27 |
| Zombie | 170 | 693 |

## In a deck but never or rarely cast (under 5 times)

- Snow Storm (5 mana, in 3 decks): cast 1 times
- Vampiric Rite (3 mana, in 1 deck): cast 3 times
- Ancient Dragon (8 mana, in 2 decks): cast 4 times
- Spirit Haven (6 mana, in 4 decks): cast 4 times
- Dragon's Den (3 mana, in 2 decks): cast 0 times
- Purify (2 mana, in 1 deck): cast 0 times
- Plague Bearer (4 mana, in 1 deck): cast 3 times
- Void Zone (7 mana, in 2 decks): cast 2 times
- Heal Force (3 mana, in 1 deck): cast 3 times
- Deep Sea Kingdom (3 mana, in 1 deck): cast 1 times
- Fated Meteor (8 mana, in 1 deck): cast 0 times
- Curse Transfer (6 mana, in 1 deck): cast 0 times
- Ancient Hydra (8 mana, in 1 deck): cast 4 times
- Realm of Oblivion (3 mana, in 1 deck): cast 0 times
- Blood Pact (0 mana, in 1 deck): cast 0 times

## Not in any deck (no data)

Vampire, Blood Moon, Swamp King, Kraken's Tentacle, Leviathan, Soul Collector, Guardian Angel, Soul Offering, Soul Burst
