# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Overview

Spells & Wizards is a two-player card game written in C11 that renders entirely in the terminal using 256-color ANSI escapes and UTF-8 box drawing. It targets Linux (termios, `ioctl`, `unistd.h`). There are no external dependencies besides the vendored `src/cJSON.c`. There is no linter. Rule tests live in `tests/`.

It is a rewrite and expansion of the author's earlier Windows-only version at `../ASCII_Card_Game` (read-only reference). That version has `snw.h`, `pr.c` (turn loop and combat), `cards.c` (card stats, art and the `TriggerEffect` switch) and `snwtitle.c` (title screen), and was built with `Z_Compiler.bat`. Use it for the original card ideas and rules. Do not copy its structure: it relies on globals, `short` flags and `conio`.

**`spellsNwizards_ideas.txt` is the design source**: rules, statuses, abilities, the numbered effect list (the `[n]` after "On cast" refers to it; **the list is incomplete**, so new effect IDs are expected), ~120 card designs (only some are in `card_info.json` yet) and a sample deck. When implementing a card, use its text there; when it disagrees with `card_info.json`, ask.

**`ROADMAP.md` is the plan**: phases, what's done, and open design questions. Check it before starting a feature, and tick items off / move answered questions into "Game rules" below as work lands.

## Build & run

All binaries are built at the repo root by the Makefile (`make` builds all; `make clean` removes them). **Every program must be run from the repo root**: paths like `src/card_info.json` and `decks/` are hard-coded relative paths.

