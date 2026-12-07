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
- [ ] Copy limit 3 for creatures/spells: left off on purpose until there are enough cards (`decks/test.json` uses 10×).
- [x] `STATUS_DECAY` in `StatusEffect` (parsed as `"decay"`).
- [x] Races `SPIRIT`, `MANA_CREATURE`, `ROCK`. Imp vs Demon still open (question 6).
- [x] `max_hp` on `CardInstance` (needed for Heal vs Gain HP).

## Phase 1 — Engine core: rules separated from presentation ✅

Done: `events.c/h`, `rules.c/h`, `controller.h` + `human_controller.c` / `ai_controller.c`, `renderer.c/h`, `tests/test_rules.c` (`make test`). The Makefile now builds each program from `ENTRY_SRC` + a shared `LIB_SRC`. See CLAUDE.md "Architecture".

- [x] **Controller interface**: `choose_card_to_cast`, `choose_attack`, `choose_target`. `choose_activation` (Phase 6) and `choose_response` (Phase 7) are added when needed.
- [x] Rule functions take explicit choices, validate legality, and only change `GameState`.
- [x] **Event bus** (`EV_CARD_DRAWN`, `EV_CARD_CAST`, `EV_CARD_ENTERED`, `EV_CARD_LEFT_BOARD`, `EV_DAMAGED`, `EV_ATTACK_DECLARED`, …), consumed by the renderer. Turn/phase/status events come with Phases 2 and 4.
- [x] **Stat pipeline**: `deal_damage` (immunities, records cause + source), `heal_creature` (capped), `gain_hp` (raises max HP), `modify_atk` (≥ 0), `damage_player`, `heal_player`, `change_mana` (≥ 0).
- [x] **Removal**: `destroy_card` / `annihilate_card`; `check_deaths()` after every action. Dead instances are kept in the graveyard with `last_damage` (cause + killer card).
- [x] **Zone moves**: `draw_cards`, `discard_card`, `add_card_to_hand` (full hand → annihilated), `return_to_hand`, `search_deck` (+ shuffle), `spawn_creature`.
- [ ] Card lookup helpers for spawning "by name" / "random of race R with cost ≤ M" (`card_db` is already in `GameState`). Moved to Phase 5, with Army / Call Kin.
- [x] Graveyard snapshots + `last_fallen_creature`.
- [x] `find_targets(game, chooser, TF_* flags, exclude, ...)` with Guardian rule; `find_attack_targets`.
- [ ] Known UI nit: keys pressed while the AI acts are echoed on screen (echo is only off inside `read_key`). Fix with the Phase 3 pacing work.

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
- [ ] Proper end screen (currently a message in the event log, then any key exits).

## Phase 3 — Simple AI → **first playable milestone** ✅

`./initialstate` is a complete game: pick your deck, the AI gets a random one, play until someone wins.

- [x] `ai_controller` v1 (`ai_controller.c`): **one-move lookahead by simulation**. Every legal cast / attack is played on a copy of the GameState with no listeners, scored with `ai_evaluate()`, and the best move is taken if it gains at least `AI_MIN_GAIN`.
  - The evaluation is the AI's side minus 1.2 × the enemy's side: player HP, mana, and creature value (ATK, HP, abilities, stored mana). The 1.2 "aggression" makes it accept even trades instead of stalling.
  - Because moves go through the real rules, statuses and effects will be valued automatically once their *results* are scored (e.g. add status counters to `creature_value` in Phase 4).
  - It doesn't cast spells / environments / artifacts yet: they have no effects, so simulating them shows only lost mana.
