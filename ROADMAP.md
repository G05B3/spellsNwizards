# Spells & Wizards — Roadmap

This is a rewrite of the original Windows game (`../ASCII_Card_Game`) that expands on it. The design source is **`spellsNwizards_ideas.txt`**: rules, statuses, abilities, the numbered effect list, ~120 card designs and a sample deck. The settled rules are summarized in `CLAUDE.md` → "Game rules".

Phases are ordered so that a **playable game against a simple AI** comes as early as possible. Each later phase adds mechanics, the cards that need them, and AI support for them.

Legend: `[x]` done · `[~]` partial · `[ ]` todo

---

## Already done

- [x] Card database in JSON (`src/card_info.json`, 35 cards) + `carddb` CLI to add cards
- [x] Card art for most `image_id`s, card viewer
- [x] Deck text → JSON builder, deck loading/validation, deck selection UI
- [x] Board layout (2×[artifact + 4 creatures], hand, 3 stack slots, environment slot, event log, player info)
- [x] `Player` (deck, hand, drawing), shuffling
- [x] `CardInstance` runtime state, graveyard
- [x] `cast_card` (mana check, creature/artifact/environment placement, environment overwrite), `main_phase` loop
- [~] `attack()` creature vs creature: first strike, attack immunity, vampirism

---

## Phase 0 — Fix the foundations

- [x] Makefile: `$(CLFAGS)` → `$(CFLAGS)` for `deckui` / `initialstate`.
- [ ] (Optional) `bin/`+`obj/` build layout (already in `.gitignore`).
- [x] `attack()`: dead creatures (attacker or target) are removed via `kill_creature` → `remove_card_instance` + graveyard.
- [x] `attack()`: First Strike no longer skips the counter-attack when the first strike was blocked by an immunity.
- [x] Vampirism heals `min(ATK, target HP before the hit)`.
- [x] `initial_state.c`: both decks are shuffled. It is still a temporary harness (same deck for both, no win check); Phase 2 replaces its loop.
- [x] Starting values: 20 HP, 1 mana, 5-card opening hand (`player.h`).
- [x] **Mulligan** (London, up to 2): see Phase 9.
- [x] Copy limit 3 for creatures/spells (turned on in Phase 9; `decks/test.json` rebuilt to fit).
- [x] `STATUS_DECAY` in `StatusEffect` (parsed as `"decay"`).
- [x] Races `SPIRIT`, `MANA_CREATURE`, `ROCK`. Imps are Demons (question 6).
- [x] `max_hp` on `CardInstance` (needed for Heal vs Gain HP).

## Phase 1 — Engine core: rules separated from presentation ✅

Done: `events.c/h`, `rules.c/h`, `controller.h` + `human_controller.c` / `ai_controller.c`, `renderer.c/h`, `tests/test_rules.c` (`make test`). The Makefile now builds each program from `ENTRY_SRC` + a shared `LIB_SRC`. See CLAUDE.md "Architecture".

- [x] **Controller interface**: `choose_card_to_cast`, `choose_attack`, `choose_target`. `choose_response` added in Phase 7 (artifact activation is a `CHOICE_ACTIVATE` answer of `choose_card_to_cast`).
- [x] Rule functions take explicit choices, validate legality, and only change `GameState`.
- [x] **Event bus** (`EV_CARD_DRAWN`, `EV_CARD_CAST`, `EV_CARD_ENTERED`, `EV_CARD_LEFT_BOARD`, `EV_DAMAGED`, `EV_ATTACK_DECLARED`, …), consumed by the renderer. Turn/phase/status events come with Phases 2 and 4.
- [x] **Stat pipeline**: `deal_damage` (immunities, records cause + source), `heal_creature` (capped), `gain_hp` (raises max HP), `modify_atk` (≥ 0), `damage_player`, `heal_player`, `change_mana` (≥ 0).
- [x] **Removal**: `destroy_card` / `annihilate_card`; `check_deaths()` after every action. Dead instances are kept in the graveyard with `last_damage` (cause + killer card).
- [x] **Zone moves**: `draw_cards`, `discard_card`, `add_card_to_hand` (full hand → annihilated), `return_to_hand`, `search_deck` (+ shuffle), `spawn_creature`.
- [x] Card lookup helpers for spawning "by name" / "random of race R with cost ≤ M" (done in Phase 5: `find_card_by_name`, `pick_summon`).
- [x] Graveyard snapshots + `last_fallen_creature`.
- [x] `find_targets(game, chooser, TF_* flags, exclude, ...)` with Guardian rule; `find_attack_targets`.
- [x] Keys pressed while the AI acts are no longer echoed (fixed in Phase 3).

## Phase 2 — Core turn loop ✅

Done in `turn.c/h` (turn start, draw step, phases, end of turn, game over) and `game_state.c` (`play_game` / `play_turn`). `initialstate` now plays a real game: human vs the AI stub.