| Target | Binary | Entry point | Purpose |
|---|---|---|---|
| `carddb` | `./carddb` | `create_cards.c` | CLI that appends a card to `src/card_info.json` (`-a/--add_card NAME`, `-i`, `-p`, `--atk`, `--hp`, `--cost`, `-at`, `-ct`, `-r`, `--abilities`, `--effect '<json>'` (repeatable, see the Effects comment in `cards.h`)) |
| `card_viewer` | `./card_viewer` (`make run`) | `card_viewer.c` | Draws every card in the database |
| `deck_builder` | `./deck_builder <deck.txt>` | `deck_builder.c` | Converts a text deck list (see `test_deck.txt`: `name:`, `front_card:`, then `Nx Card Name` lines) into a JSON deck |
| `board_viewer` | `./board_viewer` | `board_viewer.c` | Renders the empty board |
| `deckui` | `./deckui` | `deck_ui.c` | Interactive deck selection screen |
| `initialstate` | `./initialstate` | `initial_state.c` → `session.c` | The game in the terminal: pick your deck and the AI's, play until someone wins |
| `spellsnwizards` | `./spellsnwizards` (`make gui`) | `src/gui/main.c` → `session.c` | **The game in a window** (raylib). `--terminal` plays in the terminal instead |
| `test` | `make test` | `tests/test_rules.c` | Headless rule tests (no renderer). One binary: `ONLY=<text> ./tests/test_rules` runs only the tests whose name contains `<text>` |
| `balance` | `make balance` | `tests/balance.c` | AI-vs-AI games between every pair of decks (fixed seed, `GAMES_PER_PAIR`); writes `balance_report.md` (deck win rates, matchups, per-card win rate vs its deck's) |

Every `src/*.c` file without a `main()` is shared (`LIB_SRC`) and linked into each program and the tests automatically. **A new file containing `main()` must be added to `ENTRY_SRC`** in the Makefile. `carddb` and `deck_builder` link only the card loader.

**Window version**: `make gui` downloads raylib 5.5 into `third_party/` (gitignored) the first time and builds it statically; building raylib needs the X11 / OpenGL headers: `sudo apt install libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libgl-dev` (extra include paths can go in `RAYLIB_MAKE_FLAGS="CUSTOM_CFLAGS=-I..."`). Only `spellsnwizards` compiles `src/gui/`; everything else builds without raylib. It needs `assets/fonts/DejaVuSansMono.ttf` and reads card pictures from `art/` (see `art/README.md`).

## Architecture

The game is split into **rules** (state changes only) and **presentation** (drawing, input), joined by **events** and **controllers**:

```
controllers (human_controller.c / ai_controller.c)  -- decide what to do
        |  choose_card_to_cast / choose_attack / choose_target
game_state.c  play_game / play_turn / main_phase / attack_phase  -- ask controller, call rules
turn.c   begin_turn, set_phase, end_turn, check_game_over     -- turn structure (rules only)
        |
rules.c  cast_card, attack, deal_damage, draw_cards...  -- change GameState, emit events
        |  emit_event
events.c  -> listeners: renderer.c (draw + log + pause)
effects.c  triggered card effects: queued by rules.c / turn.c, resolved after each action
```

**Rules for working in this code:**
- **`rules.c` never draws, prints, sleeps or reads input.** The AI, the tests and a future network player all use it. Screen output belongs in `renderer.c`'s event listener, and input belongs in `human_controller.c`.
- **Never edit `hp`, `atk`, `mana`, hand or board slots directly** from game code. Use the `rules.h` functions (`deal_damage`, `heal_creature`, `gain_hp`, `modify_atk`, `change_mana`, `destroy_card` / `annihilate_card`, `draw_cards`, `add_card_to_hand`, `return_to_hand`, `spawn_creature`, …). They enforce the rules (immunities, max HP, ATK ≥ 0, full hand → annihilated) and emit the events the renderer and future triggers depend on. Tests are the exception, setting up state by hand.
- Damage doesn't remove creatures. Call `check_deaths()` after a complete action (`cast_card` and `attack` already do). Removed instances are stored as snapshots in the graveyard, including `last_damage`: cause and source card (the killer).
- `rules.c` validates legality itself: `attack()` rejects illegal targets, including the Guardian rule. Controllers only pick, so a buggy AI can't cheat.
- New kinds of player decisions → new function pointer in `Controller` (`controller.h`), implemented in both controllers.
- New game happenings → new `EventType` in `events.h` (document which fields it uses), emitted from `rules.c`, handled in `renderer.c`.
- **Never use `rand()` in game code.** Everything random in a game (shuffles, random discards / summons / targets) uses `game_random(game, n)`, the game's own generator (`GameState.rng`, seeded once per game with `seed_game_random`; `game.seed` reproduces a game). The same seed + the same decisions always give the same game: multiplayer (lockstep) and the replay test (`test_replay_same_game`) rely on it. AI simulations fork the stream (`fork_game_random` in `begin_simulation`), so they can't foresee real random outcomes. `game_checksum()` hashes the state by values and card names (never raw memory).
- Player index == board side: `PLAYER_ONE`/`PLAYER_SIDE` = 0 (bottom, hand shown), `PLAYER_TWO`/`OPPONENT_SIDE` = 1.
- Hooks for later phases are marked in comments as `Phase N:` (e.g. Invincibility in `destroy_card`/`deal_damage`, the stack in `cast_card`).

Modules:

- **`access.c/h`** – terminal primitives: `Color` enum (xterm-256 indices), cursor movement, card dimensions (`CLENGTH`, `CHEIGHT`), box-drawing glyph macros, `draw*` helpers, terminal size via `ioctl`.
- **`cards.c/h`** – immutable `Card` definitions and `CardDatabase` (`load_cards`, `get_card`). Parses `src/card_info.json`. Ability strings in JSON (`"Healer"`, `"First Strike"`, `"Multiple Attacks"`, `"Poison Tip"`, `"Call Kin"`, `"Army"`, `"Status Immunity"`, …) are mapped to struct fields in `parse_ability`; card type / attack type / status / race names are matched case-insensitively in the `parse_*` helpers. Adding a new ability or status means updating the `Card` struct, `parse_ability`, and the mirrored runtime fields in `CardInstance`.
- **`card_artwork.c/h`** – draws a card frame and its picture. Art is hand-coded per card: `draw_image` switches on `card->image_id`, so a new card's `image_id` needs a matching `case` there. `color_palette` from JSON feeds the art colors (one picture can serve several cards with different palettes, e.g. the crabs). `art_credit()` holds the ASCII artists' credits (shown in the card browser): keep it up to date when art by someone else is added. **`card_art_ported.c/h`** – pictures ported from the original game (image ids 27–53), generated from the old `cards.c` with each colour moved into the palette; **edited by hand since** (the author's tweaks), so don't regenerate it. **`card_art_extra.c/h`** – art the author chose or designed (`ascii_art_proposal.txt`, image ids 54+), plus pictures Claude drew from approved ideas (ids 75–89, 95–102, 105, 107, 109–114) and trims of proposals (90–94). Reskins that draw an older picture and add to it (Swamp King) live in `card_artwork.c` next to the picture they reuse.
- **`deck.c/h`** – `Deck` (array of `Card*` pointers into the database, duplicates = copies) and `DeckDatabase`; loads every `.json` in `decks/`, validating against the rules in `deck.h` (`DECK_SIZE` 40, per-type copy limits). Also contains the interactive deck picker.
- **`board_art.c/h`** – static board layout: `BoardPosition` arrays for board slots (`[side][slot]`, slot 0 = artifact, 1–4 = creatures), hand slots, stack slots, environment slot (filled in by `draw_board`, so call it first); one-line event log (`write_event`), player info panel, and `draw_popup` (a titled box centred on the board, e.g. the mulligan choice; nothing under it is saved, so remove it with `render_full`).
- **`board_state.c/h`** – `CardInstance` (runtime copy of a `Card`: stats, `max_hp`, `owner`, abilities, status counters, immunities, `last_damage`), `SlotRef`, `DamageInfo`, `BoardState`, and the shared graveyard of `GraveyardEntry` snapshots (`last_fallen_creature`).
- **`player.c/h`** – `Player` (hp, mana, `Deck`, hand, `deck_position` draw index); starting values `PLAYER_STARTING_HP/MANA`, `OPENING_HAND_SIZE`.
- **`game_state.c/h`** – `GameState` (players, board, `card_db`, `controllers[2]`, event listeners, turn tracking: `current_player`, `phase`, `round`, `game_over`, `winner`, the random generator `seed` / `rng`), the game / phase loops, `game_random` and `game_checksum`.
- **`turn.c/h`** – turn structure: `start_game`, `begin_turn` (attacks reset, Mana Generation, draw step), `set_phase`, `end_turn`, `check_game_over`.
- **`effects.c/h`** – card effects (rules only), including cast-time targets (`choose_cast_targets`), Counter and spell reflection. `Effect` definitions (ID, trigger, target, parameters) live in `cards.h` and are parsed from each card's `"effects"` array; Army / Call Kin are converted into summon effects at load. Triggers (`on_cast`, `on_enter`, `on_death`, `turn_start`) push `PendingEffect`s onto `GameState.pending`; `resolve_pending_effects()` runs them FIFO (checking deaths after each) at the end of `cast_card`, `attack`, `begin_turn`, `end_turn`. A new effect = new `EffectId` + a case in `apply_effect` + text in `describe_effect`. CardInstance `uid` tells a waiting effect whether "itself" is still on the board.
- **`modifiers.c/h`** – passive effects of the environment and artifacts (trigger `passive`, effect IDs 10–17): `effective_cost`, `extra_mana_income`, `effective_attacks`, `effective_berserk`, `effective_inflict`, `effective_mana_generation/harvest`, `status_blocked/active`, `status_tick_bonus`, `status_conversion`, `status_death_threshold`, `spells_locked`, `spell_reflector`. Nothing is stored on creatures: rules code must read these instead of the raw `CardInstance` fields (e.g. `effective_attacks` rather than `multiple_attacks`), so a modifier ends the moment its card leaves the board.
- **`status.c/h`** – statuses: apply / remove / clear / transfer, on-hit infliction, turn ticks (rules only).
- **`inspection.c/h`** – the CARD INSPECTION box. Pressing I during any `select_target` opens inspection mode (`selection.c` `InspectionMode`; `human_controller.c` sets it in `prompt()` with every card on the board, the environment, the stack and the hand); Enter inspects, I / Esc returns to the interrupted selection.
- **`events.c/h`**, **`rules.c/h`**, **`controller.h`** + **`human_controller.c`** / **`ai_controller.c`**, **`renderer.c/h`** – see above.
- **`selection.c/h`** – generic WASD/arrow-key/mouse cursor over `SelectionOption`s (keys from `platform.h`); returns index, `SELECT_CANCEL` (Esc), or `SELECT_PASS` (P). Only `human_controller.c` should use it during a game.
- **`platform.h`** (implemented in `access.c`), **`session.c/h`** (title menu loop → deck selection → game → end screen → again / new decks / title; shared by both programs), **`src/gui/`** (window) – see "Terminal or window" below.
- **`deck_editor.c/h`** – the in-game deck builder (title menu → "Deck builder"): pick a deck or a new one, set copies per card (limits from `deck_copy_limit`), front card, name; saves with `save_deck` to the deck's own file or `decks/<slug>.json`, only at exactly 40 cards, then reloads the deck database.
- **`settings.c/h`** – the player's own settings, kept in `settings.json` at the repo root (gitignored): the player name (`player_name`, `set_player_name`; default "Player", up to 16 characters), set from the title menu, and the last address joined online (`last_join_address`).
- **Online play** (lockstep; plan and status in ROADMAP.md "Multiplayer plan"): **`net.c/h`** – TCP, one text line per message (host / join on `NET_DEFAULT_PORT` 7878, non-blocking connect, reads with a timeout, local addresses); **`netplay.c/h`** – the protocol (handshake with `NETPLAY_VERSION` + a checksum of `card_info.json`, deck exchange by card names, the host's seed / first player, every decision, `SUM` checksums after the mulligans and every turn, `NEXT` after a game, `BYE`) and its two controllers: `netplay_local_controller` wraps the human's and sends each answer, `netplay_remote_controller` reads the other player's. Both draw nothing: the UI waits through `NetGame.wait`. **`online.c/h`** – the menus (host screen with this machine's addresses, join with an address field, waiting screens, the match loop). Host = PLAYER_ONE, joiner = PLAYER_TWO on both machines; each draws its own side at the bottom (`set_board_view` in `board_art.c`, set by `renderer_attach` from its viewer). **A new `Controller` function needs a new message in `netplay.c`** (local + remote), or online games desync. A lost connection ends a game with `end_game_early(..., GAME_END_FORFEIT)`, different checksums with `GAME_END_DESYNC`.
- **`game_stats.c/h`** – end-of-game numbers (damage dealt, creatures destroyed, cards cast, HP healed, biggest hit, card with the most damage), collected by an event listener attached in `session.c` (`game_stats_attach`); AI simulations have no listeners, so they're never counted.
- **`menu.c/h`** – full-screen UI outside a game: `title_menu` (each item list remembers its own cursor), `edit_player_name` / `edit_text` (a text field), `message_screen` / `show_message`, `end_screen` (VICTORY / DEFEAT / DRAW banner, how it ended, both players' stats; Play again (same decks) / New decks / Title screen), `show_rules` (paged text from `assets/rules.txt`, which is meant to be edited by hand: keep it in sync when rules change) and `card_browser` (reuses `inspect_card` by moving `inspection_slot`). Keyboard + mouse.

**AI (`ai_controller.c`)**: environment / artifact casts are judged by playing the simulation forward to the start of the AI's next turn (`score_next_turn`), since they work over time. For each legal move it plays the move on a copy of the GameState (`listener_count = 0`, so nothing is drawn), scores the copy with `ai_evaluate()`, and takes the best move above `AI_MIN_GAIN`. When a new mechanic lands, make `creature_value` / `side_value` score its results (status counters, artifacts...). Otherwise the AI will ignore it. **Turn plan** (`plan_rest_of_phase`): a main-phase cast is scored together with the casts it makes possible in the same phase (Blood Pact → Thought Reaper → Brainstorm), and in Main 1 the AI passes to Main 2 when casting after its attacks scores clearly better (`better_after_attacks`). Both only for the real decision, not inside simulations. The evaluation also counts: hand cards (spells with no target are worth half, a full hand loses its next draw), saving mana for the dearest playable card in hand (`saving_value`, only with creatures on the board and no real threat), an empty board (the enemy's attacks hit the player next turn: `AI_EXPOSED_SHARE`), its own HP non-linearly (points above `AI_LOW_HP` 10 are worth `AI_HIGH_HP_SHARE` 0.8, points below it double: it pays life for tempo when healthy, never near death), ongoing effects on creatures (each turn / "whenever"; Thought Reaper's scales with its ATK), progress towards a transform (Leviathan Egg), and Invincibility by how much the enemy could hit for. Mulligan: a hand without a creature costing ≤ 2 (≤ 3 after one mulligan) goes back; the dearest cards go to the bottom. **`deck_strategies.txt`** holds the author's notes on how each deck should play: turn them into general rules (never deck-specific code), with an AI test per behaviour (`tests/test_rules.c`, "ai:" tests). To measure an AI change, play the new AI against a copy of the old one over every deck pair (both seats), not just `make balance`, and also count the turns it passes with a castable creature: the old AI never punishes passivity, a human does. Never call UI code from the AI. Simulations nest (a simulated cast asks the AI for an effect target, which it picks by simulating each target): always pair `begin_simulation()` with `end_simulation()`. Inside a simulation both players are AI-controlled, so the human is never prompted.

**Terminal input**: `session.c` wraps the game in `begin_game_input()` / `end_game_input()` (echo and line buffering off). Human choices call `flush_pending_input()` first, so keys pressed during the AI's turn are discarded.

**Terminal or window (`platform.h`)**: all UI code draws by printing text and ANSI escapes to stdout, and gets keys / waits / the screen size from `platform.h` (`read_key`, `poll_key` (no wait; in the window it also draws a frame, so waiting loops stay responsive), `sleep_ms`, `flush_pending_input`, `get_terminal_size`). Never call `getchar`, `usleep` or `read` directly in UI code. In the window (`src/gui/gui.c`), stdout is replaced (glibc `fopencookie`) by a parser that fills a 216×57 character grid, drawn every frame with a monospace font scaled to the window; box-drawing characters are drawn as lines; mouse hover / left click / right click arrive as `INPUT_MOUSE_*` keys handled in `selection.c` (and in `menu.c` / the deck selector). The window-only PASS and CONCEDE buttons (`draw_pass_button` / `draw_concede_button` in `board_art.c`, drawn by `render_full` when `platform_is_graphical()`) turn a click into P / Q in `selection.c` (Q only counts where `allow_concede(true)`). `card_artwork.c` calls `mark_art()` for each card's picture area; the window draws `art/<card name>.png` or `art/<image_id>.png` there if present. The window code can't include `access.h` (its `Color` clashes with raylib's).

**Casting stack** (`rules.c`: `cast_card` → `push_cast` → `run_responses` → `resolve_stack`; `GameState.stack`, `MAX_STACK_DEPTH` 3): every cast and every attack (`attack` → `push_attack`) goes through it, including in tests and AI simulations. Spell targets are chosen at cast time (`choose_cast_targets` in `effects.c`, stored per effect in the `StackEntry`, copied into `PendingEffect.preset` on resolution and re-checked by uid). Controllers without `choose_response` (NULL) never respond; the AI only responds outside simulations.

Music (window only): `play_music(track)` in `platform.h` (NULL hook in the terminal) loads `assets/audio/<track>.ogg` or `.oga`, or the track's slug, so an environment's theme is found by its card name (`dragons_den.oga`); without one the battle theme plays. Title.ogg (title), Battle1.ogg (game), CheckCards.ogg (card browser, rules, deck builder), victory.oga (the human wins). raylib decodes **Ogg Vorbis only, not Opus or MP3** (keep every track as .ogg / .oga). `--mute` disables music.

Card art: **ASCII only** (the author's choice). The window can still draw PNGs from `art/` over a card's ASCII art, but none are planned. New pictures go in `card_art_extra.c`; `draw_art_rows` draws one from `ART_ROWS` (10) text rows of `ART_COLUMNS` (20) plus a matching colour map (a digit per character = palette index), the easiest way to write and adjust one.

Data files: `src/card_info.json` (card database, `{"cards": [...]}`) and `decks/*.json` (`{"name", "front_card", "cards": [card names]}`). Decks reference cards **by name**, so renaming a card breaks decks that use it. Copy limits are on: 3 per creature / spell, 1 per artifact / environment (`deck.h`); a deck breaking them is ignored at load.

## Design decisions (settled with the author)

- **Opponent**: the first playable target is human vs a **simple AI**, with networking possibly later. Player decisions should go through a per-player controller (human UI or AI), not straight to `selection.c`, so rules can run without the UI.
- **Effects**: hard-coded C functions selected by **effect ID**, but **parameterized**. How IDs are organised is up to Claude; what matters is that cards work as written and similar effects share code (one-off effects only for truly unique cards, and even then prefer parameters). Example: "give +A/+B to all other `<ally|enemy|both>` creatures of race R", or "target player draws X". Each card lists which effects it has and **which trigger** fires each one (on cast/enter, on death, after draw step, whenever X, …). Prefer adding a parameter to an existing effect over writing a new one-off effect.
- **Stack / responses**: MTG-style. When **any** card is cast during a main phase, or an attack is declared, the opponent may respond with **any spell** (only spells can respond). The caster may respond to that. Max depth **3** (cast → response → counter-response), which is why there are 3 `stack_slots`. Resolution is last-in, first-out. Each card's triggered effects resolve before the next stack entry; triggered effects never use the stack.
- **Environments**: one on the whole board; casting a new one replaces it. They can change costs, mana income, status rules and abilities. **Artifacts**: one per player (board slot 0), no HP. They have passive effects and/or activated abilities (pay mana, once per turn) and **Usage** counters. They are removed only by specific effects or when usage runs out.

## Game rules

**Start**: 20 HP, 1 mana, 5-card opening hand (`player.h`). Player one goes first. **Mulligan** (London, `MAX_MULLIGANS` 2; `mulligan_phase` in `game_state.c`, after `start_game`): each player, player one first, may shuffle the hand back and draw 5 again; once they keep, one card per mulligan taken goes on the bottom of the deck. No player HP cap, no mana cap; mana never goes below 0. No summoning sickness (a creature can attack the turn it is cast).

**Turn**: Draw step (+1 mana, except on a player's first turn; only environments change income; draw 1) → Main 1 → Attack → Main 2. A **round** = one player's turn followed by the opponent's. At the start of your turn your creatures' attacks reset (Multiple Attacks X = X attacks per round, on your turn).

- **Drawing**: with a full hand you don't draw; with an empty deck you can't draw.
- **Losing**: at HP ≤ 0. You also lose at any moment you are decked out with no cards in hand and none on your side of the board.
- **Godhood**: a player with **100+ HP at the end of their own turn wins** (`GOD_HP`, checked in `end_turn`; ends heal stalemates).
- **Conceding**: in any cast, attack or response prompt (Q, or the CONCEDE button in the window, then a confirmation pop-up) a player may concede: the other wins at once, and nothing left on the stack resolves. Controllers return `CHOICE_CONCEDE`; `concede_game` ends the game.
- **Ending outside the rules** (online): a player who leaves or disconnects loses (forfeit); two games that went out of sync end with no result. `GameState.end_cause` (`GameEndCause`: rules, godhood, forfeit, concede, desync) says how a game ended.

**Combat**: the attacker picks a target, deals its ATK, and the defender counter-attacks with its ATK. Creatures with Guardian must be targeted before other creatures of that player. A player can be attacked directly only when they control no creatures (no counter-attack).

**Stats**:
- ATK/HP changes are **permanent** on that creature (combat, burn, poison, blight, effects). ATK never goes below 0.
- **Heal** raises HP up to max HP. **Gain HP** raises both HP and max HP.

**Removal**:
- **Destroy** respects Invincibility / "cannot be destroyed". **Annihilate** always removes the card.
- A card returned to a full hand is annihilated.

**Statuses** are counters in `CardInstance.current_status[]` (code: `status.c`, summary table in its header):
- Inflicting a status the creature already has **adds** counters. Status immunities prevent infliction.
- HP lost to statuses is damage (`DAMAGE_STATUS`, recorded with the status), so Invincibility prevents it; ATK loss is not prevented.
- Timing: Poison / Burn / Regeneration act at the start of their creature's controller's turn and then lose a counter. Invincibility / Parry count down at the start of the controller's turn (X = protected through X enemy turns). Freeze / Flinch count down at the **end** of the controller's turn (X = X of its own turns affected). Decay ticks at the start of every turn. Blight and Decay never count down.

- **Poison X**: −1 ATK and −1 HP per tick, for X ticks.
- **Burn X**: 1 damage per tick, for X ticks.
- **Regeneration X**: heal 1 per tick (capped at max HP), for X ticks.
- **Freeze X**: cannot attack or counter-attack. Burn inflicted at any time (including in the same hit) removes all freeze counters.
- **Flinch X**: cannot attack, can still counter-attack.
- **Invincibility X**: takes no damage from anything (combat, spells, statuses) and can't be destroyed (only annihilated). Still deals damage.
- **Parry X**: combat only (attacks and counter-attacks). Takes no damage, and the damage is dealt back to the hitter (reflected damage can't be parried again).
- **Blight X**: −X ATK / −X HP once, when inflicted. Permanent counters. **3+ blight counters → destroyed** (checked in `check_deaths`; not while invincible).
- **Decay X**: −X HP at the start of every player turn. Permanent.
- On-hit statuses (`Card.inflicts[]`) are inflicted by attacks *and* counter-attacks whose hit isn't prevented (immunity, invincibility, parry), even with 0 ATK. Healers inflict on the creature they heal. Freeze is applied before Burn.

**Effects** (Phase 5; `effects.h`):
- Triggers: **on cast** (a spell resolves), **on enter** (a creature enters, cast *or* summoned), **on death** (destroyed; annihilation doesn't trigger it), **each turn** (controller's turn, **after the draw step**), **before draw** (`before_draw`: the same, but before the draw step; only the mancers' conjured spells, so a hand of 4 still gets them), **on kill**, **any death**, and the "whenever" triggers `creature_enters`, `atk_gained`, `hp_gained`, `status_gained`, plus the player triggers `card_discarded` / `card_drawn` (whose: `"watch": ally|enemy`, so `side` stays free for the target; `card_drawn` ignores the draw step's draw; target `subject` = that player) (queued by `queue_event_watchers`, called from `emit_event` before the listeners, so they also run in AI simulations). A whenever-effect never sets off another of the same trigger (`GameState.resolving_trigger`), so two Remoras can't loop.
- Parameters any effect may use: `per` (scale by a board count: creatures, status counters, enemy cards, own ATK, mana with `spend`, the amount gained), `if` (count within `min`..`max`), `same_target` / `linked` (reuse the previous effect's target: Fireball, Curse Transfer; `GameState.last_target*`), `drain`, `vs_race`/`vs_amount`, `max_cost`/`min_status` filters. Target `chosen_player`: the controller picks a player (Amnesia). `hp_cost` on player damage = "you lose X HP" (`DAMAGE_HP_COST`, not counted as damage dealt in the stats). A destroy effect records what it removed (`GameState.last_destroyed_*`, reset when a spell resolves), read by the `destroyed_hp` / `destroyed_atk` measures and `damage_type: "destroyed"` (Soul Offering, Soul Burst). Effect ID table: ROADMAP.md Phases 5, 6, 7 and 9.
- Triggered effects wait until the current action is finished, then resolve in order. An effect on "itself" does nothing if the card has left the board. An effect with no legal target does nothing; a spell whose effect needs a target can't be cast without one.
- Spell on_cast targets are picked at cast time; triggered effects pick theirs when they resolve. A paid-for target choice can't be cancelled.
- Discard effects discard **random** cards. Effect HP boosts are **gain HP** (max HP rises).
- Kills by a creature's effect count as its kills (Berserk, Mana Harvest).
- **Army**: on enter, fill your side with one specific creature (Commander → Soldiers). Exception: King's Army summons random Humans costing less than the King. A race given instead of a name always means "random of that race, costing less than the caller".
- **Call Kin**: at the start of your turn, summon one creature (by name, or random of the race costing less than the caller) straight onto the board.

**Environments & artifacts** (Phase 6):
- One environment on the board (a new one replaces it; the board outline takes its colour). Its effects apply to both players; "each turn" effects fire at the start of **every** turn.
- Artifacts: one per player (slot 0). An activated ability costs `mana`, once per turn, in a main phase. **Usage** counts down at the start of each of the owner's turns ("turns") or on each activation ("activations"); at 0 the artifact is destroyed.
- Passive modifiers are read live (see `modifiers.c`); "any_death" effects (Graveyard, Blood Moon) are triggered by every destroyed creature.

**Stack** (Phase 7):
- Casting pays and puts the card on the stack; a spell's on_cast targets are picked **then** (triggered effects (on death, "whenever X"...) pick theirs when they resolve). The opponent may respond with a spell, then the caster, up to 3 cards. Players with no castable spell aren't asked.
- Resolution is last in, first out. A spell whose picked target is gone (or no longer legal) does nothing.
- **Counter**: nullifies the card it responds to (it goes to the graveyard, nothing happens). Only castable as a response; a Counter can be countered.
- **Void Staff**: no one can cast spells while it's on the board.
- **Reflecting Shield**: enemy spells aimed at you or your creatures hit their caster instead, as Void damage (damage effects only; other effects do nothing). "All creatures" spells aren't aimed.
- Spells may target players regardless of the board (`"players": true`, e.g. Lightning Bolt); only combat needs an empty board to hit a player.
- **Attacks** go on the stack too (`StackEntry.is_attack`, `push_attack` → `run_responses` → `resolve_stack` → `resolve_attack` → `resolve_combat`): the defender may respond, then the attacker (2 responses max). At resolution the attacker (by uid) must still be there and able to attack (`can_attack`: a Freeze / Flinch response stops it), and the target (by uid) still there and legal; otherwise `EV_ATTACK_FIZZLED` and the attack is used up. Damage uses the stats at resolution. Counter can't target an attack. Drawn in the stack slot as the attacker titled "Attack" with an orange outline (`stack_attacker`, `draw_cardInstance_as`). Artifact activations don't open a response window.
- **Pass all**: in a human response prompt, O (or the window's PASS ALL button, `draw_pass_all_button`) passes every response window until the end of that turn.

**Standard abilities**:
- **First Strike**: if its hit kills, no counter-damage.
- **Guardian**: must be targeted first (see Combat).
- **Healer**: deals healing (its ATK, capped at max HP) instead of damage. Targets an ally creature (itself included) or its own player. No counter-attack.
- **Vampirism**: gains the damage drained, `min(ATK, target HP)`, as permanent HP (gain HP, so max HP rises too), only if it survived the exchange. Creature targets only.
- **Multiple Attacks X**: X = 0 means it never attacks.
- **Mana Harvest**: +1 mana on a kill (not if the killer dies in the same exchange).
- **Mana Generation X**: stores X mana at the start of each of its owner's turns and gives it to the owner when the creature dies.
- **Berserk X**: +X ATK per kill (not if the killer dies in the same exchange).
- **Army** / **Call Kin**: see Effects above.
- **Immunities**: to attack types (Physical / Magic / Void) and to statuses. Void is just a third attack type that few cards are immune to.
- **Inflict on attack**: Poison Tip → poison, Flammable / "burn X" → burn, Cold Touch / "freeze X" → freeze, Blight Touch → blight.

There is no Reach ability and no Imp race (Imps are Demons); ignore them in the ideas file. Unsettled rules are listed in ROADMAP.md "Open design questions". Don't guess them in code; ask.