- [x] Opponent gets a random deck; human picks theirs.
- [x] Pacing: renderer pauses on important events; the opponent's phases are announced.
- [x] Input: echo is off for the whole game (`begin_game_input`), and keys pressed while it wasn't your turn are discarded (`flush_pending_input`).
- [x] Tests: AI decisions (good/bad attacks, face, healing, casting) and AI-vs-AI games over every deck pairing. They all finish, won by HP, in ~14 rounds with no illegal actions.
- [x] Deck choice: you pick your deck, then the AI's (Esc = random).
- [x] **Card inspection**: press **I** while selecting a card (hand or board) to show it in the CARD INSPECTION box (`inspection.c`): art, type, cost, race, attack type, ATK/HP (current vs printed), attacks left, stored mana, abilities, statuses. Phase 5 adds effect text.
- [ ] Inspect *any* card at any time (e.g. a free-look cursor over the whole board, including the opponent's cards outside of targeting).
- [ ] Later AI improvements: look ahead to the opponent's reply; plan Main 1 vs Main 2; choose effect targets by simulation (Phase 5); respond on the stack (Phase 7).

## Card coverage (as of Phase 4)

`src/card_info.json` has **35 cards** (25 creatures, 7 spells, 3 environments, 0 artifacts). The ideas file has ~128.

- **Fully working (16)**, plain stats + working keywords: Warrior, Blue Mage, White Mage, Soldier, Knight, Archer, Goblin, Hobgoblin, Big Goblin, Spear Goblin, Mana Hoarder, Vampire, Ancient Dragon, and since Phase 4 Thief, Goblin Shaman, Flaming Dragon.
- **Playable, but part of their text is missing:**
  - Army / Call Kin (Phase 5): Commander, King, Goblin Chieftain;
  - on-cast / on-death effects (Phase 5): King, Dragonslayer, Skeleton, Skeleton Mage, Armored Dragon, Bone Dragon, Wise Dragon. Several of these are really statuses on self (Decay, Invincibility), so they also need Phase 4.
- **Castable but do nothing yet:**
  - spells (Phase 5): Nature's Blessing, Embers, Goblin Horn, Amnesia, Mind Mist, Vampiric Rite, Lightning Bolt;
  - environments (Phase 6): Cursed Grove, Snow Storm, Graveyard.
- **Not in the database yet:** the other ~90 cards of the ideas file, including every artifact. Added in Phase 8 by race theme. Mechanics-driven cards can also be added in the phase that introduces their mechanic (e.g. Antidote / Purify / Frostbite in Phase 4).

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
- [ ] Cards that only *remove* or *apply* statuses (Antidote, Purify, Nullify, Void Zone, Curse Transfer, Frostbite, Plague...) need the effect system: Phase 5. Their primitives are ready.

## Phase 5 — Effects & triggers

Design: effects are **C functions selected by ID with parameters**, and each card says **which trigger** fires each one. The ideas file's numbered list is only a **partial starting point**: the author's ID list is incomplete. Work out the full list from the card texts, and confirm new IDs with the author.

| # | Effect (params) |
|---|---|
| 1 | Nature's Blessing (+1 mana per own creature, +1 HP per own empty slot) |
| 2 | Give +A/+B to all other `<ally/enemy/both>` creatures of race R |
| 3 | Gain +A/+B per other `<ally/enemy/both>` creature of race R on the field |
| 4 | Inflict status S (X) on `<target / all / self / enemies / allies>` |
| 5 | Target player draws X cards (X = "until hand full" allowed) |
| 6 | Target player discards X cards (X = all allowed) |
| 7 | Summon X creatures by name or race with cost ≤ M |
| 8 | Add standard abilities to `<target / self / …>` |
| 9 | Deal X damage of type T to `<target / all>` |

Expected additions from the card list:
- add ATK/HP;
- heal / gain HP;
- return to hand;
- transform (Minimize);
- copy / respawn (Rebirth, Necromance);
- annihilate;
- remove / transfer counters;
- mana gain / loss / burst;
- search the deck;
- generate a card into the hand;
- sacrifice;
- counter a spell;
- conditional variants (by race, by counter count on the board).

- [ ] JSON: replace integer `on_cast` / `on_death` with an `effects` array, e.g.
  ```json
  "effects": [
    { "id": 2, "trigger": "on_enter", "params": { "atk": 1, "hp": 3, "race": "human", "side": "ally" } },
    { "id": 5, "trigger": "on_death", "params": { "player": "opponent", "amount": 1 } }
  ]
  ```
  Update `cards.c`, `carddb` and `card_info.json` (its current `on_cast` numbers don't match the ideas-file IDs).
- [ ] **Triggers** (dispatched from the Phase 1 event bus):
  - `on_cast` / `on_enter`, `on_death`;
  - `after_draw_step`, `turn_start`;
  - `on_kill`, `on_ally_enters` (filter: race), `on_any_death`;
  - `on_self_gain_hp`, `on_ally_gain_atk`, `on_ally_status` (Ancient Treant).
- [ ] Targeted effects ask the controller; effects with no legal target do nothing.
- [ ] Rework **Army** (fill own side on enter) and **Call Kin** (each turn, add one creature that is weaker / cheaper than the caller) as triggered effects.
- [ ] AI: simple scoring of effects.

## Phase 6 — Environments & artifacts (continuous effects)

Needs **derived stats/abilities**: effective cost, abilities and modifiers are computed from base values + active auras every time they're read. Environments can then nullify or alter things and stop when replaced.

- [ ] Environments (one on the whole board; a new one replaces the old):
  - **Mana / cost modifiers**: Spirit Haven (+1 mana/turn, spirits −1), Dragon's Den (dragons −2, +1 Berserk, doesn't stack), Underworld Wasteland (demons −1, Mana Generation/Harvest nullified).
  - **Per-turn**: Cursed Grove (poison 1 to all, each turn).
  - **Rule changes**: Snowstorm (max one attack each; freeze X becomes blight X + freeze 1), Scorched Lands (burn +1, freeze nullified), Deep Sea Kingdom (multi-attack changes, burn nullified), Swamp (physical creatures gain Poison Tip 1; 5+ poison → dies).
  - **Death triggers**: Graveyard (dead non-undead become skeletons), Blood Moon (owner loses HP on death).
- [ ] Environment visuals: the board outline takes the environment's colour.
- [ ] Artifacts (one per player):
  - **Usage** counters (per turn or per activation);
  - passive effects (Necromancer's Staff, Void Staff, Reflecting Shield);
  - **activated abilities** — pay mana, once per turn (Ballista, Paladin's Shield, Mana Furnace);
  - removal via Disenchant / usage running out; Blacksmith's usage +2.
- [ ] UI: activate an artifact during main phases.

## Phase 7 — Casting stack & responses

Rules: during the **main phases**, when **any** card is cast (creature, spell, artifact, environment), the opponent may respond with **any spell**, and the caster may respond to that response. **Max depth 3**: cast → response → counter-response. Resolve last-in, first-out. Triggered effects resolve immediately and don't use the stack (assumed, see open questions).

- [ ] `Stack` in `GameState` (card, caster, targets) drawn in `stack_slots`.
- [ ] Priority/response loop with the controller's `choose_response`. Skip prompting when the responder has no affordable spell.
- [ ] Re-validate targets on resolution (fizzle).
- [ ] **Counter** (nullify the card below it), Void Staff (blocks spells), Reflecting Shield (redirects spell damage and nullifies statuses).
- [ ] AI v2: respond with removal/cleansing when a simple rule matches (e.g. Antidote against poison-scaling cards).

## Phase 8 — Content, decks & shell

- [ ] Port the ideas-file cards by race theme. Each theme is playable once its phase lands:
  - Humans / Goblins (P2–P5);
  - Undead (decay, blight: P4–P5);
  - Spirits & Mana Creatures (P5);
  - Demons (statuses on enter: P4–P5);
  - Elves (regeneration: P4–P5);
  - Dragons (P5–P6);
  - Sea Creatures (return-to-hand, ATK triggers: P5–P7);
  - Mythical (Minotaur, Ancient Hydra).
- [ ] Pre-built decks: Sea Kingdom (listed in the ideas file) plus one per theme; fix `test.json`.
- [ ] Unique art for cards sharing `image_id`s (all dragons use 3, goblins 4, …).
- [ ] Type colours: creature = yellow, spell = blue, artifact = green, environment = white name + its own outline colour.
- [ ] Title screen / menu (play vs AI, card browser, deck select); card inspect screen with full rules text.
- [ ] Optional: per-environment music. The ideas file names Loop Hero tracks as mood references; a public build would need original or licensed audio.
- [ ] Balance pass.

## Later

- [ ] Networked opponent (another controller, socket-backed).
- [ ] Smarter AI (lookahead).

---

## Open design questions

Answered so far: starting values (20 HP, 1 mana, 5 cards; +1 mana per turn), direct attacks only on an empty board, stacking, freeze/parry/invincibility, deck-out, stack depth, artifacts. Answers are recorded in CLAUDE.md "Game rules".

1. *(answered: player one starts; no +1 mana on a player's first turn)*
2. *(answered: no summoning sickness)*
3. **Mana cap**: is there a maximum? *(Currently: none.)*
4. *(answered: Void is just a third attack type; few cards will be immune to it)*
5. **Reach** (Arachna): what does it do?
6. **Races**: is Imp the same as Demon?
7. *(answered: Berserk is +X per kill)*
8. **Regeneration**: is +1 HP a heal (capped at max HP) or gain HP (raises max)? *(Currently: heal, since Ancient Treant's "also get HP +1" suggests it.)*
9. **Artifact Usage**: "6 turns" counts down each of the owner's turns, and a plain "8" (Ballista) counts activations — right?
10. **Triggered effects and the stack**: on-enter/on-death effects resolve immediately and can't be responded to — right?
11. *(answered: no player HP cap)*
12. **Status timing**: Freeze/Flinch count down at the *end* of their controller's turn, Invincibility/Parry at the *start* (see Phase 4 table), so that X always means "X turns that matter". Confirm?