- [x] Turn: **Draw step** (+1 mana except on a player's first turn; draw 1 unless the hand is full or the deck is empty) → **Main 1** → **Attack** → **Main 2** → **End**. Round counter in the round box.
- [x] At the start of each of your turns, your creatures' attacks reset to **Multiple Attacks X** (X per round, on your turn; 0 = never attacks).
- [x] Attack phase: choose an attacker, then a target (Esc goes back), repeat; `P` passes. Passes automatically if nothing can attack.
- [x] **Guardian** targeting; **direct attacks** on a player only when they control no creatures (players are selected in the info box). No counter-attack.
- [x] **First Strike**, **Vampirism** (gain HP = damage drained, only if it survives).
- [x] **Healer**: targets an ally creature (itself included) or its own player, heals by its ATK. No counter.
- [x] **Berserk X** (+X ATK per kill), **Mana Harvest** (+1 mana per kill). A killer that dies in the same exchange gets nothing.
- [x] **Mana Generation X**: stores X at the start of each of its owner's turns; the stored mana goes to the owner when it dies.
- [x] Win/lose: HP ≤ 0; decked out + empty hand + empty side → loses at any moment; both at once → draw. `EV_GAME_OVER` message.
- [x] Prompts and log say whose turn and which phase it is.
- [x] Proper end screen (`end_screen` in `menu.c`, stats from `game_stats.c`): banner, how the game ended, round, both players' stats, then Play again / New decks / Title screen.

## Phase 3 — Simple AI → **first playable milestone** ✅

`./initialstate` is a complete game: pick your deck, the AI gets a random one, play until someone wins.

- [x] `ai_controller` v1 (`ai_controller.c`): **one-move lookahead by simulation**. Every legal cast / attack is played on a copy of the GameState with no listeners, scored with `ai_evaluate()`, and the best move is taken if it gains at least `AI_MIN_GAIN`.
  - The evaluation is the AI's side minus 1.2 × the enemy's side: player HP, mana, and creature value (ATK, HP, abilities, stored mana). The 1.2 "aggression" makes it accept even trades instead of stalling.
  - Because moves go through the real rules, statuses and effects will be valued automatically once their *results* are scored (e.g. add status counters to `creature_value` in Phase 4).
  - Since Phase 5 it casts spells and picks effect targets by simulation. Environments / artifacts still have no effects (Phase 6), so it skips them.
- [x] Opponent gets a random deck; human picks theirs.
- [x] Pacing: renderer pauses on important events; the opponent's phases are announced.
- [x] Input: echo is off for the whole game (`begin_game_input`), and keys pressed while it wasn't your turn are discarded (`flush_pending_input`).
- [x] Tests: AI decisions (good/bad attacks, face, healing, casting) and AI-vs-AI games over every deck pairing. They all finish, won by HP, in ~14 rounds with no illegal actions.
- [x] Deck choice: you pick your deck, then the AI's (Esc = random).
- [x] **Card inspection**: press **I** while selecting a card (hand or board) to show it in the CARD INSPECTION box (`inspection.c`): art, type, cost, race, attack type, ATK/HP (current vs printed), attacks left, stored mana, abilities, statuses. Since Phase 5 it also shows each effect's rules text.
- [x] **Inspection mode** (after Phase 7): press **I** during any selection to get a second cursor over every card (both sides, artifacts, environment, stack, your hand). Enter inspects; I / Esc returns to the selection you were in, where you were (`selection.c` `InspectionMode`, filled by `human_controller.c`).
- [x] AI v2 (from the author's deck notes in `deck_strategies.txt`: Reaper Cycling, Sea Kingdom): turn plan (a cast is judged with the casts it pays for or sets up), Main 1 vs Main 2, hand value (dead cards, full hand), saving mana for a big card, ongoing effects and transforms valued, Invincibility where the enemy can kill. Then, after the author beat it by attacking while it passed: an empty board counts the enemy's next attacks against the player, and saving mana only happens when it's safe (turns passed with a castable creature: 14.8% → 1.5%). New AI vs the old one: ~54-55% over every deck pair; Sea Kingdom, Dragon Nest, Goblin Mayhem and Reaper Cycling gain the most. 5 AI tests.
- [ ] More AI work, a few decks at a time as the author's notes arrive (Demon Pact next). Later: look ahead to the opponent's reply; predict the opponent's responses to its own casts.

## Card coverage (as of Phase 9)

`src/card_info.json` has **138 cards**: every card of the ideas file, plus Counter, Void Staff and Reflecting Shield (Phase 7) and the author's Scare, Brainstorm, Thought Reaper, Realm of Oblivion, Soul Collector, Blood Pact, Guardian Angel, Soul Offering, Soul Burst and Life Shield. All of them work as written (interpretations listed in Phase 9 and the open questions). 117 have ASCII art; the 21 without are listed under "Claude-drawn art" in Phase 9 (plus Soul Offering and Soul Burst).

## Phase 4 — Status system ✅

Done in `status.c/h` (+ hooks in `rules.c`, `turn.c`, renderer, AI). Rules are in CLAUDE.md "Game rules".

| Status | Rule | Counts down |
|---|---|---|
| Poison X | −1 ATK & −1 HP per tick (permanent), ATK ≥ 0 | start of controller's turn |
| Burn X | 1 damage per tick | start of controller's turn |
| Regeneration X | heal 1 per tick (capped at max HP) | start of controller's turn |
| Invincibility X | no damage from anything, can't be destroyed (only annihilated); still deals damage | start of controller's turn |
| Parry X | combat damage it would take is dealt back to the hitter (reflected damage can't be parried) | start of controller's turn |
| Freeze X | can't attack or counter-attack; inflicting Burn removes all Freeze | **end** of controller's turn |
| Flinch X | can't attack, can counter-attack | **end** of controller's turn |
| Blight X | −X/−X when inflicted; **3+ counters → destroyed** (not while invincible) | never |
| Decay X | X damage at the start of **every** turn | never |

- [x] `apply_status` (stacking, immunities, Burn thaws Freeze, Blight's −X/−X), `remove_status`, `clear_statuses` (Nullify / Void Zone), `transfer_statuses` (Curse Transfer), `count_status_on_board` ("per poison counter on the board").
- [x] Ticks in `begin_turn` / `end_turn`; deaths checked after.
- [x] Combat: Freeze/Flinch can't attack (`ACTION_CANNOT_ATTACK`), frozen defenders don't counter-attack, Parry reflects, Invincibility prevents damage and destruction.
- [x] On-hit statuses (`inflicts[]`: Poison Tip, Flammable, Cold Touch, Blight Touch) on attacks *and* counter-attacks, only when the hit isn't prevented. 0-ATK creatures still inflict (Arachna). Healers inflict on the creature they heal (Elf Druid's Regeneration).
- [x] Status immunities (Flaming Dragon resists Burn).
- [x] Counters on the card face ("Po2", "Fr1"... between the cost and ATK boxes) and in inspection; log messages.
- [x] AI values statuses (`status_value`); attacks into Parry / Invincible are simulated with the real rules, so it avoids them.
- [x] 14 status tests.
- [x] Cards that only *remove* or *apply* statuses (Antidote, Purify, Nullify, Void Zone, Curse Transfer, Frostbite, Plague...): done in Phase 9.

## Phase 5 — Effects & triggers ✅

Done in `effects.c/h` (definitions in `cards.h`). Rules summary in CLAUDE.md "Game rules → Effects".

| # | Effect (params) | Used by |
|---|---|---|
| 1 | Nature's Blessing (+1 mana per own creature, +1 HP per own empty slot) | Nature's Blessing |
| 2 | +A/+B to matching creatures (target, side, `other`, race) | King |
| 3 | The card gets +A/+B per matching creature | Dragonslayer |
| 4 | Inflict status S × X (self / chosen / all / random) | Embers, Skeleton, Skeleton Mage, Armored Dragon, Bone Dragon |
| 5 | Player draws X (−1: until hand full) | Wise Dragon |
| 6 | Player discards X random cards (−1: all) | Amnesia, Mind Mist, Wise Dragon |
| 7 | Summon X by name, or random of race R with cost ≤ M (−1: fill side) | Goblin Horn, Army, Call Kin |
| 8 | Grant a standard ability | Vampiric Rite |
| 9 | X damage of type T | Lightning Bolt |

- [x] `"effects"` array in `card_info.json` (`id`, `trigger`, `target`, `side`, `other`, `race`, `amount`, `atk`, `hp`, `status`, `damage_type`, `max_cost`, `card`, `ability`, `value`); old `on_cast` / `on_death` numbers removed; `carddb --effect '<json>'`.
- [x] Triggers `on_cast`, `on_enter`, `on_death`, `turn_start`; FIFO queue resolved after each action; uid check for "itself".
- [x] Army / Call Kin converted to summon effects at load.
- [x] Targeted effects ask the controller (`choose_target` now receives the effect); no target → fizzles; spells can't be cast without a target.
- [x] AI: picks targets by nested simulation, casts spells, values cards in hand.
- [x] Effect rules text in inspection, the event log and the target prompt.
- [x] 11 effect tests; AI-vs-AI games report effects resolved.
- [x] More triggers and effect IDs: done in Phase 9 (see there).

## Phase 6 — Environments & artifacts ✅

Done in `modifiers.c/h` (passive effects, read live), `effects.c` (new triggers), `rules.c` (activation, Usage), renderer, AI.

New triggers: `any_death` (environment / artifacts, "subject" = the dead creature), `activated` (artifacts), `passive`. Environment `turn_start` fires every turn.

New effect IDs (passive), **to confirm**:

| # | Effect | Used by |
|---|---|---|
| 10 | Cards of race R cost X more / less | Dragon's Den, Spirit Haven, Underworld Wasteland |
| 11 | +X mana per turn | Spirit Haven |
| 12 | Ability A does nothing | Underworld Wasteland |
| 13 | Status rule: +X per tick / nullified / converted (Freeze X → Blight X + Freeze 1) | Scorched Lands, Snow Storm |
| 14 | Attack limit X per turn | Snow Storm |
| 15 | Ability bonus (Berserk +X for those with it; on-hit ability for those without it) | Dragon's Den, Swamp |
| 16 | Status immunity for matching creatures | Necromancer's Scythe (was Staff) |
| 17 | X+ counters of status S destroy a creature | Swamp |

Existing IDs extended: 7 summon with target `subject` (in the dead creature's slot; Graveyard), 9 damage to a player (`player` / `subject` = its owner; Blood Moon, Ballista's `or_player`).

- [x] Environments: Cursed Grove, Snow Storm, Graveyard (existing) + **new cards** Blood Moon, Spirit Haven, Underworld Wasteland, Dragon's Den, Scorched Lands, Swamp.
- [x] Artifacts: **new cards** Ballista, Paladin's Shield (activated, Usage in activations), Necromancer's Scythe (passive, Usage in turns).
- [x] Usage counters, activation (once per turn, pay mana), destroyed at 0. `CHOICE_ACTIVATE` in the main phase (human: select your artifact; AI: simulated as a move).
- [x] Board outline in the environment's colour; Usage on the card ("U5") and in inspection.
- [x] AI: environment / artifact casts judged at the start of its next turn.
- [x] 12 tests; AI-vs-AI games with these cards: no illegal actions.
- [x] **Art**: every environment and artifact has a picture now except Deep Sea Kingdom (see Phase 9).
- [x] Deferred cards, done in Phase 9: Deep Sea Kingdom, Mana Furnace, Disenchant, Blacksmith.

## Phase 7 — Casting stack & responses ✅

Rules: during the **main phases**, when **any** card is cast (creature, spell, artifact, environment), the opponent may respond with **any spell**, and the caster may respond to that response. **Max depth 3**: cast → response → counter-response. Resolve last-in, first-out. Triggered effects resolve immediately and don't use the stack (assumed, see question 10).

- [x] `StackEntry stack[3]` in `GameState` (card, caster, uid, countered, targets per effect), drawn in `stack_slots` (bottom slot = the cast card, responses above).
- [x] `cast_card` = pay → push → response window → `resolve_stack`. `Controller.choose_response`; the player is only asked when they have a spell they can cast (`has_response`). `cast_response` / `resolve_stack` are public for the AI's simulations.
- [x] **Spell targets are picked when cast** (`choose_cast_targets`) and re-checked on resolution: a target that left the board (or no longer matches) makes the effect fizzle; it doesn't move to another creature.
- [x] **Counter** (new card, ID 18): nullifies the card it responds to; the countered card goes to the graveyard (`GRAVE_COUNTERED`). It can only be cast as a response. A Counter can be countered.
- [x] **Void Staff** (new card, ID 19, Usage 3 turns): no one can cast spells (both players, as you leaned).
- [x] **Reflecting Shield** (new card, ID 20, Usage 3 turns): enemy spells aimed at you or your creatures hit their caster instead: damage effects deal their damage to the caster, every other effect (statuses, discard...) does nothing. Spells that hit "all" creatures aren't aimed, so they aren't reflected.
- [x] AI: responds by simulating each possible response against letting the stack resolve (only in the real game: inside simulations nobody responds, so the AI doesn't predict responses to its own casts).
- [x] Test decks: Counter in Frost Legion, Dragon's Hoard and Crypt of Bones; Reflecting Shield in Frost Legion; Void Staff in Dragon's Hoard.
- [x] Responses to attacks: done (see "Responses to attacks" below). Artifact activations still don't open a response window.
- [x] Art for Counter and Void Staff (Reflecting Shield is a Paladin's Shield reskin).
- [x] Spells can target players: `"players": true` on a chosen-target effect (Lightning Bolt) adds both players (filtered by `side`) to its targets, whatever is on the board. The "only an empty board" rule is for combat only.

## Phase 8 — Graphical client (window) ✅ (first version)

Goal: the game in a resizable window, so it fits any screen and cards can use picture art, keeping the terminal version.

**Approach taken** (simpler than the original plan of a new renderer + controller): the existing terminal UI runs unchanged inside the window. Everything the UI prints (text + ANSI escapes) is parsed into a 216×57 character grid, which the window draws every frame with a monospace font, scaled to the window. So the board keeps its exact layout and look, and every UI change works in both versions at once.

- [x] **raylib 5.5**, built from source by `make gui` into `third_party/` (static, no system package needed besides the X11 / GL headers). Binary `./spellsnwizards`; `./spellsnwizards --terminal` (or `./initialstate`) plays in the terminal.
- [x] `platform.h`: keys, waits and screen size go through one interface (terminal by default, the window when open). The game session moved to `session.c`, shared by both programs.
- [x] Window (`src/gui/gui.c`): stdout parser (cursor moves, 256 colours, UTF-8), font `assets/fonts/DejaVuSansMono.ttf` (free licence, `DejaVu-LICENSE.txt`), box-drawing characters drawn as lines, resizing, waits keep the window responsive, closing the window quits.
- [x] **Mouse**: hovering a selectable card or player moves the cursor, left click selects, right click inspects any card. Keyboard works as before (arrows / WASD, Enter, Esc, I, P).
- [x] **Card pictures**: `art/<card name>.png` or `art/<image_id>.png` replaces a card's ASCII art in the window (format in `art/README.md`: 6:5, any size). No picture → ASCII art.
- [x] Seen and used on screen by the author.
- [x] A clickable **PASS** button (window only, right of the HP/mana box; P still works).
- [x] Mouse in the deck selection screen: click a side deck to move to it, click the middle deck (or "ENTER: choose") to pick it, click the ESC line for Esc.
- [x] **Title screen** (`menu.c`): Play vs AI, Card browser, Rules, Quit, with keyboard and mouse. After a game you're back at the title; Esc on "Choose YOUR deck" goes back too.
- [x] **Rules screen**: pages from `assets/rules.txt` (plain text, edit freely: `# Title` starts a page, paragraphs and `- ` bullets are wrapped, long pages continue on the next one).
- [x] **Card browser**: every card with its full rules text (the inspection panel), A/D to flip, T to filter by type (moved up from Phase 9).
- [x] Terminal: a lone Esc no longer waits for (and swallows) the next key.
- [ ] Later, optionally: native drawing for parts of the board (smoother cards, animations), now that the window exists. Picture backgrounds per environment.

Art requirements (all optional: the game runs with zero images):

| Asset | Needed? | Format |
|---|---|---|
| Card picture | no: the author keeps ASCII art only (2026-12-24); the PNG support stays, unused | PNG in `art/`, about 6:5. See `art/README.md`. |
| Font | included | `assets/fonts/DejaVuSansMono.ttf` |
| Icons, frames, backgrounds | no | (drawn as text for now) |
| Sounds / music | no | WAV/OGG (the old game had a few WAVs) |

Sources: CC0 asset packs (Kenney, OpenGameArt, itch.io), pixel art (Aseprite / Piskel with a Lospec palette), commissions for key cards. AI-generated images only after checking the licence.

## Phase 9 — Content, decks & shell

- [x] **All 81 remaining ideas-file cards** ported (Humans, Goblins, Undead, Spirits, Mana Creatures, Demons, Elves, Dragons, Sea Creatures, Mythical, spells, Deep Sea Kingdom, Mana Furnace).
- [x] **New effect IDs 21–33** (`cards.h`), all parameterised except three truly unique cards:

  | # | Effect | Used by |
  |---|---|---|
  | 21 | Remove status S (or all; `keep_permanent`) | Purify, Antidote, Nullify, Void Zone |
  | 22 | Multiply status counters | (none since 2026-12-23: Plague Bearer now inflicts Blight) |
  | 23 | Heal X | Heal Force |
  | 24 | Return to owner's hand (`refund`: owner gains its cost) | Tidecaller, Tidal Wave, Undertow |
  | 25 | Transform into `card` (none: a fresh copy) | Minimize, Rebirth, Leviathan Egg |
  | 26 | Destroy / annihilate (`artifacts`: targets artifacts) | Disenchant, Grand Wizard |
  | 27 | Transfer counters (two targets, `linked`) | Curse Transfer |
  | 28 | Necromance (unique) | Necromance |
  | 29 | Search the deck by name or card type | Swamp King, Blacksmith |
  | 30 | +X Usage to your artifact | Blacksmith |
  | 31 | Add a card to your hand (`unique`) | Pyromancer, Cryomancer, Electromancer |
  | 32 | Sacrifice creatures named X for ATK (unique) | Harvester Crab |
  | 33 | Trident strike (unique, `linked`) | Sea King's Trident |

- [x] **New parameters** on any effect: `per` (multiply by a count measured on the board: creatures, status counters, enemy cards, its own ATK, your mana (`spend`), the amount gained), `if` (only when such a count is within `min`..`max`, or "it died to Decay", "it has counters"), `same_target` (Fireball, Azroth), `linked` (two-target spells), `drain`, `vs_race`/`vs_amount` (Dragonsbane), `max_cost` and `min_status` target filters (Tidal Wave, Plague), summon extras (`spawn_status`, `spawn_ability`: Ancient Hydra), and the `Inflict` ability for any on-hit status (Elf Druid: Regeneration).
- [x] **New triggers**: `creature_enters`, `atk_gained`, `hp_gained`, `status_gained` (all queued from one hook in `emit_event`, so they work in AI simulations too), `on_kill`, `any_death` on creatures, target `killer` (Zombie). A whenever-effect never sets off another one of the same trigger (two Remoras would buff each other forever).
- [x] "Each turn" effects now come **after the draw step**, as the ideas file says.
- [x] Deep Sea Kingdom: Sea creatures +1 Multiple Attacks (not those with 0), the others at most 1 attack, Burn does nothing.
- [x] **7 new decks**, all within the 3 / 1 copy limits: Sea Kingdom (from the ideas file), Undead Horde, Demon Pact, Elven Grove, Arcane Menagerie (Spirits + Mana Creatures), Dragon Nest, Mythic Arena. `test.json` left as it is (your test deck).
- [x] 18 new rule tests (635 checks with the AI-vs-AI games over all 13 decks). 1,690 AI-vs-AI games under AddressSanitizer: no memory errors, no illegal actions; 7 hit the 200-round cap (question 27).
- [x] **Music** (window): the old game's tracks, copied with the author's permission from `../ASCII_Card_Game` into `assets/audio/` (WAV, ~36 MB): Title.wav on the title screen and rules, Battle1.wav in games, CheckCards.wav in the card browser, as in the old game. `./spellsnwizards --mute` turns it off; the terminal has no music.
- [x] AI attacks are highlighted: the attacker's outline turns orange and its target (creature outline or player line) red while the attack is announced.
- [x] **Art ported from the original game** (`card_art_ported.c`): 23 cards with the same name, plus Dragon King (Dragon Lord), Mana Coiler (Mana Snake), Arachna (Mana Spider), Plague (Poison Gas), both crabs (GigaCrab; Collector Crab green with yellow eyes), and Pyromancer / Cryomancer as Electromancer reskins (red robe + embers, cyan robe + snow). Artists credited in `card_artwork.c` and in the card browser. Drawn one row lower than in the old game.
- [x] **Reskins**: Blighted Skeleton (Skeleton, darker, purple glowing `#` eye and purple cracks), Royal Guard (Knight in dark gray with a yellow plume), Demonic Vex (Toxic Vex in dark red with yellow eyes; new colour `dark_red`), Reflecting Shield (Paladin's Shield without stars, blue and red).
- [x] **The author's art proposals** (`card_art_extra.c`): Blood Moon, Fireball, Sea King's Trident, Frostbite, Shoal Fish, Dragon Egg + Leviathan Egg (one egg, two palettes, cracks added), Antidote + Purify (one vial), Underworld Wasteland, plus reskins Blight Imp (Darkling) and Healing Spirit (Magic Spirit, Y eyes). Trimmed to fit: Scorched Lands, Azroth, Mermaid (cropped), Remora (tail cut, bubbles added), Bloodmoon Vampire (Vampire reskin). Later the same day: Fireball / eggs / vials moved down, Blood Moon recoloured (new colours blood_red, crimson, dark_orange).
- [x] **Scare** (new card by the author, not in the ideas file): 1-mana spell, Flinch 1 on every enemy creature (effect 4, `side: enemy`). Art: jgs gargoyle, trimmed to 19×10.
- [x] Type colours: outlines by type (creature yellow, spell blue, artifact green); environments use their own colour (palette[0], default white).
- [x] Card browser with full rules text (done in Phase 8).
- [x] Per-environment music (see above).
- [x] Music as OGG (the author converted it), plus environment themes (the music switches from Battle1 to the environment's theme when one enters; `assets/audio/<card name slug>`) and a victory theme. Rules and the deck builder use CheckCards.
- [x] All themes are Ogg Vorbis now (the author re-exported the Opus ones); every file in `assets/audio/` decodes.
- [x] Every environment has a theme (2026-12-23: the author added Snow Storm, Scorched Lands and Realm of Oblivion as Ogg Vorbis; all three decode).
- [x] Copy limits on (3 creature / spell, 1 artifact / environment).
- [x] **In-game deck builder** (`deck_editor.c`, title menu): copies per card with [-]/[+], filters, front card, rename, save at 40 cards; keyboard and mouse (wheel scrolls).
- [x] **Godhood**: 100+ HP at the end of your own turn wins (question 27).
- [x] Dragon Egg never hatches into another Dragon Egg (a random summon never picks the summoning card).
- [x] AI stall breaker: after 6 rounds without player damage or a creature leaving the board, the AI takes its best attack even at a loss. AI-vs-AI: 1688/1690 games finish; the last 2 are AI weaknesses (it holds creatures with 100+ mana instead of casting them).
- [x] **Player name** on the title menu ("Name: …"), saved in `settings.json` (default "Player").
- [x] Art for Necromance (reaper), Necromancer's Scythe (the scythe, shortened, without the hand) and Deep Sea Rock (the author's draft).
- [x] AI: banked mana counts only up to 10 (`AI_MANA_VALUE_CAP`), and on-death effects add value (`AI_DEATH_EFFECT_WEIGHT`), so it no longer holds creatures with 100+ mana or refuses decaying eggs. AI-vs-AI over 14 decks: 195/196 games finish (was 192), 17.2 rounds on average (was 19.6).
- [x] **New cards** (author's): Brainstorm (discard hand, draw that many; measure `discarded`), Thought Reaper (trigger `card_discarded`, field `watch`; damage = its ATK per discard, balance patch), Realm of Oblivion (passive effect 34 draw-step limit + trigger `card_drawn`, not in the draw step; no theme yet). Art: Brainstorm (jgs bulb), Thought Reaper (Necromance reskin), Orym (SSt bust, cropped). Deck: Reaper Cycling.
- [x] **Claude-drawn art** (approved ideas): Slime, Tidal Wave, Minimize, Draining Song, Void Zone, Realm of Oblivion (eye in the void), Nullify (cracked rune), Counter (red X in `#`), Swamp, Dragon's Den, Spirit Haven, Void Staff, Ballista, Mana Furnace, Fated Meteor (after the Blood Moon, with Fireball flames). Reuses: Mana Burst (Fireball in blue / purple), Swamp King (Goblin Chieftain in dark green + swamp bubbles), Shield Bearer (Knight reskin: light brown, white plume). Image ids 73, 75–89. 2026-12-24, drawn with `draw_art_rows` (rows of text + a colour map; symmetric ones mirrored, so they're centred). **Approved by the author**: Plague Bearer (plague doctor's mask in miasma, id 95), Soul Offering (spirits rising from an altar, 96), Soul Burst (a soul bursting apart, 97), Ancient Treant (face in the bark, 100), Amalgamation (blob of eyes and mouths, 102), Rebirth (sprout on soil with ash, 112), Curse Transfer (curse moving between two skulls, 113), Zombie (99), Deep Sea Kingdom (castle on the sea floor, 110), Flame Bearer (an arm holding up a torch, 98), Blacksmith (hammer over an anvil, 101), Disenchant (snapped wand with crack lines, 114), Undertow (Void Zone's shape in blue, with bubbles, 111). **Drafts for review**: Elf General (a war banner with a leaf emblem, arrows in the ground, 105), Tidecaller (a conch shell rising from curling waves, 107), Ancient Hydra (three heads rising from a swamp, 109). **Still without art** (ids 103, 104, 106, 108 free): Elf Druid, Elf Warrior, Elf Veteran (the author would rather have elves themselves, or another idea; Elf Mage already uses a trim of the only archive elf, by mrf), Leviathan, and Sea King (the author: jgs King Neptune, to be added). Public ASCII art (asciiart.eu: "leave the artist's initials on the work") has no usable elf or sea serpent at card size (checked 2026-12-24).
- [x] **New cards** (author's, second batch): Soul Collector (any_death: +1 ATK to itself), Blood Pact (lose 6 HP, gain 3 mana), Guardian Angel (Mythical Creature; Guardian, immune to Poison / Burn / Blight; on enter you gain 4 HP), Soul Offering (destroy your creatures, gain their total HP; an invincible one isn't destroyed, so it doesn't count), Soul Burst (destroy target ally creature, deal its ATK of its attack type to any target), Life Shield (lose 4 HP, target creature gets Invincibility 1). New: effect **35 gain / lose mana**, target **`chosen_player`** (the caster picks a player), `hp_cost` (HP paid, `DAMAGE_HP_COST`: logged as "pays", not counted as damage dealt in the end-screen stats), `damage_type: "destroyed"`, measures `destroyed_hp` / `destroyed_atk` (what the card's destroy effect removed), effect 23 heals a player when its target is `player`. Reflected spell damage now includes `per` scaling. Art: Soul Collector and Guardian Angel (jgs, top halves), Blood Pact (gnv pentacle, two columns narrower), Life Shield (Reflecting Shield in silver with Heal Force's sparkles in lime), Minion (Minimize's figure in purple); image ids 90–94.
- [x] **Changes**: Amnesia (cost 2) and Mind Mist (cost 4) make **target player** discard (the caster can pick themselves); Book of Wisdom costs 2.
- [x] **Mulligan** (London, `MAX_MULLIGANS` 2): before the first turn each player, player one first, may shuffle the hand back and draw 5 again; once they keep, one card per mulligan goes on the bottom of the deck (`mulligan`, `put_on_bottom` in `rules.c`; `mulligan_phase` in `game_state.c`; controller `choose_mulligan` / `choose_bottom_card`; events `EV_MULLIGAN`, `EV_CARD_TO_BOTTOM`). The human gets a pop-up box in the middle of the board (`draw_popup` in `board_art.c`: what keeping / a mulligan means, mulligans left, KEEP HAND / MULLIGAN buttons; P keeps; the hand stays inspectable), removed afterwards by redrawing the screen (`render_full`). The AI mulligans a hand without a creature costing ≤ 2 (≤ 3 after one mulligan) and bottoms its dearest cards; AI with mulligans vs without: 52.4% over 6,000 games (stricter / looser rules: within noise). `make balance` mulligans too.
- [x] **Card changes** (author's): Blood Moon is now "each turn: 1 Void damage to all creatures; whenever a creature dies, all creatures get +1 ATK" (no more HP loss). Pyromancer / Cryomancer / Electromancer conjure their spell **before** the draw step (new trigger `before_draw`; nothing else moved): in AI games the conjured spell used to be lost to a full hand 75–86% of the time, now ~0–1%. Fireball can target players too (the burn only hits creatures; a `same_target` effect other than damage / healing skips a player, and its text says "the same creature"). Realm of Oblivion: on enter both players discard their hand; players with **1+** cards (was 2+) don't draw in the draw step; the 1-damage draw penalty stays.
- [x] **AI: Spell Sling** (author's notes): the AI's own HP counts non-linearly (above 10 HP a point is worth 0.8, below 10 it's worth 2), so it plays Blood Pact → Lightning Bolt → Fireball on turn 1 when healthy and no longer pays 6 HP near death (Blood Pacts leaving it at ≤ 6 HP: −35%). Win rates vs the previous AI unchanged (~50%). Tried and dropped (no effect): valuing damage to a low-HP enemy more, a hold value for Mana Burst, valuing extra mana income by the hand's needs (Spirit Haven is symmetric, so the AI still almost never casts it).
- [x] **Flame Bearer / Plague Bearer** (author, 2026-12-23: Embers + Flame Bearer made a turn-1 6/6 with Regeneration 3). Flame Bearer: Regeneration 3 at 4+ burn counters removed, now immune to Burn. Plague Bearer: "at most 3 poison counters: double all poison counters" became "Blight 1 to all other creatures" (other: on an empty board it is a 1/1, Blight 1 would kill it), and it is immune to Poison.
- [ ] Balance pass. Tool: `make balance` → `balance_report.md` (first report: 1,248 AI games, with notes at the top). The author has started (Commander / Knight 3 HP, Nullify 2 mana).
- [ ] **Lore**: a "Lore" page in the title menu (paged text from a hand-edited file, like the rules), written by the author. Later, flavor text on some cards as the lore grows (the cards' `description` field was meant for it).

## Later

- [x] **Multiplayer** (networked opponent; done 2026-12-23, not yet played by humans on two machines). Title menu → "Play online" → Host / Join. See "Multiplayer plan" below; follow-ups under "Multiplayer: next".
- [ ] Smarter AI (lookahead).

### Multiplayer plan

**Goal**: play against friends, on a local network **and over the internet**. Not for strangers: there's no anti-cheat. Linux only. Windows (Winsock) is far-future and optional.

**Approach: lockstep.** Both machines run the same `play_game` with the same decks and the same random seed, and exchange **only decisions**:
- The local player uses `human_controller`, wrapped so each choice is also sent to the peer.
- The remote player is a `remote_controller` that implements every `Controller` function by waiting for the peer's message.
- Messages are one text line per decision (as built: `C i` cast / activate / pass, `A choice attacker target`, `T i`, `R i`, `M 0|1`, `B i`; the full list is in `netplay.h`). A new `Controller` function means a new message.
- **Connection (decided 2026-12-23): direct, no server.** Plain POSIX TCP; one player hosts (listens on a fixed port, shows the address to share), the other joins by typing that address. The handshake is the session: no session codes. Over the internet: Tailscale / ZeroTier (recommended to friends: no router changes) or port forwarding. Later, optionally: "frontend" conveniences on top (e.g. copyable address, a short code encoding it, remembered recent hosts), and maybe a small relay server (`snw_relay`) with room codes. The protocol stays the same, so it can be added without touching the game. Rejected: browser-based (WebSockets / TLS in C for no gain) and NAT hole punching.
- Rejected for now: a host-authoritative server (the client only displays and sends input). It needs serialising `GameState` (card pointers → ids, graveyard, stack) after every change. Revisit only for public games or anti-cheat.

**Steps** (in order):
1. ✅ **Same results on both machines** (done 2026-12-23): `GameState.seed` / `rng` (splitmix64), `game_random`, `seed_game_random`, `fork_game_random` (AI simulations), `game_checksum`. `shuffle_deck` removed: games shuffle with `shuffle_remaining_deck`. Replay test: 11 games, every deck, checksums equal after every turn; with one `rand()` put back it fails. The original plan:
   - Replace the global `rand()` with a random generator stored in `GameState`, seeded per game. Covers deck shuffles (`shuffle_deck` in `session.c` too), random discards and summons, and `rand()` in AI simulations: those then stop disturbing the real game.
   - Look for any other source of difference (time, uninitialised memory, order that depends on pointers).
   - Add a **replay test**: record a game's seed + decisions, replay them, and check the end state is identical.
   - Useful without multiplayer too: a "seed + decisions" file reproduces a bug exactly.
2. ✅ **Network layer** (done 2026-12-23): `net.c` (TCP host / join, non-blocking connect, lines with timeouts, local addresses) and `netplay.c` (the protocol; the local controller wraps the human's and sends each decision, the remote one reads them). Neither draws.
3. ✅ **Game setup** (done):
   - **Version check**: a hash of `card_info.json` plus a protocol number. A mismatch refuses the game, so a balance patch means both players update.
   - **Decks**: exchange both deck lists by card names.
   - **Seed and order**: the host picks the seed and who goes first.
4. ✅ **Menus** (done, `online.c`; the joiner sees their own side at the bottom: `set_board_view`, set by `renderer_attach`; first player random, then alternating; end screen: both "Play again" = same decks, either "New decks" = deck selection, "Title screen" = leave):
   - Title menu → "Play online" → Host / Join (type an IP) → deck choice → waiting screen.
   - The opponent's turn plays out on screen as their decisions arrive (like the AI's turn).
   - In the window version, waiting must keep the window responsive: poll the socket while pumping frames, like `sleep_ms`.
   - The player name from `settings.json` is sent to the peer.
5. ✅ **Robustness** (done: `end_game_early`, `GAME_END_FORFEIT` / `GAME_END_DESYNC`; test `online:` forks and plays AI-vs-AI games over localhost, a forced desync and a pulled plug):
   - **Desync check**: compare a checksum of the game state every turn and stop with an error when they differ.
   - **Disconnects**: a disconnect counts as a forfeit, or as "connection lost" before the game starts.

**Multiplayer: next** (not started; ask the author first):
- [ ] Play it for real on two machines (LAN, then Tailscale) and fix what comes up.
- [x] A **Concede** option in a game (vs AI too; done 2026-12-23): Q or the window's CONCEDE button in a cast / attack / response prompt, confirmed in a pop-up (`CHOICE_CONCEDE` → `concede_game`, `GAME_END_CONCEDE`; online it is sent like any decision). Two players can still stall forever (no turn limit), but either can now concede.
- [x] Fixed (2026-12-23): about half of all first games desynced at once. The host's "who goes first" could come out as -1 (`(int)` of a 64-bit seed before `%`); now `netplay_first_player`, tested with high-bit seeds.
- [ ] A disconnect is only noticed when the game next waits for the other player (e.g. the end of your own turn).
- [ ] Conveniences from the connection decision: a copyable address, a short code for it, recent hosts.
- [ ] Maybe: reconnect after a dropped connection (replay the decisions so far), a relay server with room codes, spectators.

**Limits**:
- **Hidden information:** both machines hold the full state, so a player could read the opponent's hand from memory. Accepted between friends.
- **Internet play:** the host must forward a port on their router, or both use a virtual LAN tool (Tailscale, ZeroTier). A relay server would remove that, but it's a separate, optional project.

### Maybe (undecided)

- [x] **Responses to attacks** (settled with the author): declaring an attack puts it on the stack (an orange "Attack" card: the attacker's picture and current stats, no cost); the defender, then the attacker, may respond with spells (2 responses max); the attack resolves last and only if the attacker is still there and able to attack (Freeze / Flinch in response stop it) and the target is still there and legal. A stopped attack is used up. Damage uses the stats at resolution. Counter only counters cards, not attacks. Every attack opens a window (direct ones, each of Multiple Attacks), only for players with a castable spell. O / PASS ALL passes every response window for the rest of the turn. 5 new tests (759 checks).
- [x] Main 2 stays (spells like Soul Burst use it, and spells can now be held through combat).

---

## Open design questions

Answered so far: starting values (20 HP, 1 mana, 5 cards; +1 mana per turn), direct attacks only on an empty board, stacking, freeze/parry/invincibility, deck-out, stack depth, artifacts. Answers are recorded in CLAUDE.md "Game rules".

1. *(answered: player one starts; no +1 mana on a player's first turn)*
2. *(answered: no summoning sickness)*
3. *(answered: no mana cap; mana never goes below 0)*
4. *(answered: Void is just a third attack type; few cards will be immune to it)*
5. *(answered: Reach doesn't exist; ignore it on Arachna)*
6. *(answered: no Imp race; Imps are Demons)*
7. *(answered: Berserk is +X per kill)*
8. *(answered: Regeneration heals, capped at max HP)*
9. *(answered: Usage counts turns for passive artifacts and activations for activated ones; set per card with `"usage_type"`)*
10. *(answered: triggered effects never use the stack. A creature can still be stopped from entering by countering it while it's on the stack, so its on-enter effect never happens)*
11. *(answered: no player HP cap)*
12. *(answered: left to Claude. Kept as is: Freeze / Flinch count down at the end of their controller's turn, the rest at the start. Counting Freeze down at the start would make Freeze 1 do nothing: frozen on your turn, thawed before it could ever matter)*
13. *(answered: discard picks random cards)*
14. *(answered: Call Kin summons straight onto the board)*
15. *(answered: Army fills the side with one specific creature, like Commander's Soldiers. King is the exception: random Humans costing less than the King)*
16. *(answered: Goblin Horn fills your side with random goblins of cost ≤ 2)*
17. *(answered: kills by a creature's effect trigger its Berserk / Mana Harvest)*
18. *(answered: Skeleton ATK 2, Mind Mist costs 6; card_info.json updated)*
19. *(answered: Blood Moon costs 1 HP for now; may change later. Changed: now 1 Void damage to all creatures each turn, +1 ATK to all creatures per death)*
20. *(answered: Ballista targets enemy creatures, or the enemy player if they have none)*
21. *(answered: Void Staff blocks **all** spells, both players'; implemented in Phase 7)*
22. **New effect IDs 10–17** (Phase 6 table): OK as defined? *(Validated in play by the author, 2026-12-24: Snow Storm, Spirit Haven, Deep Sea Kingdom, Necromancer's Scythe, Underworld Wasteland's cost reduction. Still to check: the rest of Underworld Wasteland (Mana Generation / Harvest), Dragon's Den, Scorched Lands, Swamp. Scythe: Decay already on a creature stays but does nothing while it's out (test).)*
23. *(answered: Graveyard only raises a Skeleton when a **non-undead** creature dies (already how it works, `"exclude_race": "undead"`); undead will mostly carry Decay, which ends games. 360/360 AI-vs-AI games finish, including the Crypt of Bones mirror)*
24. *(answered: effect ID organisation is up to Claude, as long as cards work as written and similar effects share parameterised code, not one hard-coded effect per card)*
25. *(answered: yes; reflected damage is Void)*
26. *(answered: yes for on_cast spell effects; triggered effects (on death, "whenever X enters"...) still pick their targets when they resolve)*
27. *(answered: 100+ HP at the end of your own turn = you ascend to godhood and win)*
28. *(answered: all confirmed, except Dragon Egg can't hatch into another egg (fixed))* Interpretations in Phase 9:
    - **Tidal Wave**: "returned to target player" → every creature costing ≤ 3 (both sides) returns to its **owner's** hand.
    - **Damage types** the ideas file doesn't give: Fireball, Fated Meteor, Dragonsbane, Wyvern's ambush, Darkling, Demonic Vex, Mana Burst, Draining Song, Electromancer → Magic. Sea King's Trident → the striker's attack type.
    - **Mermaid** "every ally Sea creature gets +1/+1 when cast" → also when summoned (Kraken's Tentacles).
    - **Deep Sea Kingdom** "on cast + whenever a creature is cast" → a continuous rule while it's on the board.
    - **Elf Veteran** "gains life" → healed or gains HP.
    - **Necromance** → the fallen creature's **printed** stats and abilities (not its final ones), and the Skeleton keeps Decay 1.
    - **Dragon Egg** → a random Dragon of any cost, but not another Egg (see 28).
    - **Ancient Hydra** → the new hydra is a full Ancient Hydra (7/4 printed, with Multiple Attacks set to 1 and Poison 2); it can respawn again if it dies with counters.
    - **Grand Wizard / Tidecaller / Harvester Crab** can't target themselves.
    - **Bloodmoon Vampire** → +1 HP is gain HP (max HP rises).
