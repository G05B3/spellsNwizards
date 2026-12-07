/*
    Headless rule tests: run with `make test` from the repo
    root. No renderer is attached, so nothing is drawn and
    nothing sleeps.

    Each test sets up a GameState by hand, calls rules.h
    functions and checks the result. A recording listener
    captures emitted events.
*/

#include <stdio.h>
#include <string.h>

#include "rules.h"
#include "turn.h"
#include "controller.h"
#include "status.h"

static CardDatabase db;
static GameState game;

static int checks = 0;
static int failures = 0;

#define CHECK(cond)                                              \
    do {                                                         \
        checks++;                                                \
        if (!(cond)) {                                           \
            failures++;                                          \
            printf("  FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        }                                                        \
    } while (0)


/*=========================================================
    Helpers
=========================================================*/

#define MAX_RECORDED 256

static EventType recorded[MAX_RECORDED];
static int recorded_count;

static void record_event(
    GameState *g,
    const GameEvent *event,
    void *context)
{
    (void)g;
    (void)context;

    if (recorded_count < MAX_RECORDED)
        recorded[recorded_count++] = event->type;
}

static int count_events(
    EventType type)
{
    int n = 0;

    for (int i = 0; i < recorded_count; i++)
        n += recorded[i] == type;

    return n;
}

static Card *card(
    const char *name)
{
    for (int i = 0; i < db.card_count; i++)
    {
        if (!strcmp(db.cards[i].name, name))
            return &db.cards[i];
    }

    printf("  missing card '%s' in card_info.json\n", name);
    return NULL;
}

static SlotRef ref(
    int side,
    int slot)
{
    SlotRef r;

    r.side = side;
    r.slot = slot;

    return r;
}

static CardInstance *at(
    int side,
    int slot)
{
    return &game.board.cards[side][slot];
}

/*
    Fresh game: empty board, recording listener attached,
    plenty of mana, each deck = 40 x `deck_card`.
*/
static void reset(
    const char *deck_card)
{
    init_game_state_with_players(&game, "P1", "P2");

    game.card_db = &db;

    for (int p = 0; p < PLAYER_COUNT; p++)
    {
        game.players[p].mana = 50;

        for (int i = 0; i < DECK_SIZE; i++)
            game.players[p].deck.cards[i] = card(deck_card);
    }

    recorded_count = 0;
    add_event_listener(&game, record_event, NULL);
}

static void put(
    int side,
    int slot,
    const char *name)
{
    init_card_instance(at(side, slot), card(name), side);
}

static void run(
    const char *name,
    void (*test)(void))
{
    int before = failures;

    test();

    printf("%s %s\n", failures == before ? "ok  " : "FAIL", name);
}


/*=========================================================
    Combat
=========================================================*/

static void test_plain_trade(void)
{
    reset("Warrior");
    put(0, 1, "Warrior");
    put(1, 1, "Warrior");

    CHECK(attack(&game, ref(0, 1), creature_target(1, 1)) == ACTION_OK);
    CHECK(at(0, 1)->hp == 1);
    CHECK(at(1, 1)->hp == 1);
    CHECK(at(0, 1)->attacks_remaining == 0);
    CHECK(count_events(EV_ATTACK_DECLARED) == 1);
    CHECK(count_events(EV_DAMAGED) == 2);
}

static void test_no_attacks_left(void)
{
    reset("Warrior");
    put(0, 1, "Warrior");     /* 2/3, 1 attack */
    put(1, 1, "Skeleton");    /* 2/4, immune to physical: both survive */

    CHECK(attack(&game, ref(0, 1), creature_target(1, 1)) == ACTION_OK);
    CHECK(at(0, 1)->active);
    CHECK(attack(&game, ref(0, 1), creature_target(1, 1)) == ACTION_NO_ATTACKS_LEFT);
    CHECK(count_events(EV_ACTION_FAILED) == 1);
}

static void test_first_strike_kill_prevents_counter(void)
{
    reset("Warrior");
    put(0, 1, "Archer");      /* 2/1 first strike */
    put(1, 1, "Warrior");
    at(1, 1)->hp = 2;

    attack(&game, ref(0, 1), creature_target(1, 1));

    CHECK(at(0, 1)->active && at(0, 1)->hp == 1);
    CHECK(!at(1, 1)->active);
    CHECK(game.board.graveyard.count == 1);
}

static void test_first_strike_blocked_still_countered(void)
{
    reset("Warrior");
    put(0, 1, "Archer");      /* physical */
    put(1, 1, "Skeleton");    /* immune to physical, 2 ATK */

    attack(&game, ref(0, 1), creature_target(1, 1));

    CHECK(count_events(EV_DAMAGE_PREVENTED) == 1);
    CHECK(!at(0, 1)->active);  /* archer died to the counter */
    CHECK(at(1, 1)->active && at(1, 1)->hp == 4);
}

static void test_defender_first_strike(void)
{
    reset("Warrior");
    put(0, 1, "Goblin");      /* 1/1 */
    put(1, 1, "Spear Goblin"); /* 2/1 first strike */

    attack(&game, ref(0, 1), creature_target(1, 1));

    CHECK(!at(0, 1)->active);
    CHECK(at(1, 1)->active && at(1, 1)->hp == 1);
}

static void test_vampirism_capped(void)
{
    reset("Warrior");
    put(0, 1, "Vampire");     /* 3/3 */
    put(1, 1, "Goblin");      /* 1/1 */

    attack(&game, ref(0, 1), creature_target(1, 1));

    /* took 1, drained min(3, 1) = 1 */
    CHECK(at(0, 1)->hp == 3);
    CHECK(at(0, 1)->max_hp == 4);
    CHECK(!at(1, 1)->active);
}

static void test_vampirism_needs_survival(void)
{
    reset("Warrior");
    put(0, 1, "Vampire");     /* 3/3 */
    put(1, 1, "Big Goblin");  /* 4/7 */

    attack(&game, ref(0, 1), creature_target(1, 1));

    CHECK(!at(0, 1)->active);
    CHECK(count_events(EV_HP_GAINED) == 0);
}

static void test_guardian(void)
{
    Target targets[MAX_TARGETS];
    int n;

    reset("Warrior");
    put(0, 1, "Warrior");
    put(1, 1, "Warrior");
    put(1, 2, "Soldier");     /* guardian */

    n = find_attack_targets(&game, ref(0, 1), targets, MAX_TARGETS);

    CHECK(n == 1);
    CHECK(n == 1 && targets[0].slot == 2);
    CHECK(attack(&game, ref(0, 1), creature_target(1, 1)) == ACTION_ILLEGAL_TARGET);
    CHECK(attack(&game, ref(0, 1), creature_target(1, 2)) == ACTION_OK);
}

static void test_cannot_attack_own_side(void)
{
    reset("Warrior");
    put(0, 1, "Warrior");
    put(0, 2, "Warrior");

    CHECK(attack(&game, ref(0, 1), creature_target(0, 2)) == ACTION_ILLEGAL_TARGET);
}

static void test_death_records_killer(void)
{
    const GraveyardEntry *entry;

    reset("Warrior");
    put(0, 1, "Big Goblin");
    put(1, 1, "Warrior");

    attack(&game, ref(0, 1), creature_target(1, 1));

    entry = last_fallen_creature(&game.board);

    CHECK(entry != NULL);
    CHECK(entry != NULL && entry->card == card("Warrior"));
    CHECK(entry != NULL && entry->owner == 1);
    CHECK(entry != NULL && entry->instance.last_damage.cause == DAMAGE_COMBAT);
    CHECK(entry != NULL && entry->instance.last_damage.source_card == card("Big Goblin"));
}


/*=========================================================
    Stats
=========================================================*/

static void test_stat_pipeline(void)
{
    reset("Warrior");
    put(0, 1, "Warrior");     /* 2/3 */

    DamageInfo hit = make_damage(&game, ATTACK_MAGIC, DAMAGE_EFFECT, ref(-1, NO_SLOT));

    CHECK(deal_damage(&game, ref(0, 1), 2, &hit) == 2);
    CHECK(heal_creature(&game, ref(0, 1), 5) == 2);     /* capped at max HP */
    CHECK(at(0, 1)->hp == 3);
    CHECK(gain_hp(&game, ref(0, 1), 2) == 2);
    CHECK(at(0, 1)->hp == 5 && at(0, 1)->max_hp == 5);
    CHECK(modify_atk(&game, ref(0, 1), -5) == -2);      /* ATK >= 0 */
    CHECK(at(0, 1)->atk == 0);
    CHECK(deal_damage(&game, ref(0, 1), 9, &hit) == 5); /* dealt = min(amount, hp) */
    CHECK(check_deaths(&game) == 1);
    CHECK(!at(0, 1)->active);
}

static void test_mana_never_negative(void)
{
    reset("Warrior");
    game.players[0].mana = 2;

    CHECK(change_mana(&game, 0, -5) == -2);
    CHECK(game.players[0].mana == 0);
}


/*=========================================================
    Casting
=========================================================*/

static void test_cast_creature(void)
{
    reset("Warrior");
    game.players[0].mana = 2;
    game.players[0].hand[0] = card("Warrior");

    CHECK(cast_card(&game, 0, 0) == ACTION_OK);
    CHECK(game.players[0].mana == 0);
    CHECK(game.players[0].hand[0] == NULL);
    CHECK(at(0, FIRST_CREATURE_SLOT)->active);
    CHECK(at(0, FIRST_CREATURE_SLOT)->owner == 0);
    CHECK(count_events(EV_CARD_CAST) == 1);
    CHECK(count_events(EV_CARD_ENTERED) == 1);
    CHECK(count_events(EV_CARD_RESOLVED) == 1);
}

static void test_cast_failures(void)
{
    reset("Warrior");
    game.players[0].mana = 1;
    game.players[0].hand[0] = card("Warrior");   /* cost 2 */

    CHECK(cast_card(&game, 0, 0) == ACTION_NOT_ENOUGH_MANA);
    CHECK(game.players[0].hand[0] != NULL);
    CHECK(cast_card(&game, 0, 3) == ACTION_INVALID);  /* empty hand slot */

    game.players[0].mana = 50;

    for (int slot = FIRST_CREATURE_SLOT; slot < BOARD_SLOTS; slot++)
        put(0, slot, "Goblin");

    CHECK(cast_card(&game, 0, 0) == ACTION_NO_CREATURE_SLOT);
    CHECK(game.players[0].mana == 50);
}

static void test_cast_spell_goes_to_graveyard(void)
{
    reset("Warrior");
    game.players[0].hand[2] = card("Lightning Bolt");

    CHECK(cast_card(&game, 0, 2) == ACTION_OK);
    CHECK(game.board.graveyard.count == 1);
    CHECK(game.board.graveyard.entries[0].reason == GRAVE_CAST);
}

static void test_environment_replaced(void)
{
    reset("Warrior");
    game.players[0].hand[0] = card("Cursed Grove");
    game.players[1].hand[0] = card("Snow Storm");

    CHECK(cast_card(&game, 0, 0) == ACTION_OK);
    CHECK(cast_card(&game, 1, 0) == ACTION_OK);
    CHECK(get_environment(&game.board)->card == card("Snow Storm"));
    CHECK(get_environment(&game.board)->owner == 1);
    CHECK(game.board.graveyard.count == 1);
    CHECK(game.board.graveyard.entries[0].card == card("Cursed Grove"));
    CHECK(game.board.graveyard.entries[0].reason == GRAVE_REPLACED);
}


/*=========================================================
    Zones
=========================================================*/

static void test_draw_limits(void)
{
    reset("Warrior");

    CHECK(draw_cards(&game, 0, 7) == MAX_HAND_SIZE);   /* stops at full hand */
    CHECK(game.players[0].deck_position == MAX_HAND_SIZE);

    discard_card(&game, 0, 1);
    game.players[0].deck_position = DECK_SIZE;          /* decked out */

    CHECK(draw_cards(&game, 0, 1) == 0);
    CHECK(count_events(EV_CARD_DRAWN) == MAX_HAND_SIZE);
}

static void test_return_to_full_hand_annihilates(void)
{
    reset("Warrior");
    draw_cards(&game, 1, MAX_HAND_SIZE);
    put(1, 1, "Knight");

    CHECK(return_to_hand(&game, ref(1, 1)) == -1);
    CHECK(!at(1, 1)->active);
    CHECK(count_events(EV_CARD_LOST) == 1);
    CHECK(game.board.graveyard.count == 1);
    CHECK(game.board.graveyard.entries[0].reason == GRAVE_ANNIHILATED);
}

static void test_return_to_hand(void)
{
    reset("Warrior");
    put(1, 1, "Knight");

    CHECK(return_to_hand(&game, ref(1, 1)) == 0);
    CHECK(game.players[1].hand[0] == card("Knight"));
    CHECK(!at(1, 1)->active);
}

static bool is_spell(
    const Card *c,
    void *context)
{
    (void)context;
    return c->card_type == CARD_SPELL;
}

static void test_search_deck(void)
{
    int embers = 0;

    reset("Warrior");
    game.players[0].deck.cards[30] = card("Embers");

    CHECK(search_deck(&game, 0, is_spell, NULL) == 0);
    CHECK(game.players[0].hand[0] == card("Embers"));
    CHECK(game.players[0].deck_position == 1);

    for (int i = game.players[0].deck_position; i < DECK_SIZE; i++)
        embers += game.players[0].deck.cards[i] == card("Embers");

    CHECK(embers == 0);
    CHECK(search_deck(&game, 0, is_spell, NULL) == -1);
}

static void test_spawn(void)
{
    reset("Warrior");

    for (int i = 0; i < CREATURE_SLOTS; i++)
        CHECK(spawn_creature(&game, 1, card("Soldier")) == FIRST_CREATURE_SLOT + i);

    CHECK(spawn_creature(&game, 1, card("Soldier")) == -1);
    CHECK(count_creatures(&game, 1) == CREATURE_SLOTS);
}


/*=========================================================
    Turns (Phase 2)
=========================================================*/

/*
    Fresh game at the real starting values, opening hands
    drawn, player one to move.
*/
static void reset_game(
    const char *deck_card)
{
    reset(deck_card);

    for (int p = 0; p < PLAYER_COUNT; p++)
        game.players[p].mana = PLAYER_STARTING_MANA;

    start_game(&game, PLAYER_ONE);
}

/*
    End the current turn and start the next one.
*/
static void next_turn(void)
{
    end_turn(&game);
    begin_turn(&game);
}

static void test_attacks_refresh_each_own_turn(void)
{
    reset_game("Warrior");
    begin_turn(&game);                       /* P1, round 1 */

    put(0, 1, "Knight");                     /* Multiple Attacks 2 */
    put(1, 1, "Skeleton");                   /* survives physical hits */
    put(1, 2, "Skeleton");
    at(0, 1)->attacks_remaining = at(0, 1)->multiple_attacks;

    CHECK(attack(&game, ref(0, 1), creature_target(1, 1)) == ACTION_OK);
    CHECK(attack(&game, ref(0, 1), creature_target(1, 2)) == ACTION_OK);
    CHECK(attack(&game, ref(0, 1), creature_target(1, 1)) == ACTION_NO_ATTACKS_LEFT);

    next_turn();                             /* P2: P1's creatures stay spent */
    CHECK(game.current_player == PLAYER_TWO);
    CHECK(at(0, 1)->attacks_remaining == 0);

    next_turn();                             /* P1 again, round 2 */
    CHECK(game.current_player == PLAYER_ONE);
    CHECK(game.round == 2);
    CHECK(at(0, 1)->attacks_remaining == 2);
    CHECK(attack(&game, ref(0, 1), creature_target(1, 1)) == ACTION_OK);
}

static void test_mana_and_draw_step(void)
{
    reset_game("Warrior");

    CHECK(game.players[0].deck_position == OPENING_HAND_SIZE);

    begin_turn(&game);                       /* P1 first turn: no +1 */
    CHECK(game.players[0].mana == PLAYER_STARTING_MANA);
    CHECK(game.players[0].deck_position == OPENING_HAND_SIZE); /* hand full: no draw */

    next_turn();                             /* P2 first turn */
    CHECK(game.players[1].mana == PLAYER_STARTING_MANA);

    discard_card(&game, 0, 0);
    next_turn();                             /* P1 second turn: +1, draws */
    CHECK(game.players[0].mana == PLAYER_STARTING_MANA + 1);
    CHECK(game.players[0].hand[0] != NULL);
    CHECK(game.players[0].deck_position == OPENING_HAND_SIZE + 1);
}

static void test_direct_attack(void)
{
    Target targets[MAX_TARGETS];
    int n;

    reset("Warrior");
    put(0, 1, "Warrior");
    put(1, 1, "Goblin");

    n = find_attack_targets(&game, ref(0, 1), targets, MAX_TARGETS);
    CHECK(n == 1 && targets[0].kind == TARGET_CREATURE);
    CHECK(attack(&game, ref(0, 1), player_target(1)) == ACTION_ILLEGAL_TARGET);

    annihilate_card(&game, ref(1, 1));
    at(0, 1)->attacks_remaining = 1;

    n = find_attack_targets(&game, ref(0, 1), targets, MAX_TARGETS);
    CHECK(n == 1 && targets[0].kind == TARGET_PLAYER && targets[0].side == 1);
    CHECK(attack(&game, ref(0, 1), player_target(1)) == ACTION_OK);
    CHECK(game.players[1].hp == PLAYER_STARTING_HP - 2);
    CHECK(at(0, 1)->hp == 3);                /* no counter-attack */
}

static void test_healer(void)
{
    reset("Warrior");
    put(0, 1, "White Mage");                 /* 1 ATK healer */
    put(0, 2, "Warrior");
    put(1, 1, "Goblin");
    at(0, 2)->hp = 1;
    game.players[0].hp = 10;
    at(0, 1)->attacks_remaining = 3;

    CHECK(attack(&game, ref(0, 1), creature_target(1, 1)) == ACTION_ILLEGAL_TARGET);
    CHECK(attack(&game, ref(0, 1), creature_target(0, 2)) == ACTION_OK);
    CHECK(at(0, 2)->hp == 2);
    CHECK(at(0, 1)->hp == 3);                /* no counter */
    CHECK(attack(&game, ref(0, 1), player_target(0)) == ACTION_OK);
    CHECK(game.players[0].hp == 11);
}

static void test_berserk_and_mana_harvest(void)
{
    reset("Warrior");
    game.players[0].mana = 0;
    put(0, 1, "Dragonslayer");               /* Berserk 1 */
    put(0, 2, "Mana Hoarder");               /* Mana Harvest */
    put(1, 1, "Goblin");
    put(1, 2, "Goblin");

    attack(&game, ref(0, 1), creature_target(1, 1));
    CHECK(at(0, 1)->atk == card("Dragonslayer")->atk + 1);

    attack(&game, ref(0, 2), creature_target(1, 2));
    CHECK(game.players[0].mana == 1);
}

static void test_no_reward_if_killer_dies(void)
{
    reset("Warrior");
    put(0, 1, "Warrior");
    put(1, 1, "Warrior");
    at(0, 1)->hp = 2;
    at(0, 1)->berserk = 5;
    at(1, 1)->hp = 2;

    attack(&game, ref(0, 1), creature_target(1, 1));

    CHECK(!at(0, 1)->active && !at(1, 1)->active);
    CHECK(count_events(EV_ATK_CHANGED) == 0);
}

static void test_mana_generation(void)
{
    reset_game("Warrior");
    put(0, 1, "Mana Hoarder");               /* Mana Generation 1 */

    begin_turn(&game);
    next_turn();
    next_turn();                             /* P1's 2nd turn */
    CHECK(at(0, 1)->stored_mana == 2);

    int mana = game.players[0].mana;
    destroy_card(&game, ref(0, 1));
    CHECK(game.players[0].mana == mana + 2);
}

static void test_game_over_hp(void)
{
    reset_game("Warrior");

    CHECK(!check_game_over(&game));

    game.players[1].hp = 0;
    CHECK(check_game_over(&game));
    CHECK(game.winner == PLAYER_ONE);
    CHECK(count_events(EV_GAME_OVER) == 1);

    check_game_over(&game);
    CHECK(count_events(EV_GAME_OVER) == 1);  /* emitted once */
}

static void test_game_over_deck_out(void)
{
    reset("Warrior");

    game.players[0].deck_position = DECK_SIZE;   /* decked out, empty hand */
    put(0, 1, "Goblin");
    CHECK(!check_game_over(&game));              /* still has a card on board */

    annihilate_card(&game, ref(0, 1));
    CHECK(check_game_over(&game));
    CHECK(game.winner == PLAYER_TWO);
}

static void test_game_over_draw(void)
{
    reset("Warrior");
    game.players[0].hp = 0;
    game.players[1].hp = -3;

    CHECK(check_game_over(&game));
    CHECK(game.winner == -1);
}


/*=========================================================
    AI (Phase 3)
=========================================================*/

static Controller ai;

static void test_ai_takes_good_attack(void)
{
    SlotRef from;
    Target to;

    reset("Warrior");
    ai = ai_controller();
    put(1, 1, "Big Goblin");                 /* AI: 4/7 */
    put(0, 1, "Warrior");
    put(0, 2, "Soldier");                    /* guardian 1/1 */

    CHECK(ai.choose_attack(&ai, &game, 1, &from, &to) == 1);
    CHECK(from.side == 1 && from.slot == 1);
    CHECK(to.kind == TARGET_CREATURE && to.side == 0 && to.slot == 2);
}

static void test_ai_avoids_bad_attack(void)
{
    SlotRef from;
    Target to;

    reset("Warrior");
    ai = ai_controller();
    put(1, 1, "Goblin");                     /* 1/1 would die for 1 damage */
    put(0, 1, "Warrior");                    /* 2/3 */

    CHECK(ai.choose_attack(&ai, &game, 1, &from, &to) == CHOICE_PASS);
}

static void test_ai_attacks_face(void)
{
    SlotRef from;
    Target to;

    reset("Warrior");
    ai = ai_controller();
    put(1, 1, "Goblin");

    CHECK(ai.choose_attack(&ai, &game, 1, &from, &to) == 1);
    CHECK(to.kind == TARGET_PLAYER && to.side == 0);
}

static void test_ai_heals(void)
{
    SlotRef from;
    Target to;

    reset("Warrior");
    ai = ai_controller();
    put(1, 1, "White Mage");
    put(1, 2, "Warrior");
    put(0, 1, "Skeleton");                   /* nothing worth attacking */
    at(1, 2)->hp = 1;

    CHECK(ai.choose_attack(&ai, &game, 1, &from, &to) == 1);
    CHECK(from.slot == 1 && to.kind == TARGET_CREATURE && to.side == 1 && to.slot == 2);
}

static void test_ai_casting(void)
{
    reset("Warrior");
    ai = ai_controller();
    game.players[1].mana = 3;
    game.players[1].hand[0] = card("Lightning Bolt");   /* no effect yet */
    game.players[1].hand[1] = card("Goblin");
    game.players[1].hand[2] = card("Warrior");

    CHECK(ai.choose_card_to_cast(&ai, &game, 1) == 2);  /* best creature */

    game.players[1].hand[1] = NULL;
    game.players[1].hand[2] = NULL;

    CHECK(ai.choose_card_to_cast(&ai, &game, 1) == CHOICE_PASS);
    CHECK(recorded_count == 0);                         /* simulations emit nothing */
}

/*
    Two AIs play complete games with every deck in decks/.
    Checks that games end, and that the AI never tries an
    illegal action.
*/
static void test_ai_vs_ai_games(void)
{
    static DeckDatabase decks;
    Controller a = ai_controller();
    Controller b = ai_controller();
    int finished = 0;
    int games = 0;
    int total_rounds = 0;
    int hp_wins = 0;

    CHECK(load_decks(&decks, &db, "decks"));

    for (int d1 = 0; d1 < decks.deck_count; d1++)
    {
        for (int d2 = 0; d2 < decks.deck_count; d2++)
        {
            int turns = 0;

            init_game_state_with_players(&game, "A", "B");
            game.card_db = &db;
            game.controllers[0] = &a;
            game.controllers[1] = &b;

            add_deck_to_player(&game.players[0], &decks.decks[d1]);
            add_deck_to_player(&game.players[1], &decks.decks[d2]);
            shuffle_deck(&game.players[0].deck);
            shuffle_deck(&game.players[1].deck);

            recorded_count = 0;
            add_event_listener(&game, record_event, NULL);

            start_game(&game, PLAYER_ONE);

            while (!game.game_over && turns < 400)
            {
                play_turn(&game);
                turns++;
            }

            games++;
            finished += game.game_over;
            total_rounds += game.round;

            if (game.game_over && game.winner >= 0 &&
                game.players[1 - game.winner].hp <= 0)
            {
                hp_wins++;
            }

            CHECK(count_events(EV_ACTION_FAILED) == 0);
        }
    }

    printf("  %d/%d AI games finished, %d won by HP, %.1f rounds on average\n",
           finished, games, hp_wins,
           games > 0 ? (double)total_rounds / games : 0.0);
    CHECK(finished == games);
}

/*=========================================================
    Statuses (Phase 4)
=========================================================*/

static SlotRef NOBODY = { -1, NO_SLOT };

static int st(
    int side,
    int slot,
    StatusEffect status)
{
    return at(side, slot)->current_status[status];
}

/*
    A test-only copy of a card, so on-hit statuses can be
    set without touching the database.
*/
static Card custom;

static void put_custom(
    int side,
    int slot,
    const char *base)
{
    custom = *card(base);
    init_card_instance(at(side, slot), &custom, side);
}

static void test_poison_ticks(void)
{
    reset_game("Warrior");
    put(0, 1, "Warrior");                    /* 2/3 */

    CHECK(apply_status(&game, ref(0, 1), STATUS_POISON, 2, NOBODY) == 2);
    CHECK(apply_status(&game, ref(0, 1), STATUS_POISON, 1, NOBODY) == 1);   /* stacks */
    CHECK(st(0, 1, STATUS_POISON) == 3);

    begin_turn(&game);                       /* P1's turn: tick */
    CHECK(at(0, 1)->atk == 1 && at(0, 1)->hp == 2);
    CHECK(st(0, 1, STATUS_POISON) == 2);

    next_turn();                             /* P2's turn: no tick for P1's creature */
    CHECK(at(0, 1)->hp == 2);

    next_turn();
    CHECK(at(0, 1)->atk == 0 && at(0, 1)->hp == 1);

    next_turn();
    next_turn();                             /* 3rd tick: ATK stays 0, dies */
    CHECK(!at(0, 1)->active);
    CHECK(last_fallen_creature(&game.board)->instance.last_damage.status == STATUS_POISON);
}

static void test_burn_and_regeneration(void)
{
    reset_game("Warrior");
    put(0, 1, "Big Goblin");                 /* 4/7 */
    put(0, 2, "Warrior");
    at(0, 2)->hp = 1;

    apply_status(&game, ref(0, 1), STATUS_BURN, 2, NOBODY);
    apply_status(&game, ref(0, 2), STATUS_REGENERATION, 5, NOBODY);

    begin_turn(&game);
    CHECK(at(0, 1)->hp == 6 && at(0, 1)->atk == 4);
    CHECK(at(0, 2)->hp == 2);

    next_turn();
    next_turn();
    next_turn();
    next_turn();                             /* 3 P1 turns: burn ran out */
    CHECK(at(0, 1)->hp == 5);
    CHECK(st(0, 1, STATUS_BURN) == 0);
    CHECK(at(0, 2)->hp == 3);                /* regeneration is a heal: capped */
}

static void test_status_immunity(void)
{
    reset("Warrior");
    put(0, 1, "Flaming Dragon");             /* immune to burn */

    CHECK(apply_status(&game, ref(0, 1), STATUS_BURN, 3, NOBODY) == 0);
    CHECK(st(0, 1, STATUS_BURN) == 0);
    CHECK(count_events(EV_STATUS_RESISTED) == 1);
}

static void test_burn_thaws_freeze(void)
{
    reset("Warrior");
    put(0, 1, "Warrior");
    put(1, 1, "Warrior");

    apply_status(&game, ref(1, 1), STATUS_FREEZE, 2, NOBODY);
    apply_status(&game, ref(1, 1), STATUS_BURN, 1, NOBODY);
    CHECK(st(1, 1, STATUS_FREEZE) == 0);

    /*
        A hit that inflicts both: thawed straight away.
    */
    put_custom(0, 2, "Warrior");
    custom.inflicts[STATUS_FREEZE] = 2;
    custom.inflicts[STATUS_BURN] = 1;
    put(1, 2, "Big Goblin");

    attack(&game, ref(0, 2), creature_target(1, 2));
    CHECK(st(1, 2, STATUS_FREEZE) == 0);
    CHECK(st(1, 2, STATUS_BURN) == 1);
}

static void test_freeze_and_flinch(void)
{
    reset("Warrior");
    put(0, 1, "Warrior");
    put(0, 2, "Warrior");
    put(1, 1, "Warrior");

    apply_status(&game, ref(0, 1), STATUS_FREEZE, 1, NOBODY);
    apply_status(&game, ref(0, 2), STATUS_FLINCH, 1, NOBODY);

    CHECK(can_attack(&game, ref(0, 1)) == ACTION_CANNOT_ATTACK);
    CHECK(can_attack(&game, ref(0, 2)) == ACTION_CANNOT_ATTACK);
    CHECK(attack(&game, ref(0, 1), creature_target(1, 1)) == ACTION_CANNOT_ATTACK);

    /*
        Enemy attacks them: the frozen one can't counter,
        the flinched one can.
    */
    CHECK(attack(&game, ref(1, 1), creature_target(0, 1)) == ACTION_OK);
    CHECK(at(1, 1)->hp == 3);

    at(1, 1)->attacks_remaining = 1;
    CHECK(attack(&game, ref(1, 1), creature_target(0, 2)) == ACTION_OK);
    CHECK(at(1, 1)->hp == 1);
}

static void test_freeze_timing(void)
{
    reset_game("Warrior");
    put(0, 1, "Warrior");
    put(1, 1, "Warrior");

    begin_turn(&game);                       /* P1 freezes P2's creature */
    apply_status(&game, ref(1, 1), STATUS_FREEZE, 1, NOBODY);

    next_turn();                             /* P2: still frozen, can't attack */
    CHECK(can_attack(&game, ref(1, 1)) == ACTION_CANNOT_ATTACK);

    next_turn();                             /* end of P2's turn: thawed */
    CHECK(st(1, 1, STATUS_FREEZE) == 0);
}

static void test_invincibility(void)
{
    reset_game("Warrior");
    put(0, 1, "Warrior");
    put(1, 1, "Big Goblin");

    begin_turn(&game);                       /* P1 makes its creature invincible */
    apply_status(&game, ref(0, 1), STATUS_INVINCIBILITY, 1, NOBODY);
    apply_status(&game, ref(0, 1), STATUS_BURN, 1, NOBODY);

    next_turn();                             /* P2's turn: still protected */
    CHECK(st(0, 1, STATUS_INVINCIBILITY) == 1);

    attack(&game, ref(1, 1), creature_target(0, 1));
    CHECK(at(0, 1)->hp == 3);                /* no damage */
    CHECK(at(1, 1)->hp == 5);                /* but it still deals damage */

    CHECK(destroy_card(&game, ref(0, 1)) == 0);

    next_turn();                             /* P1: invincibility ends, then burn hits */
    CHECK(st(0, 1, STATUS_INVINCIBILITY) == 0);

    CHECK(annihilate_card(&game, ref(0, 1)) == 1);
}

static void test_invincible_status_damage(void)
{
    reset_game("Warrior");
    put(0, 1, "Warrior");
    apply_status(&game, ref(0, 1), STATUS_INVINCIBILITY, 2, NOBODY);
    apply_status(&game, ref(0, 1), STATUS_DECAY, 1, NOBODY);

    begin_turn(&game);                       /* decay prevented */
    CHECK(at(0, 1)->hp == 3);
}

static void test_parry(void)
{
    reset("Warrior");
    put(0, 1, "Warrior");                    /* 2/3 */
    put(1, 1, "Warrior");
    apply_status(&game, ref(1, 1), STATUS_PARRY, 1, NOBODY);

    attack(&game, ref(0, 1), creature_target(1, 1));

    CHECK(at(1, 1)->hp == 3);                /* parried */
    CHECK(at(0, 1)->hp == -1 || !at(0, 1)->active);  /* 2 reflected + 2 counter */
    CHECK(count_events(EV_PARRIED) == 1);
}

static void test_parry_against_parry(void)
{
    reset("Warrior");
    put(0, 1, "Warrior");
    put(1, 1, "Warrior");
    apply_status(&game, ref(0, 1), STATUS_PARRY, 1, NOBODY);
    apply_status(&game, ref(1, 1), STATUS_PARRY, 1, NOBODY);

    attack(&game, ref(0, 1), creature_target(1, 1));

    /*
        Each hit is parried and reflected once; reflected
        damage is not parried again.
    */
    CHECK(at(0, 1)->hp == 1);
    CHECK(at(1, 1)->hp == 1);
}

static void test_blight(void)
{
    reset("Warrior");
    put(0, 1, "Big Goblin");                 /* 4/7 */

    apply_status(&game, ref(0, 1), STATUS_BLIGHT, 2, NOBODY);
    CHECK(at(0, 1)->atk == 2 && at(0, 1)->hp == 5);
    CHECK(check_deaths(&game) == 0);

    apply_status(&game, ref(0, 1), STATUS_INVINCIBILITY, 1, NOBODY);
    apply_status(&game, ref(0, 1), STATUS_BLIGHT, 1, NOBODY);
    CHECK(at(0, 1)->atk == 1 && at(0, 1)->hp == 5);  /* HP loss prevented */
    CHECK(check_deaths(&game) == 0);                  /* invincible: survives */

    remove_status(&game, ref(0, 1), STATUS_INVINCIBILITY, -1);
    CHECK(check_deaths(&game) == 1);                  /* 3 blight: destroyed */
}

static void test_decay(void)
{
    reset_game("Warrior");
    put(0, 1, "Big Goblin");                 /* 4/7 */
    apply_status(&game, ref(0, 1), STATUS_DECAY, 2, NOBODY);

    begin_turn(&game);                       /* P1 */
    CHECK(at(0, 1)->hp == 5);

    next_turn();                             /* P2: decay ticks on every turn */
    CHECK(at(0, 1)->hp == 3);
    CHECK(st(0, 1, STATUS_DECAY) == 2);      /* permanent */
}

static void test_inflict_on_hit(void)
{
    reset("Warrior");
    put(0, 1, "Thief");                      /* 1/3, Poison Tip 2 */
    put(1, 1, "Big Goblin");

    attack(&game, ref(0, 1), creature_target(1, 1));
    CHECK(st(1, 1, STATUS_POISON) == 2);

    /*
        Counter-attacks inflict too.
    */
    put(1, 2, "Thief");
    put(0, 2, "Big Goblin");
    attack(&game, ref(0, 2), creature_target(1, 2));
    CHECK(st(0, 2, STATUS_POISON) == 2);

    /*
        No infliction when the hit is prevented.
    */
    put(0, 3, "Thief");
    put(1, 3, "Hobgoblin");                  /* immune to magic... */
    put(1, 4, "Skeleton");                   /* ...immune to physical */
    attack(&game, ref(0, 3), creature_target(1, 4));
    CHECK(st(1, 4, STATUS_POISON) == 0);
}

static void test_status_cleansing(void)
{
    reset("Warrior");
    put(0, 1, "Big Goblin");
    put(0, 2, "Big Goblin");
    put(1, 1, "Big Goblin");

    apply_status(&game, ref(0, 1), STATUS_POISON, 2, NOBODY);
    apply_status(&game, ref(0, 1), STATUS_DECAY, 1, NOBODY);
    apply_status(&game, ref(0, 1), STATUS_BLIGHT, 1, NOBODY);
    apply_status(&game, ref(1, 1), STATUS_POISON, 3, NOBODY);

    CHECK(count_status_on_board(&game, STATUS_POISON) == 5);

    CHECK(clear_statuses(&game, ref(0, 1), true) == 2);    /* Nullify */
    CHECK(st(0, 1, STATUS_DECAY) == 1 && st(0, 1, STATUS_BLIGHT) == 1);

    CHECK(transfer_statuses(&game, ref(0, 1), ref(0, 2)) == 2);
    CHECK(st(0, 1, STATUS_DECAY) == 0);
    CHECK(st(0, 2, STATUS_DECAY) == 1 && st(0, 2, STATUS_BLIGHT) == 1);

    CHECK(remove_status(&game, ref(1, 1), STATUS_POISON, 1) == 1);
    CHECK(clear_statuses(&game, ref(1, 1), false) == 2);   /* Void Zone */
}

/*=========================================================
    Main
=========================================================*/

int main(void)
{
    if (!load_cards(&db, "src/card_info.json"))
    {
        printf("could not load src/card_info.json (run from the repo root)\n");
        return 1;
    }

    run("combat: plain trade", test_plain_trade);
    run("combat: no attacks left", test_no_attacks_left);
    run("combat: first strike kill prevents counter", test_first_strike_kill_prevents_counter);
    run("combat: blocked first strike is still countered", test_first_strike_blocked_still_countered);
    run("combat: defender first strike", test_defender_first_strike);
    run("combat: vampirism capped at target HP", test_vampirism_capped);
    run("combat: vampirism needs survival", test_vampirism_needs_survival);
    run("combat: guardian", test_guardian);
    run("combat: cannot attack own side", test_cannot_attack_own_side);
    run("combat: death records killer", test_death_records_killer);
    run("stats: damage / heal / gain / atk", test_stat_pipeline);
    run("stats: mana never negative", test_mana_never_negative);
    run("cast: creature", test_cast_creature);
    run("cast: failures", test_cast_failures);
    run("cast: spell to graveyard", test_cast_spell_goes_to_graveyard);
    run("cast: environment replaced", test_environment_replaced);
    run("zones: draw limits", test_draw_limits);
    run("zones: return to full hand annihilates", test_return_to_full_hand_annihilates);
    run("zones: return to hand", test_return_to_hand);
    run("zones: search deck", test_search_deck);
    run("zones: spawn", test_spawn);
    run("turns: attacks refresh each own turn", test_attacks_refresh_each_own_turn);
    run("turns: mana and draw step", test_mana_and_draw_step);
    run("combat: direct attack only on an empty board", test_direct_attack);
    run("combat: healer", test_healer);
    run("combat: berserk and mana harvest", test_berserk_and_mana_harvest);
    run("combat: no reward if the killer dies", test_no_reward_if_killer_dies);
    run("turns: mana generation", test_mana_generation);
    run("game over: HP", test_game_over_hp);
    run("game over: deck out", test_game_over_deck_out);
    run("game over: draw", test_game_over_draw);
    run("status: poison ticks", test_poison_ticks);
    run("status: burn and regeneration", test_burn_and_regeneration);
    run("status: immunity", test_status_immunity);
    run("status: burn thaws freeze", test_burn_thaws_freeze);
    run("status: freeze and flinch", test_freeze_and_flinch);
    run("status: freeze timing", test_freeze_timing);
    run("status: invincibility", test_invincibility);
    run("status: invincibility blocks status damage", test_invincible_status_damage);
    run("status: parry", test_parry);
    run("status: parry against parry", test_parry_against_parry);
    run("status: blight", test_blight);
    run("status: decay", test_decay);
    run("status: inflicted on hit", test_inflict_on_hit);
    run("status: cleansing / transfer / counting", test_status_cleansing);
    run("ai: takes a good attack", test_ai_takes_good_attack);
    run("ai: avoids a bad attack", test_ai_avoids_bad_attack);
    run("ai: attacks the player on an empty board", test_ai_attacks_face);
    run("ai: heals a damaged ally", test_ai_heals);
    run("ai: casting", test_ai_casting);
    run("ai: AI vs AI games", test_ai_vs_ai_games);

    printf("\n%d checks, %d failed\n", checks, failures);

    return failures == 0 ? 0 : 1;
}
