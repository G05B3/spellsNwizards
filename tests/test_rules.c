/*
    Headless rule tests: run with `make test` from the repo
    root. No renderer is attached, so nothing is drawn and
    nothing sleeps.

    Each test sets up a GameState by hand, calls rules.h
    functions and checks the result. A recording listener
    captures emitted events.
*/

#define _DEFAULT_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "rules.h"
#include "turn.h"
#include "controller.h"
#include "status.h"
#include "effects.h"
#include "modifiers.h"
#include "netplay.h"

#include <unistd.h>
#include <sys/wait.h>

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

/*
    Per-type totals (not capped, unlike `recorded`).
*/
#define MAX_EVENT_TYPES 128
static int event_totals[MAX_EVENT_TYPES];

static void record_event(
    GameState *g,
    const GameEvent *event,
    void *context)
{
    (void)g;
    (void)context;

    if (recorded_count < MAX_RECORDED)
        recorded[recorded_count++] = event->type;

    if (event->type >= 0 && event->type < MAX_EVENT_TYPES)
        event_totals[event->type]++;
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
    at(side, slot)->uid = ++game.board.last_uid;
}

static void run(
    const char *name,
    void (*test)(void))
{
    int before = failures;

    /*
        ONLY=<text> ./tests/test_rules: run only the tests
        whose name contains <text>.
    */
    if (getenv("ONLY") != NULL && strstr(name, getenv("ONLY")) == NULL)
        return;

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
    game.players[0].hand[2] = card("Amnesia");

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
    at(1, 1)->atk = 0;                       /* ...and doesn't kill the Knight back */
    at(1, 2)->atk = 0;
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
    game.players[1].hand[0] = card("Embers");           /* no target */
    game.players[1].hand[1] = card("Goblin");
    game.players[1].hand[2] = card("Warrior");

    CHECK(ai.choose_card_to_cast(&ai, &game, 1) == 2);  /* best creature */

    game.players[1].hand[1] = NULL;
    game.players[1].hand[2] = NULL;

    CHECK(ai.choose_card_to_cast(&ai, &game, 1) == CHOICE_PASS);
    CHECK(recorded_count == 0);                         /* simulations emit nothing */
}

static int give(int player, const char *name);

/*
    The AI's turn: player 1 plays a main phase with the AI
    (both players AI-controlled, as in a real game).
*/
static void ai_main_phase(void)
{
    game.controllers[0] = &ai;
    game.controllers[1] = &ai;
    game.current_player = 1;
    set_phase(&game, PHASE_MAIN_1);
    main_phase(&game, 1);
}

/*
    Burn (Spell Sling): with plenty of HP, Blood Pact pays
    for Lightning Bolt + Fireball at the enemy on turn 1;
    near death, no Blood Pact.
*/
static void test_ai_burn_combo(void)
{
    for (int low = 0; low <= 1; low++)
    {
        reset("Warrior");
        ai = ai_controller();
        game.players[0].mana = 0;
        game.players[1].mana = 1;
        game.players[1].hp = low ? 8 : PLAYER_STARTING_HP;
        give(1, "Blood Pact");
        give(1, "Lightning Bolt");
        give(1, "Fireball");
        give(1, "Minimize");
        give(1, "Tidal Wave");

        ai_main_phase();

        if (!low)
        {
            CHECK(game.players[1].hp == PLAYER_STARTING_HP - 6);
            CHECK(game.players[0].hp == PLAYER_STARTING_HP - 4 - card("Fireball")->effects[0].amount);
        }
        else
        {
            CHECK(game.players[1].hp == 8);                   /* no Blood Pact */
            CHECK(game.players[0].hp == PLAYER_STARTING_HP - 4);
        }
    }
}

/* Turn plan: Blood Pact pays for Thought Reaper, then Brainstorm fires it. */
static void test_ai_turn_plan(void)
{
    reset("Warrior");
    ai = ai_controller();
    game.players[0].mana = 0;
    game.players[1].mana = 1;
    give(1, "Thought Reaper");
    give(1, "Blood Pact");
    give(1, "Brainstorm");
    give(1, "Nullify");                       /* nothing to cleanse: worth discarding */
    give(1, "Counter");

    ai_main_phase();
    CHECK(at(1, 1)->active && at(1, 1)->card == card("Thought Reaper"));
    CHECK(game.players[1].hp == PLAYER_STARTING_HP - 6);
    CHECK(game.players[0].hp < PLAYER_STARTING_HP);      /* Brainstorm discarded into the Reaper */
}

/* Paladin's Sword on the Reaper first, then the discards. */
static void test_ai_reaper_combo(void)
{
    reset("Warrior");
    ai = ai_controller();
    game.players[0].mana = 0;
    game.players[1].mana = 3;
    put(1, 1, "Thought Reaper");
    give(1, "Paladin's Sword");
    give(1, "Brainstorm");
    give(1, "Amnesia");
    give(1, "Counter");

    ai_main_phase();
    CHECK(at(1, 1)->atk == card("Thought Reaper")->atk + 3);
    CHECK(game.players[0].hp <= PLAYER_STARTING_HP - 2 * at(1, 1)->atk);
}

/* Harvester Crab gives the rocks' mana to the Leviathan Egg. */
static void test_ai_leviathan_egg(void)
{
    reset("Warrior");
    ai = ai_controller();
    game.players[0].mana = 0;
    game.players[1].mana = 3;
    put(1, 1, "Leviathan Egg");
    put(1, 2, "Deep Sea Rock");
    put(1, 3, "Deep Sea Rock");
    at(1, 2)->stored_mana = 2;
    at(1, 3)->stored_mana = 2;
    give(1, "Harvester Crab");

    ai_main_phase();
    CHECK(at(1, 1)->card == card("Leviathan Egg") && at(1, 1)->atk == 4);
}

/*
    Saving up: no small card when it would delay a big one,
    but only while it's safe. With an empty board, or under
    threat, the AI casts what it can.
*/
static void test_ai_saves_mana(void)
{
    int choice;

    reset("Warrior");
    ai = ai_controller();
    game.players[1].mana = 4;
    put(1, 1, "Magic Pumpkin");
    give(1, "Sea King");
    give(1, "Harvester Crab");
    game.phase = PHASE_MAIN_1;

    CHECK(ai.choose_card_to_cast(&ai, &game, 1) == CHOICE_PASS);

    at(1, 1)->active = false;                           /* empty board */
    choice = ai.choose_card_to_cast(&ai, &game, 1);
    CHECK(choice >= 0 && game.players[1].hand[choice] == card("Harvester Crab"));

    put(1, 1, "Magic Pumpkin");                         /* threatened */
    game.players[1].hp = 5;
    put(0, 1, "Warrior");
    put(0, 2, "Warrior");
    choice = ai.choose_card_to_cast(&ai, &game, 1);
    CHECK(choice >= 0 && game.players[1].hand[choice] == card("Harvester Crab"));
}

/* A hand of spells with nothing to target is worth cycling. */
static void test_ai_cycles_dead_hand(void)
{
    int choice;

    reset("Warrior");
    ai = ai_controller();
    game.players[1].mana = 5;
    give(1, "Brainstorm");
    give(1, "Nullify");
    give(1, "Nullify");
    give(1, "Counter");
    give(1, "Disenchant");
    game.phase = PHASE_MAIN_1;

    choice = ai.choose_card_to_cast(&ai, &game, 1);
    CHECK(choice >= 0 && game.players[1].hand[choice] == card("Brainstorm"));
}

/*
    Replay: a game is fully decided by its seed and its
    decisions. Record what two AIs decide in real games,
    then replay those decisions alone (no AI) with the same
    seed: the state must match after every turn. This is
    what multiplayer (lockstep) relies on.
*/
enum { DECIDE_CAST, DECIDE_ATTACK, DECIDE_TARGET, DECIDE_RESPONSE, DECIDE_MULLIGAN, DECIDE_BOTTOM };

typedef struct
{
    int kind;
    int value;
    SlotRef attacker;
    Target target;
} Decision;

#define MAX_DECISIONS 20000
#define MAX_REPLAY_TURNS 400

static Decision decisions[MAX_DECISIONS];
static int decision_count;
static int decision_pos;
static bool replaying;
static bool replay_desync;
static Controller replay_ai;

/*
    Recording: ask the AI and store the answer. Replaying:
    hand back the stored answer (the kind must match, or
    the games have drifted apart).
*/
static Decision *next_decision(
    int kind)
{
    if (!replaying)
    {
        if (decision_count >= MAX_DECISIONS)
            return NULL;

        decisions[decision_count].kind = kind;
        return &decisions[decision_count++];
    }

    if (decision_pos >= decision_count || decisions[decision_pos].kind != kind)
    {
        replay_desync = true;
        return NULL;
    }

    return &decisions[decision_pos++];
}

static int replay_cast(Controller *self, GameState *g, int player)
{
    Decision *d = next_decision(DECIDE_CAST);

    (void)self;

    if (d == NULL)
        return CHOICE_PASS;

    if (!replaying)
        d->value = replay_ai.choose_card_to_cast(&replay_ai, g, player);

    return d->value;
}

static int replay_attack(Controller *self, GameState *g, int player, SlotRef *attacker, Target *target)
{
    Decision *d = next_decision(DECIDE_ATTACK);

    (void)self;

    if (d == NULL)
        return CHOICE_PASS;

    if (!replaying)
    {
        d->value = replay_ai.choose_attack(&replay_ai, g, player, &d->attacker, &d->target);
    }

    *attacker = d->attacker;
    *target = d->target;

    return d->value;
}

static int replay_target(Controller *self, GameState *g, int player,
                         const Target *options, int count, const PendingEffect *effect)
{
    Decision *d = next_decision(DECIDE_TARGET);

    (void)self;

    if (d == NULL)
        return 0;

    if (!replaying)
        d->value = replay_ai.choose_target(&replay_ai, g, player, options, count, effect);

    return d->value;
}

static int replay_response(Controller *self, GameState *g, int player)
{
    Decision *d = next_decision(DECIDE_RESPONSE);

    (void)self;

    if (d == NULL)
        return CHOICE_PASS;

    if (!replaying)
        d->value = replay_ai.choose_response(&replay_ai, g, player);

    return d->value;
}

static int replay_mulligan(Controller *self, GameState *g, int player, int taken)
{
    Decision *d = next_decision(DECIDE_MULLIGAN);

    (void)self;

    if (d == NULL)
        return 0;

    if (!replaying)
        d->value = replay_ai.choose_mulligan(&replay_ai, g, player, taken);

    return d->value;
}

static int replay_bottom(Controller *self, GameState *g, int player, int left)
{
    Decision *d = next_decision(DECIDE_BOTTOM);

    (void)self;

    if (d == NULL)
        return -1;

    if (!replaying)
        d->value = replay_ai.choose_bottom_card(&replay_ai, g, player, left);

    return d->value;
}

/*
    One game with the given decks and seed; fills `sums`
    with the checksum after each turn. Returns the number
    of turns played.
*/
static int replay_game(
    const Deck *d1,
    const Deck *d2,
    uint64_t seed,
    uint32_t *sums)
{
    static Controller wrapper;
    int turns = 0;

    wrapper.name = "Replay";
    wrapper.interactive = false;
    wrapper.choose_card_to_cast = replay_cast;
    wrapper.choose_attack = replay_attack;
    wrapper.choose_target = replay_target;
    wrapper.choose_response = replay_response;
    wrapper.choose_mulligan = replay_mulligan;
    wrapper.choose_bottom_card = replay_bottom;
    wrapper.data = NULL;

    init_game_state_with_players(&game, "A", "B");
    game.card_db = &db;
    game.controllers[0] = &wrapper;
    game.controllers[1] = &wrapper;

    add_deck_to_player(&game.players[0], d1);
    add_deck_to_player(&game.players[1], d2);
    seed_game_random(&game, seed);
    shuffle_remaining_deck(&game, 0);
    shuffle_remaining_deck(&game, 1);

    start_game(&game, PLAYER_ONE);
    mulligan_phase(&game);
    sums[turns++] = game_checksum(&game);

    while (!game.game_over && turns < MAX_REPLAY_TURNS && !replay_desync)
    {
        play_turn(&game);
        sums[turns++] = game_checksum(&game);
    }

    return turns;
}

static void test_replay_same_game(void)
{
    static DeckDatabase decks;
    static uint32_t recorded[MAX_REPLAY_TURNS], replayed[MAX_REPLAY_TURNS];
    int games = 0;

    CHECK(load_decks(&decks, &db, "decks"));
    replay_ai = ai_controller();

    for (int d = 0; d < decks.deck_count; d++)
    {
        const Deck *d1 = &decks.decks[d];
        const Deck *d2 = &decks.decks[(d + 1) % decks.deck_count];
        uint64_t seed = 1000003ULL * (uint64_t)(d + 1);
        int recorded_turns, replayed_turns;
        int first_difference = -1;

        replaying = false;
        replay_desync = false;
        decision_count = 0;
        recorded_turns = replay_game(d1, d2, seed, recorded);

        replaying = true;
        decision_pos = 0;
        replayed_turns = replay_game(d1, d2, seed, replayed);

        for (int t = 0; t < recorded_turns && t < replayed_turns; t++)
        {
            if (recorded[t] != replayed[t])
            {
                first_difference = t;
                break;
            }
        }

        CHECK(!replay_desync);
        CHECK(recorded_turns == replayed_turns);
        CHECK(first_difference < 0);
        CHECK(decision_pos == decision_count);   /* every decision used */

        if (replay_desync || first_difference >= 0)
            printf("  replay drifted: %s vs %s, turn %d\n", d1->name, d2->name, first_difference);

        games++;
    }

    /*
        A different seed gives a different game.
    */
    replaying = false;
    replay_desync = false;
    decision_count = 0;
    replay_game(&decks.decks[0], &decks.decks[1], 1, recorded);
    decision_count = 0;
    replay_game(&decks.decks[0], &decks.decks[1], 2, replayed);
    CHECK(recorded[0] != replayed[0]);

    printf("  %d games replayed turn by turn from seed + decisions\n", games);
}

/*
    Conceding: CHOICE_CONCEDE from a main phase, an attack
    phase or a response window ends the game at once, and
    a spell waiting on the stack doesn't resolve.
*/
static int concede_cast(Controller *self, GameState *g, int player)
{
    (void)self; (void)g; (void)player;
    return CHOICE_CONCEDE;
}

static int concede_attack(Controller *self, GameState *g, int player, SlotRef *a, Target *t)
{
    (void)self; (void)g; (void)player; (void)a; (void)t;
    return CHOICE_CONCEDE;
}

static int concede_response(Controller *self, GameState *g, int player)
{
    (void)self; (void)g; (void)player;
    return CHOICE_CONCEDE;
}

static void test_concede(void)
{
    Controller quitter = { 0 };

    quitter.name = "Quitter";
    quitter.choose_card_to_cast = concede_cast;
    quitter.choose_attack = concede_attack;
    quitter.choose_response = concede_response;

    /* main phase */
    reset("Warrior");
    game.controllers[0] = &quitter;
    main_phase(&game, 0);
    CHECK(game.game_over && game.winner == 1 && game.end_cause == GAME_END_CONCEDE);

    /* attack phase */
    reset("Warrior");
    game.controllers[1] = &quitter;
    attack_phase(&game, 1);
    CHECK(game.game_over && game.winner == 0 && game.end_cause == GAME_END_CONCEDE);

    /* response window: player 1 concedes when player 0 casts */
    reset("Warrior");
    game.controllers[1] = &quitter;
    game.phase = PHASE_MAIN_1;
    give(1, "Lightning Bolt");
    CHECK(cast_card(&game, 0, give(0, "Warrior")) == ACTION_OK);
    CHECK(game.game_over && game.winner == 0 && game.end_cause == GAME_END_CONCEDE);
    CHECK(count_creatures(&game, 0) == 0);      /* the Warrior never resolved */
    CHECK(game.stack_count == 0);
}

/*
    Online play, for real: the test forks, the parent hosts
    and the child joins over localhost, and two AIs play
    whole games through the protocol (handshake, decks,
    seed, every decision, a checksum after every turn).

    `mode` 0: normal games. 1: the joiner's game is changed
    on purpose (must be caught as a desync). 2: the joiner
    disconnects after the mulligans (the host wins by
    forfeit).
*/
#define NET_TEST_GAMES 3

static int net_test_listener(int *port)
{
    for (int p = 17878 + (int)(getpid() % 500); p < 65000; p += 7)
    {
        int listener = net_listen(p);

        if (listener >= 0)
        {
            *port = p;
            return listener;
        }
    }

    return -1;
}

typedef struct
{
    int finished;       // ended by the rules (or the turn limit)
    int desyncs;
    int forfeits;
    int concedes;       // won by the host because the joiner conceded

} NetTestResult;

/*
    The joiner's process reports its result as its exit code.
*/
static int net_result_code(const NetTestResult *r)
{
    return r->finished | r->desyncs << 2 | r->forfeits << 4 | r->concedes << 6;
}

/*
    One side of the match. False if the handshake failed.
*/
static bool net_test_side(
    NetGame *net,
    DeckDatabase *decks,
    int mode,
    NetTestResult *result)
{
    static GameState g;
    Controller ai = ai_controller();
    Controller local;
    Controller remote;
    int first_of_last_game = -1;
    bool host = net->host;

    memset(result, 0, sizeof(*result));

    if (!netplay_handshake(net, host ? "Host" : "Joiner", netplay_file_checksum("src/card_info.json")))
        return false;

    local = netplay_local_controller(net, &ai);
    remote = netplay_remote_controller(net, false);

    for (int n = 0; n < NET_TEST_GAMES && !net->lost; n++)
    {
        Deck mine = decks->decks[(n * 2 + (host ? 0 : 3)) % decks->deck_count];
        Deck theirs;
        uint64_t seed = 0;
        int first = 0;
        int next = 0;

        if (!netplay_send_deck(net, &mine) || !netplay_receive_deck(net, &db, &theirs))
            break;

        if (host)
        {
            /* high bits set: a plain (int) cast would go negative */
            seed = 0xF000000000000000ULL + 777ULL + (uint64_t)n * 31ULL;
            first = netplay_first_player(seed, first_of_last_game);
            first_of_last_game = first;
            netplay_send_start(net, seed, first);
        }
        else if (!netplay_receive_start(net, &seed, &first))
        {
            break;
        }

        init_game_state_with_players(&g, host ? "Host" : net->peer_name, host ? net->peer_name : "Joiner");
        g.card_db = &db;
        g.controllers[net->local_player] = &local;
        g.controllers[1 - net->local_player] = &remote;

        add_deck_to_player(&g.players[net->local_player], &mine);
        add_deck_to_player(&g.players[1 - net->local_player], &theirs);
        seed_game_random(&g, seed);
        shuffle_remaining_deck(&g, 0);
        shuffle_remaining_deck(&g, 1);

        if (mode == 1 && !host)
            g.players[PLAYER_ONE].hp += 1;      /* a game that differs */

        if (mode == 3 && !host)
            ai.choose_card_to_cast = concede_cast;  /* the joiner gives up at once */

        if (mode == 2 && !host)
        {
            netplay_begin_game(net, &g);
            start_game(&g, first);
            mulligan_phase(&g);
            net_close(&net->conn);              /* pulls the plug */
            return true;
        }

        /*
            netplay_play_game, with a turn limit: two AIs can
            stall forever (e.g. a 0 ATK attacker against a
            hand of Counters).
        */
        netplay_begin_game(net, &g);
        start_game(&g, first);
        mulligan_phase(&g);

        if (netplay_sync(net, &g))
        {
            for (int turn = 0; !g.game_over && turn < MAX_REPLAY_TURNS; turn++)
            {
                play_turn(&g);

                if (!netplay_sync(net, &g))
                    break;
            }
        }

        if (!g.game_over)
            end_game_early(&g, -1, GAME_END_RULES);     /* turn limit: a draw */

        net->game = NULL;

        if (g.end_cause == GAME_END_CONCEDE && g.winner == PLAYER_ONE)
            result->concedes++;
        else if (g.end_cause == GAME_END_DESYNC)
            result->desyncs++;
        else if (g.end_cause == GAME_END_FORFEIT)
            result->forfeits++;
        else if (g.game_over)
            result->finished++;

        if (!netplay_send_next(net, 0) || !netplay_receive_next(net, &next))
            break;
    }

    if (!net->lost)
        netplay_leave(net);

    return true;
}

static void net_test_match(
    int mode,
    NetTestResult *host_result,
    int *child_status)
{
    static DeckDatabase decks;
    static NetGame net;
    NetConnection conn;
    int port = 0;
    int listener;
    pid_t child;

    CHECK(load_decks(&decks, &db, "decks"));

    listener = net_test_listener(&port);
    CHECK(listener >= 0);

    fflush(stdout);
    child = fork();

    if (child == 0)
    {
        NetTestResult r;

        net_close_listener(listener);

        if (net_connect_begin(&conn, "127.0.0.1", port) < 0)
            _exit(10);

        if (net_connect_wait(&conn, 5000) != 1 && !net_is_open(&conn))
            _exit(11);

        netplay_init(&net, &conn, false);

        if (!net_test_side(&net, &decks, mode, &r))
            _exit(255);

        _exit(net_result_code(&r));
    }

    net_init(&conn);
    CHECK(net_accept(listener, &conn, 5000) == 1);
    net_close_listener(listener);

    netplay_init(&net, &conn, true);
    CHECK(net_test_side(&net, &decks, mode, host_result));

    *child_status = -1;

    {
        int status = 0;

        if (waitpid(child, &status, 0) == child && WIFEXITED(status))
            *child_status = WEXITSTATUS(status);
    }
}

static void test_net_match(void)
{
    NetTestResult host_result;
    NetTestResult expected;
    int child;
    char host[64];
    int port;

    /* addresses */
    CHECK(net_parse_address("192.168.1.20", host, sizeof(host), &port) &&
          strcmp(host, "192.168.1.20") == 0 && port == NET_DEFAULT_PORT);
    CHECK(net_parse_address(" box.local:9000 ", host, sizeof(host), &port) &&
          strcmp(host, "box.local") == 0 && port == 9000);
    CHECK(!net_parse_address("", host, sizeof(host), &port));
    CHECK(!net_parse_address("host:99999", host, sizeof(host), &port));
    CHECK(!net_parse_address("host:abc", host, sizeof(host), &port));

    /* who goes first: random (never out of range), then alternating */
    for (uint64_t s = 0; s < 64; s++)
    {
        uint64_t seed = s * 0x9E3779B97F4A7C15ULL;
        int first = netplay_first_player(seed, -1);

        CHECK(first == PLAYER_ONE || first == PLAYER_TWO);
        CHECK(netplay_first_player(seed, first) == 1 - first);
    }

    /* normal games: both sides finish every game, no desync */
    net_test_match(0, &host_result, &child);
    expected = (NetTestResult){ .finished = NET_TEST_GAMES };
    CHECK(memcmp(&host_result, &expected, sizeof(expected)) == 0);
    CHECK(child == net_result_code(&expected));
    printf("  %d online games (AI vs AI over localhost): host %d finished, joiner %d\n",
           NET_TEST_GAMES, host_result.finished, child & 3);

    /* a game that differs is caught at the first checksum */
    net_test_match(1, &host_result, &child);
    expected = (NetTestResult){ .desyncs = 1 };
    CHECK(memcmp(&host_result, &expected, sizeof(expected)) == 0);
    CHECK(child == net_result_code(&expected));

    /* a lost connection: the host wins by forfeit */
    net_test_match(2, &host_result, &child);
    expected = (NetTestResult){ .forfeits = 1 };
    CHECK(memcmp(&host_result, &expected, sizeof(expected)) == 0);
    CHECK(child == 0);

    /* the joiner concedes every game: both machines agree */
    net_test_match(3, &host_result, &child);
    expected = (NetTestResult){ .concedes = NET_TEST_GAMES };
    CHECK(memcmp(&host_result, &expected, sizeof(expected)) == 0);
    CHECK(child == net_result_code(&expected));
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
    int effects = 0;
    int fizzled = 0;
    int casts = 0;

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
            seed_game_random(&game, (uint64_t)rand());
            shuffle_remaining_deck(&game, 0);
            shuffle_remaining_deck(&game, 1);

            recorded_count = 0;
            memset(event_totals, 0, sizeof(event_totals));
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

            CHECK(event_totals[EV_ACTION_FAILED] == 0);

            effects += event_totals[EV_EFFECT_TRIGGERED];
            fizzled += event_totals[EV_EFFECT_FIZZLED];
            casts += event_totals[EV_CARD_CAST];
        }
    }

    printf("  %d/%d AI games finished, %d won by HP, %.1f rounds on average\n",
           finished, games, hp_wins,
           games > 0 ? (double)total_rounds / games : 0.0);
    printf("  %d cards cast, %d effects resolved, %d fizzled\n",
           casts, effects, fizzled);
    /*
        A few games can stall (the AI holds cards it should
        cast; ROADMAP Phase 9). Decks in decks/ change, so
        allow 2%.
    */
    CHECK(finished * 100 >= games * 98);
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

/* Scare: Flinch 1 on every enemy creature, none on the caster's. */
static void test_scare(void)
{
    reset_game("Warrior");
    put(0, 1, "Warrior");
    put(1, 1, "Warrior");
    put(1, 2, "Warrior");

    begin_turn(&game);
    game.players[0].mana = 1;
    game.players[0].hand[0] = card("Scare");
    CHECK(cast_card(&game, 0, 0) == ACTION_OK);
    CHECK(st(0, 1, STATUS_FLINCH) == 0);
    CHECK(st(1, 1, STATUS_FLINCH) == 1 && st(1, 2, STATUS_FLINCH) == 1);

    next_turn();                             /* P2's turn: its creatures can't attack */
    CHECK(can_attack(&game, ref(1, 1)) == ACTION_CANNOT_ATTACK);

    next_turn();                             /* end of P2's turn: flinch is over */
    CHECK(st(1, 1, STATUS_FLINCH) == 0);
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
    Effects (Phase 5)
=========================================================*/

/*
    Test controller: picks the target at (pick_side,
    pick_slot) if offered, else the first.
*/
static int pick_side = 1;
static int pick_slot = 1;

/*
    Optional queue of picks, used in order (two-target
    spells); then (pick_side, pick_slot).
*/
static int queue_side[4], queue_slot[4], queue_len = 0, queue_pos = 0;

static int pick_target(
    Controller *self,
    GameState *g,
    int player,
    const Target *options,
    int count,
    const PendingEffect *effect)
{
    (void)self; (void)g; (void)player; (void)effect;

    if (queue_pos < queue_len)
    {
        int side = queue_side[queue_pos];
        int slot = queue_slot[queue_pos];

        queue_pos++;

        for (int i = 0; i < count; i++)
        {
            if (options[i].side == side && options[i].slot == slot)
                return i;
        }
    }

    for (int i = 0; i < count; i++)
    {
        if (options[i].side == pick_side && options[i].slot == pick_slot)
            return i;
    }

    return 0;
}

static Controller picker;

static void use_picker(
    int side,
    int slot)
{
    picker = ai_controller();
    picker.choose_target = pick_target;
    pick_side = side;
    pick_slot = slot;
    queue_len = queue_pos = 0;
    game.controllers[0] = &picker;
    game.controllers[1] = &picker;
}

static int give(
    int player,
    const char *name)
{
    for (int i = 0; i < MAX_HAND_SIZE; i++)
    {
        if (game.players[player].hand[i] == NULL)
        {
            game.players[player].hand[i] = card(name);
            return i;
        }
    }

    return -1;
}

static int hand_count(
    int player)
{
    int n = 0;

    for (int i = 0; i < MAX_HAND_SIZE; i++)
        n += game.players[player].hand[i] != NULL;

    return n;
}

static void test_effect_damage_spell(void)
{
    reset("Warrior");
    put(1, 1, "Big Goblin");                 /* 4/7 */
    put(1, 2, "Warrior");                    /* 2/3 */
    use_picker(1, 2);

    CHECK(cast_card(&game, 0, give(0, "Lightning Bolt")) == ACTION_OK);
    CHECK(!at(1, 2)->active);                /* 4 magic damage kills it */
    CHECK(at(1, 1)->hp == 7);
    CHECK(count_events(EV_EFFECT_TRIGGERED) == 1);
    CHECK(last_fallen_creature(&game.board)->instance.last_damage.source_card ==
          card("Lightning Bolt"));

    /*
        Immunity applies to effect damage.
    */
    put(1, 2, "Knight");                     /* immune to magic */
    use_picker(1, 2);
    cast_card(&game, 0, give(0, "Lightning Bolt"));
    CHECK(at(1, 2)->hp == card("Knight")->hp);
}

static void test_bolt_targets_players(void)
{
    reset("Warrior");
    put(1, 1, "Big Goblin");                 /* creatures don't protect the player */
    use_picker(1, NO_SLOT);

    CHECK(cast_card(&game, 0, give(0, "Lightning Bolt")) == ACTION_OK);
    CHECK(game.players[1].hp == PLAYER_STARTING_HP - 4);
    CHECK(at(1, 1)->hp == 7);

    /* Reflected at a shielded player: the caster takes it. */
    put(1, 0, "Reflecting Shield");
    CHECK(cast_card(&game, 0, give(0, "Lightning Bolt")) == ACTION_OK);
    CHECK(game.players[1].hp == PLAYER_STARTING_HP - 4);
    CHECK(game.players[0].hp == PLAYER_STARTING_HP - 4);
}

static void test_effect_needs_target(void)
{
    reset("Warrior");

    CHECK(can_cast(&game, 0, give(0, "Embers")) == ACTION_NO_TARGET);
    CHECK(can_cast(&game, 0, give(0, "Lightning Bolt")) == ACTION_OK);   /* players */

    put(1, 1, "Warrior");
    CHECK(can_cast(&game, 0, give(0, "Vampiric Rite")) == ACTION_NO_TARGET);  /* ally only */

    put(0, 1, "Warrior");
    use_picker(0, 1);
    CHECK(cast_card(&game, 0, give(0, "Vampiric Rite")) == ACTION_OK);
    CHECK(at(0, 1)->vampirism);
    CHECK(!at(1, 1)->vampirism);
}

static void test_effect_targets_both_sides(void)
{
    PendingEffect pending;
    Target targets[MAX_TARGETS];
    const Card *embers;
    int count;

    reset("Warrior");
    put(0, 1, "Thief");
    put(0, 2, "Warrior");
    put(1, 1, "White Mage");

    embers = card("Embers");
    memset(&pending, 0, sizeof(pending));
    pending.card = embers;
    pending.effect_index = 0;
    pending.controller = 0;
    pending.source.side = -1;
    pending.source.slot = NO_SLOT;

    count = find_effect_targets(&game, &pending, targets, MAX_TARGETS);
    CHECK(count == 3);
    CHECK(targets[2].side == 1 && targets[2].slot == 1);
}

static void test_effect_inflict(void)
{
    reset("Warrior");
    put(1, 1, "Big Goblin");
    use_picker(1, 1);

    cast_card(&game, 0, give(0, "Embers"));
    CHECK(at(1, 1)->current_status[STATUS_BURN] == 5);

    /*
        On enter, on itself.
    */
    cast_card(&game, 0, give(0, "Skeleton"));
    CHECK(at(0, 1)->current_status[STATUS_DECAY] == 1);

    cast_card(&game, 0, give(0, "Armored Dragon"));
    CHECK(at(0, 2)->current_status[STATUS_INVINCIBILITY] == 1);
}

static void test_effect_army_and_buff(void)
{
    reset("Warrior");

    CHECK(cast_card(&game, 0, give(0, "King")) == ACTION_OK);
    CHECK(count_creatures(&game, 0) == 4);

    /*
        King's +1/+3 reaches the humans its Army summoned,
        not the King itself.
    */
    CHECK(at(0, 1)->atk == card("King")->atk && at(0, 1)->hp == card("King")->hp);

    for (int slot = 2; slot < BOARD_SLOTS; slot++)
    {
        const CardInstance *c = at(0, slot);

        CHECK(c->card->race[RACE_HUMAN] && c->card->cost <= 4);
        CHECK(c->hp == c->card->hp + 3 && c->max_hp == c->hp);
        CHECK(c->atk == c->card->atk + 1);
    }

    reset("Warrior");
    cast_card(&game, 0, give(0, "Commander"));
    CHECK(count_creatures(&game, 0) == 4);
    CHECK(at(0, 2)->card == card("Soldier") && at(0, 4)->card == card("Soldier"));
}

static void test_effect_buff_per_race(void)
{
    reset("Warrior");
    put(1, 1, "Wise Dragon");
    put(1, 2, "Bone Dragon");
    put(1, 3, "Warrior");
    put(0, 1, "Ancient Dragon");             /* ally dragons don't count */

    cast_card(&game, 0, give(0, "Dragonslayer"));
    CHECK(at(0, 2)->atk == 2 + 2 * 2);
    CHECK(at(0, 2)->hp == card("Dragonslayer")->hp);
}

static void test_effect_call_kin(void)
{
    reset_game("Warrior");
    put(0, 1, "Goblin Chieftain");

    begin_turn(&game);                       /* P1's turn: one goblin */
    CHECK(count_creatures(&game, 0) == 2);
    CHECK(at(0, 2)->card->race[RACE_GOBLIN] && at(0, 2)->card->cost <= 2);
    CHECK(at(0, 2)->attacks_remaining == at(0, 2)->multiple_attacks);

    next_turn();                             /* P2's turn: nothing */
    CHECK(count_creatures(&game, 0) == 2);

    next_turn();
    CHECK(count_creatures(&game, 0) == 3);
}

static void test_effect_draw_and_discard(void)
{
    reset("Warrior");
    give(1, "Warrior");
    give(1, "Warrior");
    give(1, "Warrior");

    cast_card(&game, 0, give(0, "Wise Dragon"));
    CHECK(hand_count(0) == MAX_HAND_SIZE);

    reset("Warrior");
    give(1, "Warrior");
    give(1, "Warrior");
    give(1, "Warrior");

    cast_card(&game, 0, give(0, "Amnesia"));
    CHECK(hand_count(1) == 2);

    cast_card(&game, 0, give(0, "Mind Mist"));
    CHECK(hand_count(1) == 0);

    /*
        Wise Dragon's on_death: the opponent discards 1.
    */
    give(1, "Warrior");
    give(1, "Warrior");
    put(0, 1, "Wise Dragon");
    at(0, 1)->hp = 0;
    check_deaths(&game);
    resolve_pending_effects(&game);
    CHECK(hand_count(1) == 1);

    /*
        Annihilation doesn't trigger on_death.
    */
    put(0, 1, "Wise Dragon");
    annihilate_card(&game, ref(0, 1));
    resolve_pending_effects(&game);
    CHECK(hand_count(1) == 1);
}

static void test_effect_natures_blessing(void)
{
    reset("Warrior");
    put(0, 1, "Warrior");
    put(0, 2, "Warrior");
    game.players[0].mana = 2;

    cast_card(&game, 0, give(0, "Nature's Blessing"));
    CHECK(game.players[0].mana == 2);        /* paid 2, +2 for two creatures */
    CHECK(game.players[0].hp == PLAYER_STARTING_HP + 2);
}

static void test_effect_fizzles_without_source(void)
{
    reset("Warrior");

    spawn_creature(&game, 0, card("Skeleton"));      /* queues its Decay */
    annihilate_card(&game, ref(0, 1));
    put(0, 1, "Warrior");                            /* a different creature, same slot */

    resolve_pending_effects(&game);
    CHECK(at(0, 1)->current_status[STATUS_DECAY] == 0);
    CHECK(count_events(EV_EFFECT_FIZZLED) == 1);
}

static void test_ai_picks_effect_target(void)
{
    static Controller ai;

    reset("Warrior");
    ai = ai_controller();
    game.controllers[1] = &ai;

    put(0, 1, "Big Goblin");                 /* 4 damage won't kill it */
    put(0, 2, "Knight");                     /* immune to magic */
    put(0, 3, "Archer");                     /* 2/1: killable */
    put(1, 1, "Warrior");

    CHECK(cast_card(&game, 1, give(1, "Lightning Bolt")) == ACTION_OK);
    CHECK(!at(0, 3)->active);
    CHECK(at(1, 1)->hp == 3);                /* never its own creature */
}

static void test_ai_casts_spells(void)
{
    static Controller ai;
    int bolt;

    reset("Warrior");
    ai = ai_controller();
    game.controllers[1] = &ai;
    game.players[1].mana = 1;

    put(0, 1, "Spear Goblin");               /* 2/1 first strike: killable by the bolt */
    put(0, 2, "Hobgoblin");                  /* immune to magic: the bolt is wasted on it */
    bolt = give(1, "Lightning Bolt");

    CHECK(ai.choose_card_to_cast(&ai, &game, 1) == bolt);
}

/*=========================================================
    Environments & artifacts (Phase 6)
=========================================================*/

static void cast(
    int player,
    const char *name)
{
    int index = give(player, name);

    /*
        Full hand (games started with start_game): replace
        the first card.
    */
    if (index < 0)
    {
        index = 0;
        game.players[player].hand[0] = card(name);
    }

    CHECK(cast_card(&game, player, index) == ACTION_OK);
}


/*=========================================================
    Phase 7: the casting stack
=========================================================*/

/*
    Scripted responses: each player responds with the named
    card from their hand (NULL: pass). Targets as use_picker.
*/
static const char *respond_with[PLAYER_COUNT];
static int responses_asked[PLAYER_COUNT];

static int scripted_response(
    Controller *self,
    GameState *g,
    int player)
{
    (void)self;

    responses_asked[player]++;

    if (respond_with[player] == NULL)
        return CHOICE_PASS;

    for (int i = 0; i < MAX_HAND_SIZE; i++)
    {
        if (g->players[player].hand[i] != NULL &&
            !strcmp(g->players[player].hand[i]->name, respond_with[player]))
        {
            respond_with[player] = NULL;   /* once */
            return i;
        }
    }

    return CHOICE_PASS;
}

static void use_responders(
    const char *p0,
    const char *p1,
    int side,
    int slot)
{
    use_picker(side, slot);
    picker.choose_response = scripted_response;
    respond_with[0] = p0;
    respond_with[1] = p1;
    responses_asked[0] = responses_asked[1] = 0;
}

static const GraveyardEntry *grave_top(void)
{
    if (game.board.graveyard.count == 0)
        return NULL;

    return &game.board.graveyard.entries[game.board.graveyard.count - 1];
}

static void test_stack_counter(void)
{
    reset("Warrior");
    put(1, 1, "Warrior");                    /* 2/3: a bolt kills it */
    give(1, "Counter");
    use_responders(NULL, "Counter", 1, 1);

    CHECK(cast_card(&game, 0, give(0, "Lightning Bolt")) == ACTION_OK);
    CHECK(at(1, 1)->active && at(1, 1)->hp == 3);   /* countered */
    CHECK(game.players[0].mana == 49);
    CHECK(game.players[1].mana == 48);
    CHECK(count_events(EV_CARD_COUNTERED) == 1);
    CHECK(game.stack_count == 0);

    /* The bolt resolved last: countered, on top of the graveyard. */
    CHECK(grave_top() != NULL && grave_top()->reason == GRAVE_COUNTERED &&
          !strcmp(grave_top()->card->name, "Lightning Bolt"));

    /* The caster was asked after the Counter, and passed. */
    CHECK(responses_asked[1] == 1);
}

static void test_stack_counter_the_counter(void)
{
    reset("Warrior");
    put(1, 1, "Warrior");
    give(1, "Counter");
    give(0, "Counter");
    use_responders("Counter", "Counter", 1, 1);

    CHECK(cast_card(&game, 0, give(0, "Lightning Bolt")) == ACTION_OK);
    CHECK(!at(1, 1)->active);                /* the bolt resolved */
    CHECK(count_events(EV_CARD_COUNTERED) == 1);
    CHECK(responses_asked[0] == 1);
    CHECK(responses_asked[1] == 1);          /* depth 3: no more responses */
    CHECK(game.stack_count == 0);
}

static void test_stack_rules(void)
{
    int counter;

    reset("Warrior");
    counter = give(0, "Counter");
    CHECK(can_cast(&game, 0, counter) == ACTION_NO_TARGET);   /* nothing to counter */

    /* Something on the stack: spells only, up to depth 3. */
    game.stack[0].card = card("Warrior");
    game.stack[0].caster = 1;
    game.stack_count = 1;

    CHECK(can_cast(&game, 0, counter) == ACTION_OK);
    CHECK(can_cast(&game, 0, give(0, "Goblin")) == ACTION_ONLY_SPELLS);
    CHECK(has_response(&game, 0));

    game.stack_count = MAX_STACK_DEPTH;
    CHECK(can_cast(&game, 0, counter) == ACTION_STACK_FULL);
    CHECK(!has_response(&game, 0));
    game.stack_count = 0;
}

static void test_stack_target_fizzles(void)
{
    reset("Warrior");
    put(1, 1, "Warrior");                    /* 2/3 */
    put(1, 2, "Big Goblin");
    give(1, "Lightning Bolt");

    /*
        P1 embers the Warrior; P2 responds by bolting their
        own Warrior (silly, but it leaves the target gone).
        Embers' target was picked when cast: it fizzles
        instead of moving to the Big Goblin.
    */
    use_responders(NULL, "Lightning Bolt", 1, 1);

    CHECK(cast_card(&game, 0, give(0, "Embers")) == ACTION_OK);
    CHECK(!at(1, 1)->active);
    CHECK(at(1, 2)->current_status[STATUS_BURN] == 0);
    CHECK(count_events(EV_EFFECT_FIZZLED) == 1);
}

static void test_stack_lifo(void)
{
    reset("Warrior");
    put(1, 1, "Warrior");                    /* 2/3 */
    give(1, "Vampiric Rite");

    /*
        P2 responds to the bolt with Vampiric Rite on the
        Warrior: the response resolves first (LIFO), then
        the bolt kills it anyway.
    */
    use_responders(NULL, "Vampiric Rite", 1, 1);

    CHECK(cast_card(&game, 0, give(0, "Lightning Bolt")) == ACTION_OK);

    /* Rite resolved (ability gained) before the bolt killed it. */
    CHECK(count_events(EV_ABILITY_GAINED) == 1);
    CHECK(!at(1, 1)->active);
}

static void test_void_staff(void)
{
    reset("Warrior");
    put(1, 0, "Void Staff");

    CHECK(can_cast(&game, 0, give(0, "Lightning Bolt")) == ACTION_SPELLS_LOCKED);
    CHECK(can_cast(&game, 1, give(1, "Nature's Blessing")) == ACTION_SPELLS_LOCKED);
    CHECK(can_cast(&game, 0, give(0, "Goblin")) == ACTION_OK);
}

static void test_reflecting_shield(void)
{
    int hp0;

    reset("Warrior");
    put(1, 0, "Reflecting Shield");
    put(1, 1, "Warrior");                    /* 2/3 */
    put(0, 1, "Warrior");
    use_picker(1, 1);

    /* Damage spell at a protected creature: hits the caster. */
    hp0 = game.players[0].hp;
    CHECK(cast_card(&game, 0, give(0, "Lightning Bolt")) == ACTION_OK);
    CHECK(at(1, 1)->active && at(1, 1)->hp == 3);
    CHECK(game.players[0].hp == hp0 - 4);
    CHECK(count_events(EV_SPELL_REFLECTED) == 1);

    /* Status spell: nullified. */
    CHECK(cast_card(&game, 0, give(0, "Embers")) == ACTION_OK);
    CHECK(at(1, 1)->current_status[STATUS_BURN] == 0);

    /* Spell at the protected player: nullified. */
    give(1, "Goblin");
    CHECK(cast_card(&game, 0, give(0, "Amnesia")) == ACTION_OK);
    CHECK(hand_count(1) == 1);

    /* The shield's owner's own spells work normally. */
    use_picker(0, 1);
    CHECK(cast_card(&game, 1, give(1, "Lightning Bolt")) == ACTION_OK);
    CHECK(!at(0, 1)->active);
}

static void test_ai_counters_a_threat(void)
{
    static Controller ai;
    static Controller script;

    reset("Warrior");
    put(1, 1, "Big Goblin");                 /* 4/7 */
    put(1, 2, "Spear Goblin");               /* 2/1 */
    game.players[1].mana = 2;
    give(1, "Counter");

    ai = ai_controller();
    script = ai_controller();
    script.choose_target = pick_target;
    script.choose_response = NULL;
    pick_side = 1;
    pick_slot = 1;
    game.controllers[0] = &script;
    game.controllers[1] = &ai;

    /*
        Mind Mist would discard the AI's whole hand: worth a
        Counter.
    */
    give(1, "Goblin");
    give(1, "Goblin");
    give(1, "Goblin");
    CHECK(cast_card(&game, 0, give(0, "Mind Mist")) == ACTION_OK);
    CHECK(count_events(EV_CARD_COUNTERED) == 1);
    CHECK(hand_count(1) == 3);               /* kept the goblins */
}

static void test_env_cursed_grove(void)
{
    reset_game("Warrior");
    begin_turn(&game);
    put(0, 1, "Big Goblin");
    put(1, 1, "Big Goblin");
    game.players[0].mana = 10;

    cast(0, "Cursed Grove");
    CHECK(get_environment(&game.board) != NULL);

    next_turn();                             /* P2's turn: every creature gets Poison 1 */
    CHECK(at(0, 1)->current_status[STATUS_POISON] == 1);
    CHECK(at(1, 1)->current_status[STATUS_POISON] == 1);
}

static void test_env_snow_storm(void)
{
    reset("Warrior");
    put(0, 1, "Knight");                     /* Multiple Attacks 2 */
    at(0, 1)->attacks_remaining = 2;

    cast(1, "Snow Storm");
    CHECK(at(0, 1)->attacks_remaining == 1); /* capped right away */
    CHECK(effective_attacks(&game, at(0, 1)) == 1);

    put(1, 1, "Big Goblin");
    apply_status(&game, ref(1, 1), STATUS_FREEZE, 2, NOBODY);
    CHECK(at(1, 1)->current_status[STATUS_BLIGHT] == 2);
    CHECK(at(1, 1)->current_status[STATUS_FREEZE] == 1);
    CHECK(at(1, 1)->atk == 2 && at(1, 1)->hp == 5);
}

static void test_env_graveyard(void)
{
    reset("Warrior");
    cast(0, "Graveyard");
    put(1, 2, "Warrior");
    put(0, 3, "Skeleton");

    at(1, 2)->hp = 0;
    at(0, 3)->hp = 0;
    check_deaths(&game);
    resolve_pending_effects(&game);

    CHECK(at(1, 2)->active && at(1, 2)->card == card("Skeleton"));
    CHECK(at(1, 2)->owner == 1);
    CHECK(!at(0, 3)->active);                /* undead: no skeleton */
}

static void test_env_blood_moon(void)
{
    reset_game("Warrior");
    begin_turn(&game);                       /* P1 */
    game.players[0].mana = 10;
    cast(0, "Blood Moon");
    put(0, 1, "Warrior");                    /* 2/3 */
    put(0, 2, "Goblin");                     /* 1 HP */
    put(1, 1, "Warrior");

    /*
        A death: every other creature gets +1 ATK, no HP lost.
    */
    at(1, 1)->hp = 0;
    check_deaths(&game);
    resolve_pending_effects(&game);
    CHECK(at(0, 1)->atk == 3 && at(0, 2)->atk == card("Goblin")->atk + 1);
    CHECK(game.players[1].hp == PLAYER_STARTING_HP);

    /*
        Every turn: 1 Void damage to all creatures. The Goblin
        dies, so the Warrior gets +1 ATK again.
    */
    put(1, 1, "Warrior");
    next_turn();                             /* P2's turn */
    CHECK(at(0, 1)->hp == 2 && at(1, 1)->hp == 2);
    CHECK(!at(0, 2)->active);
    CHECK(at(0, 1)->atk == 4 && at(1, 1)->atk == 3);
    CHECK(at(0, 1)->last_damage.type == ATTACK_VOID);

    next_turn();                             /* P1's turn: again */
    CHECK(at(0, 1)->hp == 1 && at(1, 1)->hp == 1);
}

static void test_env_dragons_den(void)
{
    reset("Warrior");
    CHECK(effective_cost(&game, 0, card("Armored Dragon")) == 7);

    cast(1, "Dragon's Den");
    CHECK(effective_cost(&game, 0, card("Armored Dragon")) == 5);
    CHECK(effective_cost(&game, 0, card("Warrior")) == 2);

    game.players[0].mana = 5;
    cast(0, "Armored Dragon");
    CHECK(game.players[0].mana == 0);

    put(0, 2, "Dragonslayer");               /* Berserk 1 -> 2 here */
    put(1, 1, "Goblin");
    attack(&game, ref(0, 2), creature_target(1, 1));
    CHECK(at(0, 2)->atk == 2 + 2);

    /*
        Replaced: the discount is gone.
    */
    cast(1, "Swamp");
    CHECK(effective_cost(&game, 0, card("Armored Dragon")) == 7);
}

static void test_env_scorched_lands(void)
{
    reset_game("Warrior");
    put(0, 1, "Big Goblin");
    apply_status(&game, ref(0, 1), STATUS_FREEZE, 2, NOBODY);
    game.players[1].mana = 10;
    cast(1, "Scorched Lands");

    /*
        Existing Freeze does nothing; new Freeze is resisted.
    */
    CHECK(can_attack(&game, ref(0, 1)) != ACTION_CANNOT_ATTACK);
    CHECK(apply_status(&game, ref(0, 1), STATUS_FREEZE, 1, NOBODY) == 0);

    apply_status(&game, ref(0, 1), STATUS_BURN, 1, NOBODY);
    begin_turn(&game);                       /* P1: burn ticks for 2 */
    CHECK(at(0, 1)->hp == 5);
}

static void test_env_swamp(void)
{
    reset("Warrior");
    cast(0, "Swamp");
    put(0, 1, "Warrior");                    /* physical: gains Poison Tip 1 */
    put(0, 2, "Thief");                      /* already Poison Tip 2: keeps 2 */
    put(1, 1, "Big Goblin");

    attack(&game, ref(0, 1), creature_target(1, 1));
    CHECK(at(1, 1)->current_status[STATUS_POISON] == 1);

    attack(&game, ref(0, 2), creature_target(1, 1));
    CHECK(at(1, 1)->current_status[STATUS_POISON] == 3);

    apply_status(&game, ref(1, 1), STATUS_POISON, 2, NOBODY);
    CHECK(check_deaths(&game) == 1);         /* 5 poison: dies */
}

static void test_env_underworld(void)
{
    reset_game("Warrior");
    put(0, 1, "Mana Hoarder");
    game.players[1].mana = 10;
    cast(1, "Underworld Wasteland");

    begin_turn(&game);
    CHECK(at(0, 1)->stored_mana == 0);

    put(1, 1, "Goblin");
    at(0, 1)->attacks_remaining = 1;
    {
        int mana = game.players[0].mana;

        attack(&game, ref(0, 1), creature_target(1, 1));
        CHECK(game.players[0].mana == mana); /* no Mana Harvest */
    }
}

static void test_env_spirit_haven(void)
{
    reset_game("Warrior");
    game.players[0].mana = 10;
    begin_turn(&game);
    cast(0, "Spirit Haven");
    CHECK(extra_mana_income(&game, 0) == 1 && extra_mana_income(&game, 1) == 1);

    next_turn();                             /* P2's first turn: no income yet */
    next_turn();                             /* P1: +1 +1 */
    CHECK(game.players[0].mana == 10 - card("Spirit Haven")->cost + 2);
}

static void test_artifact_ballista(void)
{
    reset_game("Warrior");
    begin_turn(&game);
    game.players[0].mana = 10;
    use_picker(1, 1);

    CHECK(can_activate(&game, 0) == ACTION_NO_ACTIVATION);
    cast(0, "Ballista");
    CHECK(at(0, ARTIFACT_SLOT)->usage == 8);

    /*
        No enemy creature: the enemy player.
    */
    CHECK(activate_artifact(&game, 0) == ACTION_OK);
    CHECK(game.players[1].hp == PLAYER_STARTING_HP - 2);
    CHECK(game.players[0].mana == 10 - 1 - 1);
    CHECK(at(0, ARTIFACT_SLOT)->usage == 7);
    CHECK(can_activate(&game, 0) == ACTION_ALREADY_ACTIVATED);

    next_turn();
    put(1, 1, "Warrior");
    next_turn();                             /* P1 again: usable, usage per activation only */
    CHECK(at(0, ARTIFACT_SLOT)->usage == 7);
    CHECK(activate_artifact(&game, 0) == ACTION_OK);
    CHECK(at(1, 1)->hp == 1);

    /*
        Last use: destroyed.
    */
    next_turn();
    next_turn();
    at(0, ARTIFACT_SLOT)->usage = 1;
    activate_artifact(&game, 0);
    CHECK(!at(0, ARTIFACT_SLOT)->active);
}

static void test_artifact_staff_turn_usage(void)
{
    reset_game("Warrior");
    begin_turn(&game);
    game.players[0].mana = 10;
    cast(0, "Necromancer's Scythe");
    put(0, 1, "Skeleton");
    apply_status(&game, ref(0, 1), STATUS_DECAY, 1, NOBODY);   /* allowed? immune */
    CHECK(at(0, 1)->current_status[STATUS_DECAY] == 0);

    for (int turn = 0; turn < 5; turn++)
    {
        next_turn();
        next_turn();
    }

    CHECK(at(0, ARTIFACT_SLOT)->active && at(0, ARTIFACT_SLOT)->usage == 1);

    next_turn();
    next_turn();                             /* 6th of its owner's turns: gone */
    CHECK(!at(0, ARTIFACT_SLOT)->active);

    /*
        Decay already on the creature before the Scythe: the
        counters stay, but do nothing while the Scythe is on
        the board, and tick again once it is gone.
    */
    reset_game("Warrior");
    begin_turn(&game);
    game.players[0].mana = 10;
    put(0, 1, "Skeleton");
    at(0, 1)->hp = at(0, 1)->max_hp = 10;
    at(0, 1)->current_status[STATUS_DECAY] = 2;
    cast(0, "Necromancer's Scythe");

    {
        int hp = at(0, 1)->hp;

        next_turn();
        next_turn();
        CHECK(at(0, 1)->hp == hp);                              /* dormant */
        CHECK(at(0, 1)->current_status[STATUS_DECAY] == 2);     /* still there */

        destroy_card(&game, ref(0, ARTIFACT_SLOT));
        next_turn();
        CHECK(at(0, 1)->hp == hp - 2);                          /* ticks again */
    }
}

static void test_ai_activates_artifact(void)
{
    static Controller ai;

    reset("Warrior");
    ai = ai_controller();
    game.controllers[1] = &ai;

    cast(1, "Ballista");
    put(0, 1, "Archer");                     /* 2/1: the ballista kills it */
    game.players[1].mana = 1;

    CHECK(ai.choose_card_to_cast(&ai, &game, 1) == CHOICE_ACTIVATE);
    CHECK(activate_artifact(&game, 1) == ACTION_OK);
    CHECK(!at(0, 1)->active);
}

/*=========================================================
    Main
=========================================================*/


/*=========================================================
    Phase 9: the ideas-file cards
=========================================================*/

static void queue_picks(
    int s1, int p1,
    int s2, int p2)
{
    queue_side[0] = s1; queue_slot[0] = p1;
    queue_side[1] = s2; queue_slot[1] = p2;
    queue_len = 2;
    queue_pos = 0;
}

static void test_fireball_same_target(void)
{
    int damage = card("Fireball")->effects[0].amount;
    int burn = card("Fireball")->effects[1].amount;

    reset("Warrior");
    put(1, 1, "Leviathan");
    put(1, 2, "Big Goblin");
    use_picker(1, 1);

    CHECK(cast_card(&game, 0, give(0, "Fireball")) == ACTION_OK);
    CHECK(at(1, 1)->hp == card("Leviathan")->hp - damage);
    CHECK(at(1, 1)->current_status[STATUS_BURN] == burn);
    CHECK(at(1, 2)->current_status[STATUS_BURN] == 0);

    /*
        At a player: the damage, no burn on anyone, and no
        "burn" message.
    */
    use_picker(1, NO_SLOT);
    recorded_count = 0;
    CHECK(cast_card(&game, 0, give(0, "Fireball")) == ACTION_OK);
    CHECK(game.players[1].hp == PLAYER_STARTING_HP - damage);
    CHECK(at(1, 1)->current_status[STATUS_BURN] == burn);
    CHECK(at(1, 2)->current_status[STATUS_BURN] == 0);
    CHECK(count_events(EV_EFFECT_TRIGGERED) == 1);
}

static void test_azroth_three_statuses(void)
{
    reset("Warrior");
    put(1, 1, "Leviathan");
    use_picker(1, 1);

    CHECK(cast_card(&game, 0, give(0, "Azroth")) == ACTION_OK);
    CHECK(at(1, 1)->current_status[STATUS_BURN] == 3);
    CHECK(at(1, 1)->current_status[STATUS_POISON] == 2);
    CHECK(at(1, 1)->current_status[STATUS_FLINCH] == 1);
}

static void test_zombie_blights_killer(void)
{
    reset("Warrior");
    put(0, 1, "Blue Mage");          /* magic: zombies are immune to physical */
    put(1, 1, "Zombie");
    at(1, 1)->hp = 1;
    at(1, 1)->atk = 0;

    CHECK(attack(&game, ref(0, 1), creature_target(1, 1)) == ACTION_OK);
    CHECK(!at(1, 1)->active);
    CHECK(at(0, 1)->current_status[STATUS_BLIGHT] == 1);
    CHECK(at(0, 1)->atk == 1);
}

static void test_whenever_enters(void)
{
    reset("Warrior");
    put(0, 1, "Elf Monk");

    spawn_creature(&game, 0, card("Elf Warrior"));
    resolve_pending_effects(&game);
    CHECK(at(0, 1)->current_status[STATUS_REGENERATION] == 1);

    /* Not for enemies or non-elves. */
    spawn_creature(&game, 1, card("Elf Warrior"));
    spawn_creature(&game, 0, card("Warrior"));
    resolve_pending_effects(&game);
    CHECK(at(0, 1)->current_status[STATUS_REGENERATION] == 1);
}

static void test_remoras_dont_loop(void)
{
    reset("Warrior");
    put(0, 1, "Remora");
    put(0, 2, "Remora");
    use_picker(0, 1);

    CHECK(cast_card(&game, 0, give(0, "Paladin's Sword")) == ACTION_OK);
    CHECK(at(0, 1)->atk == 3);
    CHECK(at(0, 2)->atk == 1);       /* +1 once, no ping-pong */
}

static void test_dragon_king(void)
{
    reset("Warrior");
    put(0, 1, "Flaming Dragon");
    put(1, 1, "Ancient Dragon");
    use_picker(1, 1);

    CHECK(cast_card(&game, 0, give(0, "Dragon King")) == ACTION_OK);
    CHECK(at(0, 1)->atk == 4 + 3);   /* 3 dragons on the board */
    CHECK(at(0, 2)->atk == 4 + 3);
    CHECK(at(1, 1)->atk == card("Ancient Dragon")->atk);

    spawn_creature(&game, 0, card("Dragon Egg"));
    resolve_pending_effects(&game);
    CHECK(at(0, 3)->atk == 2);       /* whenever an ally dragon enters: +2 ATK */
}

static void test_return_effects(void)
{
    reset("Warrior");
    put(0, 1, "Warrior");
    put(1, 1, "Big Goblin");
    use_picker(0, 1);

    CHECK(cast_card(&game, 0, give(0, "Tidecaller")) == ACTION_OK);
    CHECK(!at(0, 1)->active);
    CHECK(game.players[0].hand[0] == card("Warrior"));

    use_picker(1, 1);
    game.players[1].mana = 0;
    CHECK(cast_card(&game, 0, give(0, "Undertow")) == ACTION_OK);
    CHECK(!at(1, 1)->active);
    CHECK(hand_count(1) == 1);
    CHECK(game.players[1].mana == card("Big Goblin")->cost);

    /* Tidal Wave: cost <= 3 only, both sides. */
    reset("Warrior");
    put(0, 1, "Warrior");
    put(1, 1, "Big Goblin");
    put(1, 2, "Soldier");
    CHECK(cast_card(&game, 0, give(0, "Tidal Wave")) == ACTION_OK);
    CHECK(!at(0, 1)->active);
    CHECK(at(1, 1)->active);
    CHECK(!at(1, 2)->active);
}

static void test_transform_and_destroy(void)
{
    reset("Warrior");
    put(1, 1, "Big Goblin");
    put(1, 0, "Ballista");
    use_picker(1, 1);

    CHECK(cast_card(&game, 0, give(0, "Minimize")) == ACTION_OK);
    CHECK(at(1, 1)->card == card("Minion"));

    use_picker(1, 0);
    CHECK(cast_card(&game, 0, give(0, "Disenchant")) == ACTION_OK);
    CHECK(!at(1, 0)->active);

    /* Rebirth: a fresh copy. */
    put(1, 2, "Warrior");
    at(1, 2)->hp = 1;
    at(1, 2)->current_status[STATUS_POISON] = 2;
    use_picker(1, 2);
    CHECK(cast_card(&game, 0, give(0, "Rebirth")) == ACTION_OK);
    CHECK(at(1, 2)->hp == 3);
    CHECK(at(1, 2)->current_status[STATUS_POISON] == 0);

    /* Grand Wizard annihilates, even through Invincibility. */
    at(1, 2)->current_status[STATUS_INVINCIBILITY] = 2;
    CHECK(cast_card(&game, 0, give(0, "Grand Wizard")) == ACTION_OK);
    CHECK(!at(1, 2)->active);
}

static void test_curse_transfer(void)
{
    reset("Warrior");
    put(1, 1, "Warrior");
    put(1, 2, "Big Goblin");
    at(1, 1)->current_status[STATUS_POISON] = 2;
    at(1, 1)->current_status[STATUS_BURN] = 1;
    use_picker(1, 1);
    queue_picks(1, 1, 1, 2);

    CHECK(cast_card(&game, 0, give(0, "Curse Transfer")) == ACTION_OK);
    CHECK(at(1, 1)->current_status[STATUS_POISON] == 0);
    CHECK(at(1, 2)->current_status[STATUS_POISON] == 2);
    CHECK(at(1, 2)->current_status[STATUS_BURN] == 1);
}

static void test_conditions_and_eggs(void)
{
    reset("Warrior");
    put(0, 1, "Leviathan Egg");

    queue_turn_start_effects(&game, 0);
    resolve_pending_effects(&game);
    CHECK(at(0, 1)->card == card("Leviathan Egg"));     /* 0 ATK */

    at(0, 1)->atk = 5;
    queue_turn_start_effects(&game, 0);
    resolve_pending_effects(&game);
    CHECK(at(0, 1)->card == card("Leviathan"));

    /* Dragon Egg: only a death by Decay hatches it. */
    reset("Warrior");
    put(0, 1, "Dragon Egg");
    {
        DamageInfo info = make_damage(&game, ATTACK_NONE, DAMAGE_STATUS, ref(-1, NO_SLOT));

        info.status = STATUS_DECAY;
        deal_damage(&game, ref(0, 1), 10, &info);
    }
    resolve_pending_effects(&game);
    CHECK(count_creatures(&game, 0) == 1);
    CHECK(at(0, 1)->active && at(0, 1)->card->race[RACE_DRAGON]);

    reset("Warrior");
    put(0, 1, "Dragon Egg");
    put(1, 1, "Blue Mage");
    at(1, 1)->atk = 10;
    CHECK(attack(&game, ref(1, 1), creature_target(0, 1)) == ACTION_OK);
    CHECK(count_creatures(&game, 0) == 0);
}

static void test_mana_burst_and_drain(void)
{
    reset("Warrior");
    game.players[0].mana = 6;
    use_picker(1, NO_SLOT);

    CHECK(cast_card(&game, 0, give(0, "Mana Burst")) == ACTION_OK);
    CHECK(game.players[0].mana == 0);
    CHECK(game.players[1].hp == PLAYER_STARTING_HP - (6 - card("Mana Burst")->cost));

    reset("Warrior");
    put(1, 1, "Warrior");
    use_picker(1, 1);
    CHECK(cast_card(&game, 0, give(0, "Draining Song")) == ACTION_OK);
    CHECK(!at(1, 1)->active);
    CHECK(game.players[0].hp == PLAYER_STARTING_HP + 3);   /* only what was dealt */
}

static void test_plague(void)
{
    reset("Warrior");
    put(1, 1, "Leviathan");
    put(1, 2, "Leviathan");
    at(1, 1)->current_status[STATUS_BLIGHT] = 1;

    CHECK(cast_card(&game, 0, give(0, "Plague")) == ACTION_OK);
    CHECK(!at(1, 1)->active);        /* 1 + 1 + 1 = 3: destroyed */
    CHECK(at(1, 2)->current_status[STATUS_BLIGHT] == 1);
}

static void test_hydra_respawns(void)
{
    reset("Warrior");
    put(0, 1, "Ancient Hydra");
    at(0, 1)->current_status[STATUS_BURN] = 1;
    CHECK(destroy_card(&game, ref(0, 1)) == 1);
    resolve_pending_effects(&game);

    CHECK(count_creatures(&game, 0) == 1);
    CHECK(at(0, 1)->card == card("Ancient Hydra"));
    CHECK(at(0, 1)->multiple_attacks == 1);
    CHECK(at(0, 1)->current_status[STATUS_POISON] == 2);

    /* Without (non-permanent) counters: no new hydra. */
    at(0, 1)->current_status[STATUS_POISON] = 0;
    CHECK(destroy_card(&game, ref(0, 1)) == 1);
    resolve_pending_effects(&game);
    CHECK(count_creatures(&game, 0) == 0);
}

static void test_scaling_effects(void)
{
    /* Elf Veteran: +ATK per HP gained. */
    reset("Warrior");
    put(0, 1, "Elf Veteran");
    at(0, 1)->hp = 1;
    heal_creature(&game, ref(0, 1), 5);
    resolve_pending_effects(&game);
    CHECK(at(0, 1)->atk == 2 + 1);   /* healed 1 (max HP 2) */

    /* Flame Bearer: +1/+1 per Burn counter; immune to Burn. */
    reset("Warrior");
    put(1, 1, "Leviathan");
    at(1, 1)->current_status[STATUS_BURN] = 4;
    CHECK(cast_card(&game, 0, give(0, "Flame Bearer")) == ACTION_OK);
    CHECK(at(0, 1)->atk == card("Flame Bearer")->atk + 4);
    CHECK(at(0, 1)->hp == card("Flame Bearer")->hp + 4);
    CHECK(at(0, 1)->current_status[STATUS_REGENERATION] == 0);
    CHECK(apply_status(&game, ref(0, 1), STATUS_BURN, 3, NOBODY) == 0);

    /*
        Plague Bearer: +1/+1 per Poison counter; with at
        most 3 on the board, Blight 1 to all other creatures;
        immune to Poison.
    */
    reset("Warrior");
    put(1, 1, "Leviathan");
    at(1, 1)->current_status[STATUS_POISON] = 2;
    CHECK(cast_card(&game, 0, give(0, "Plague Bearer")) == ACTION_OK);
    CHECK(at(0, 1)->atk == card("Plague Bearer")->atk + 2);
    CHECK(at(0, 1)->current_status[STATUS_BLIGHT] == 0);
    CHECK(at(1, 1)->current_status[STATUS_BLIGHT] == 1);
    CHECK(apply_status(&game, ref(0, 1), STATUS_POISON, 3, NOBODY) == 0);

    reset("Warrior");
    put(1, 1, "Leviathan");
    at(1, 1)->current_status[STATUS_POISON] = 4;
    CHECK(cast_card(&game, 0, give(0, "Plague Bearer")) == ACTION_OK);
    CHECK(at(1, 1)->current_status[STATUS_BLIGHT] == 0);      /* 4+ counters: no blight */

    /* an empty board: it survives its own Blight (it isn't hit) */
    reset("Warrior");
    CHECK(cast_card(&game, 0, give(0, "Plague Bearer")) == ACTION_OK);
    CHECK(count_creatures(&game, 0) == 1);

    /* Harvester Crab: the rocks' stored mana becomes ATK. */
    reset("Warrior");
    put(0, 1, "Deep Sea Rock");
    put(0, 2, "Deep Sea Rock");
    put(0, 3, "Shoal Fish");
    at(0, 1)->stored_mana = 2;
    at(0, 2)->stored_mana = 1;
    game.players[0].mana = 3;
    use_picker(0, 3);
    CHECK(cast_card(&game, 0, give(0, "Harvester Crab")) == ACTION_OK);
    CHECK(!at(0, 1)->active && !at(0, 2)->active);
    CHECK(at(0, 3)->atk == 1 + 3);
    CHECK(game.players[0].mana == 0);  /* the rocks' mana isn't paid out */

    /* Sea King's Trident: Sea King deals twice its ATK. */
    reset("Warrior");
    put(0, 1, "Sea King");
    queue_picks(0, 1, 1, NO_SLOT);
    use_picker(0, 1);
    queue_picks(0, 1, 1, NO_SLOT);
    CHECK(cast_card(&game, 0, give(0, "Sea King's Trident")) == ACTION_OK);
    CHECK(at(0, 1)->atk == 6);
    CHECK(game.players[1].hp == PLAYER_STARTING_HP - 12);
}

static void test_deep_sea_kingdom(void)
{
    reset("Warrior");
    put(0, 1, "Kraken");
    put(0, 2, "Commander");
    put(0, 3, "Leviathan Egg");
    init_card_instance(&game.board.environment, card("Deep Sea Kingdom"), 0);

    CHECK(effective_attacks(&game, at(0, 1)) == card("Kraken")->multiple_attacks + 1);
    CHECK(effective_attacks(&game, at(0, 2)) == 1);
    CHECK(effective_attacks(&game, at(0, 3)) == 0);

    put(0, 4, "Warrior");
    CHECK(apply_status(&game, ref(0, 4), STATUS_BURN, 2, ref(-1, NO_SLOT)) == 0);
}

static void test_necromance(void)
{
    reset("Warrior");
    put(1, 1, "Big Goblin");
    CHECK(destroy_card(&game, ref(1, 1)) == 1);

    CHECK(cast_card(&game, 0, give(0, "Necromance")) == ACTION_OK);
    CHECK(at(0, 1)->card == card("Skeleton"));
    CHECK(at(0, 1)->atk == card("Big Goblin")->atk);
    CHECK(at(0, 1)->max_hp == card("Big Goblin")->hp);
    CHECK(at(0, 1)->current_status[STATUS_DECAY] == 1);
}

static void test_hand_and_deck_effects(void)
{
    reset("Warrior");
    put(0, 1, "Pyromancer");

    queue_before_draw_effects(&game, 0);
    resolve_pending_effects(&game);
    queue_before_draw_effects(&game, 0);
    resolve_pending_effects(&game);
    CHECK(hand_count(0) == 1);       /* one Embers, not two */

    /*
        Before the draw: a hand of 4 gets the Embers, then
        is full and skips the draw.
    */
    reset_game("Warrior");
    begin_turn(&game);                       /* P1 */
    next_turn();                             /* P2 */
    put(0, 1, "Pyromancer");
    game.players[0].hand[4] = NULL;
    for (int i = 0; i < 4; i++)
        game.players[0].hand[i] = card("Warrior");
    next_turn();                             /* P1 */
    CHECK(hand_count(0) == MAX_HAND_SIZE);
    {
        int embers = 0;

        for (int i = 0; i < MAX_HAND_SIZE; i++)
            embers += game.players[0].hand[i] == card("Embers");
        CHECK(embers == 1);
    }

    reset("Warrior");
    game.players[0].deck.cards[17] = card("Ballista");
    CHECK(cast_card(&game, 0, give(0, "Blacksmith")) == ACTION_OK);
    CHECK(game.players[0].hand[0] == card("Ballista"));

    /* Blacksmith's death: +2 Usage. */
    put(0, 0, "Ballista");
    {
        int usage = at(0, 0)->usage;

        CHECK(destroy_card(&game, ref(0, 1)) == 1);
        resolve_pending_effects(&game);
        CHECK(at(0, 0)->usage == usage + 2);
    }
}

static void test_bloodmoon_and_minotaur(void)
{
    reset("Warrior");
    put(0, 1, "Bloodmoon Vampire");
    put(0, 2, "Minotaur");
    put(1, 1, "Warrior");
    put(1, 2, "Warrior");

    CHECK(attack(&game, ref(0, 2), creature_target(1, 1)) == ACTION_OK);
    CHECK(!at(1, 1)->active);
    CHECK(at(0, 2)->current_status[STATUS_PARRY] == 1);      /* on kill */
    CHECK(at(0, 1)->max_hp == 2 + 1);                        /* a creature died */
}



/* Brainstorm: discard the hand, then draw that many. */
static void test_brainstorm(void)
{
    reset("Warrior");
    give(0, "Goblin");
    give(0, "Goblin");
    give(0, "Goblin");
    game.players[0].deck_position = 0;

    cast(0, "Brainstorm");
    CHECK(hand_count(0) == 3);
    CHECK(game.players[0].deck_position == 3);
    for (int i = 0; i < MAX_HAND_SIZE; i++)
        CHECK(game.players[0].hand[i] == NULL ||
              strcmp(game.players[0].hand[i]->name, "Warrior") == 0);
}

/* Thought Reaper: magic damage equal to its ATK to the enemy, per card you discard. */
static void test_thought_reaper(void)
{
    reset("Warrior");
    put(0, 1, "Thought Reaper");
    give(0, "Goblin");
    give(0, "Goblin");
    give(1, "Goblin");

    game.board.cards[0][1].atk = 3;          /* damage = its ATK, per discard */
    cast(0, "Brainstorm");                   /* discards 2: 2 x 3 damage */
    CHECK(game.players[1].hp == PLAYER_STARTING_HP - 6);
    CHECK(game.players[0].hp == PLAYER_STARTING_HP);

    discard_card(&game, 1, 0);               /* the enemy's discard: nothing */
    resolve_pending_effects(&game);
    CHECK(game.players[1].hp == PLAYER_STARTING_HP - 6);
}

/* Realm of Oblivion: hands discarded; no draw step with 1+ cards; other draws hurt. */
static void test_realm_of_oblivion(void)
{
    reset_game("Warrior");
    begin_turn(&game);
    game.players[0].mana = 3;
    cast(0, "Realm of Oblivion");
    CHECK(game.board.environment.active);
    CHECK(hand_count(0) == 0 && hand_count(1) == 0);

    next_turn();                             /* P2: empty hand, draws */
    CHECK(hand_count(1) == 1);
    CHECK(game.players[1].hp == PLAYER_STARTING_HP);

    next_turn();                             /* P1: draws */
    CHECK(hand_count(0) == 1);
    next_turn();                             /* P2: 1 card, no draw */
    CHECK(hand_count(1) == 1);

    draw_cards(&game, 0, 1);                 /* a draw outside the draw step */
    resolve_pending_effects(&game);
    CHECK(game.players[0].hp == PLAYER_STARTING_HP - 1);
}

static int deck_count(
    int player,
    const char *name)
{
    int n = 0;

    for (int i = game.players[player].deck_position; i < DECK_SIZE; i++)
        n += game.players[player].deck.cards[i] == card(name);

    for (int i = 0; i < MAX_HAND_SIZE; i++)
        n += game.players[player].hand[i] == card(name);

    return n;
}

/* Mulligan: the hand goes back, a new 5; London bottom. */
static void test_mulligan_rules(void)
{
    reset("Warrior");

    for (int i = 0; i < DECK_SIZE; i += 2)  /* half Goblins */
        game.players[0].deck.cards[i] = card("Goblin");

    start_game(&game, PLAYER_ONE);
    CHECK(hand_count(0) == OPENING_HAND_SIZE);

    mulligan(&game, 0);
    CHECK(hand_count(0) == OPENING_HAND_SIZE);
    CHECK(game.players[0].deck_position == OPENING_HAND_SIZE);
    CHECK(game.mulligans_taken[0] == 1);
    CHECK(deck_count(0, "Goblin") == DECK_SIZE / 2);  /* no card lost or copied */

    for (int i = 0; i < MAX_HAND_SIZE; i++)
        if (game.players[0].hand[i] != NULL)
        {
            Card *put = game.players[0].hand[i];

            CHECK(put_on_bottom(&game, 0, i));
            CHECK(game.players[0].deck.cards[DECK_SIZE - 1] == put);
            break;
        }

    CHECK(hand_count(0) == OPENING_HAND_SIZE - 1);
    CHECK(game.players[0].deck_position == OPENING_HAND_SIZE - 1);
    CHECK(deck_count(0, "Goblin") == DECK_SIZE / 2);
}

/* AI: keeps a hand with a cheap creature, mulligans one without. */
static void test_ai_mulligan(void)
{
    static Controller ai_a;

    ai_a = ai_controller();

    reset("Warrior");                        /* cost 2: keep */
    game.controllers[0] = game.controllers[1] = &ai_a;

    for (int i = 0; i < DECK_SIZE; i++)
        game.players[1].deck.cards[i] = card("Armored Dragon");

    start_game(&game, PLAYER_ONE);
    mulligan_phase(&game);

    CHECK(game.mulligans_taken[0] == 0 && hand_count(0) == OPENING_HAND_SIZE);

    /*
        Only dragons: two mulligans, then two cards on the
        bottom (a 3-card hand).
    */
    CHECK(game.mulligans_taken[1] == MAX_MULLIGANS);
    CHECK(hand_count(1) == OPENING_HAND_SIZE - MAX_MULLIGANS);
    CHECK(game.players[1].deck_position == OPENING_HAND_SIZE - MAX_MULLIGANS);
}

static void test_godhood(void)
{
    reset("Warrior");
    game.current_player = 0;
    game.players[0].hp = GOD_HP - 1;
    game.players[1].hp = GOD_HP + 50;     /* only checked on its own turn */
    end_turn(&game);
    CHECK(!game.game_over);

    game.players[1].hp = GOD_HP;
    end_turn(&game);
    CHECK(game.game_over && game.winner == 1);
}

static void test_dragon_egg_never_an_egg(void)
{
    for (int i = 0; i < 30; i++)
    {
        DamageInfo info;

        reset("Warrior");
        put(0, 1, "Dragon Egg");
        info = make_damage(&game, ATTACK_NONE, DAMAGE_STATUS, ref(-1, NO_SLOT));
        info.status = STATUS_DECAY;
        deal_damage(&game, ref(0, 1), 10, &info);
        resolve_pending_effects(&game);
        CHECK(at(0, 1)->active && at(0, 1)->card != card("Dragon Egg"));
    }
}


/* Amnesia / Mind Mist: target player, the caster included. */
static void test_target_player_discard(void)
{
    reset("Warrior");
    give(0, "Goblin");
    give(0, "Goblin");
    give(1, "Goblin");

    use_picker(0, NO_SLOT);                  /* the caster picks themselves */
    cast(0, "Amnesia");
    CHECK(hand_count(0) == 1);
    CHECK(hand_count(1) == 1);

    use_picker(1, NO_SLOT);
    give(1, "Goblin");
    cast(0, "Mind Mist");
    CHECK(hand_count(1) == 0);
    CHECK(hand_count(0) == 1);

    CHECK(card("Amnesia")->cost == 2);
    CHECK(card("Mind Mist")->cost == 4);
    CHECK(card("Book of Wisdom")->cost == 2);
}

/* Soul Collector: +1 ATK whenever any creature dies. */
static void test_soul_collector(void)
{
    reset("Warrior");
    put(0, 1, "Soul Collector");
    put(0, 2, "Goblin");
    put(1, 1, "Goblin");

    at(1, 1)->hp = 0;
    at(0, 2)->hp = 0;
    check_deaths(&game);
    resolve_pending_effects(&game);
    CHECK(at(0, 1)->atk == card("Soul Collector")->atk + 2);
}

/* Blood Pact / Life Shield: HP paid as a cost. */
static void test_hp_cost_spells(void)
{
    reset("Warrior");
    game.players[0].mana = 0;

    cast(0, "Blood Pact");
    CHECK(game.players[0].hp == PLAYER_STARTING_HP - 6);
    CHECK(game.players[0].mana == 3);
    CHECK(game.players[1].hp == PLAYER_STARTING_HP);

    put(0, 1, "Goblin");
    use_picker(0, 1);
    cast(0, "Life Shield");
    CHECK(game.players[0].hp == PLAYER_STARTING_HP - 10);
    CHECK(at(0, 1)->current_status[STATUS_INVINCIBILITY] == 1);
}

/* Guardian Angel: Guardian, immunities, +4 HP on enter. */
static void test_guardian_angel(void)
{
    reset("Warrior");
    cast(0, "Guardian Angel");
    CHECK(game.players[0].hp == PLAYER_STARTING_HP + 4);
    CHECK(at(0, 1)->guardian);

    apply_status(&game, ref(0, 1), STATUS_POISON, 2, ref(1, 1));
    apply_status(&game, ref(0, 1), STATUS_BLIGHT, 1, ref(1, 1));
    CHECK(at(0, 1)->current_status[STATUS_POISON] == 0);
    CHECK(at(0, 1)->current_status[STATUS_BLIGHT] == 0);
}

/* Soul Offering: destroy your creatures, gain their total HP. */
static void test_soul_offering(void)
{
    reset("Warrior");
    put(0, 1, "Big Goblin");                 /* 7 HP */
    put(0, 2, "Goblin");
    put(0, 3, "Goblin");
    at(0, 3)->current_status[STATUS_INVINCIBILITY] = 1;  /* not destroyed: not counted */
    put(1, 1, "Goblin");

    int expected = PLAYER_STARTING_HP + at(0, 1)->hp + at(0, 2)->hp;

    cast(0, "Soul Offering");
    CHECK(!at(0, 1)->active && !at(0, 2)->active);
    CHECK(at(0, 3)->active);
    CHECK(at(1, 1)->active);
    CHECK(game.players[0].hp == expected);
}

/* Soul Burst: destroy an ally, deal its ATK (its attack type). */
static void test_soul_burst(void)
{
    reset("Warrior");
    put(0, 1, "Big Goblin");                 /* 4 ATK, physical */
    put(1, 1, "Big Goblin");

    use_picker(0, 1);
    queue_side[0] = 0; queue_slot[0] = 1;    /* destroy: my Big Goblin */
    queue_side[1] = 1; queue_slot[1] = NO_SLOT;  /* damage: the enemy player */
    queue_len = 2;
    cast(0, "Soul Burst");
    CHECK(!at(0, 1)->active);
    CHECK(game.players[1].hp == PLAYER_STARTING_HP - 4);

    /* A Blue Mage's magic hits Commander (immune to Magic) for nothing. */
    put(0, 1, "Blue Mage");
    put(1, 2, "Commander");
    use_picker(0, 1);
    queue_side[0] = 0; queue_slot[0] = 1;
    queue_side[1] = 1; queue_slot[1] = 2;
    queue_len = 2;
    int hp = at(1, 2)->hp;
    cast(0, "Soul Burst");
    CHECK(!at(0, 1)->active);
    CHECK(at(1, 2)->hp == hp);

    /* No ally creature: can't be cast. */
    CHECK(cast_card(&game, 0, give(0, "Soul Burst")) != ACTION_OK);
}

/*=========================================================
    Responses to attacks
=========================================================*/

/* Freeze in response: the attack is stopped, and used up. */
static void test_attack_response_freeze(void)
{
    reset("Warrior");
    put(0, 1, "Big Goblin");                 /* 4/7 */
    put(1, 1, "Warrior");                    /* 2/3 */
    give(1, "Frostbite");
    use_responders(NULL, "Frostbite", 0, 1); /* freeze the attacker */

    CHECK(attack(&game, ref(0, 1), creature_target(1, 1)) == ACTION_OK);
    CHECK(responses_asked[1] == 1);
    CHECK(at(1, 1)->active && at(1, 1)->hp == 3);
    CHECK(at(0, 1)->hp == 7);                /* no counter-attack either */
    CHECK(at(0, 1)->attacks_remaining == 1); /* 1 of its 2 attacks used up */
    CHECK(count_events(EV_ATTACK_FIZZLED) == 1);
    CHECK(count_events(EV_ATTACK_RESOLVED) == 1);
    CHECK(game.stack_count == 0);
}

/* The attacker counters the defender's response: the attack goes through. */
static void test_attack_response_countered(void)
{
    reset("Warrior");
    put(0, 1, "Big Goblin");
    put(1, 1, "Warrior");
    give(1, "Frostbite");
    give(0, "Counter");
    use_responders("Counter", "Frostbite", 0, 1);

    CHECK(attack(&game, ref(0, 1), creature_target(1, 1)) == ACTION_OK);
    CHECK(count_events(EV_CARD_COUNTERED) == 1);
    CHECK(!at(1, 1)->active);                /* 4 damage */
    CHECK(at(0, 1)->current_status[STATUS_FREEZE] == 0);
    CHECK(count_events(EV_ATTACK_FIZZLED) == 0);
}

/* Counter can't respond to an attack (only to cards). */
static void test_attack_cannot_be_countered(void)
{
    reset("Warrior");
    put(0, 1, "Big Goblin");
    put(1, 1, "Warrior");
    give(1, "Counter");
    use_responders(NULL, "Counter", 0, 1);

    CHECK(attack(&game, ref(0, 1), creature_target(1, 1)) == ACTION_OK);
    CHECK(responses_asked[1] == 0);          /* no castable response: not asked */
    CHECK(hand_count(1) == 1);
    CHECK(!at(1, 1)->active);
}

/* The attacker dies in response; Scare flinches it; direct attacks open a window. */
static void test_attack_response_other(void)
{
    reset("Warrior");
    put(0, 1, "Warrior");                    /* 2/3: a bolt kills it */
    put(1, 1, "Warrior");
    give(1, "Lightning Bolt");
    use_responders(NULL, "Lightning Bolt", 0, 1);

    CHECK(attack(&game, ref(0, 1), creature_target(1, 1)) == ACTION_OK);
    CHECK(!at(0, 1)->active);
    CHECK(at(1, 1)->hp == 3);
    CHECK(count_events(EV_ATTACK_FIZZLED) == 1);

    put(0, 1, "Big Goblin");
    give(1, "Scare");
    use_responders(NULL, "Scare", 0, 1);
    CHECK(attack(&game, ref(0, 1), creature_target(1, 1)) == ACTION_OK);
    CHECK(at(1, 1)->hp == 3);
    CHECK(at(0, 1)->current_status[STATUS_FLINCH] == 1);

    /* Direct attack: the defender freezes it. */
    reset("Warrior");
    put(0, 1, "Big Goblin");
    give(1, "Frostbite");
    use_responders(NULL, "Frostbite", 0, 1);
    CHECK(attack(&game, ref(0, 1), player_target(1)) == ACTION_OK);
    CHECK(responses_asked[1] == 1);
    CHECK(game.players[1].hp == PLAYER_STARTING_HP);

    /* No response: the attack happens as before. */
    put(0, 2, "Big Goblin");
    use_responders(NULL, NULL, 0, 2);
    CHECK(attack(&game, ref(0, 2), player_target(1)) == ACTION_OK);
    CHECK(game.players[1].hp == PLAYER_STARTING_HP - 4);
}

/* Protection in response: Life Shield makes the target invincible. */
static void test_attack_response_protection(void)
{
    reset("Warrior");
    put(0, 1, "Big Goblin");
    put(1, 1, "Warrior");
    give(1, "Life Shield");
    use_responders(NULL, "Life Shield", 1, 1);   /* shield its own Warrior */

    CHECK(attack(&game, ref(0, 1), creature_target(1, 1)) == ACTION_OK);
    CHECK(at(1, 1)->active && at(1, 1)->hp == 3);
    CHECK(at(0, 1)->hp == 5);                    /* the counter-attack still lands */
    CHECK(game.players[1].hp == PLAYER_STARTING_HP - 4);
    CHECK(count_events(EV_ATTACK_FIZZLED) == 0);
}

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
    run("effect: damage spell", test_effect_damage_spell);
    run("effect: spells need a target", test_effect_needs_target);
    run("effect: targets on both sides", test_effect_targets_both_sides);
    run("effect: inflict (spell, on itself)", test_effect_inflict);
    run("effect: army + race buff", test_effect_army_and_buff);
    run("effect: buff per race", test_effect_buff_per_race);
    run("effect: call kin", test_effect_call_kin);
    run("effect: draw / discard / on death", test_effect_draw_and_discard);
    run("effect: nature's blessing", test_effect_natures_blessing);
    run("effect: fizzles when its creature is gone", test_effect_fizzles_without_source);
    run("ai: picks the best effect target", test_ai_picks_effect_target);
    run("ai: casts spells", test_ai_casts_spells);
    run("env: cursed grove", test_env_cursed_grove);
    run("env: snow storm", test_env_snow_storm);
    run("env: graveyard", test_env_graveyard);
    run("env: blood moon", test_env_blood_moon);
    run("env: dragon's den + replacement", test_env_dragons_den);
    run("env: scorched lands", test_env_scorched_lands);
    run("env: swamp", test_env_swamp);
    run("env: underworld wasteland", test_env_underworld);
    run("env: spirit haven", test_env_spirit_haven);
    run("artifact: ballista", test_artifact_ballista);
    run("artifact: necromancer's staff + turn usage", test_artifact_staff_turn_usage);
    run("ai: activates an artifact", test_ai_activates_artifact);
    run("ai: takes a good attack", test_ai_takes_good_attack);
    run("ai: avoids a bad attack", test_ai_avoids_bad_attack);
    run("ai: attacks the player on an empty board", test_ai_attacks_face);
    run("ai: heals a damaged ally", test_ai_heals);
    run("ai: casting", test_ai_casting);
    run("ai: turn plan (Blood Pact)", test_ai_turn_plan);
    run("ai: Thought Reaper combo", test_ai_reaper_combo);
    run("ai: Leviathan Egg + Harvester Crab", test_ai_leviathan_egg);
    run("ai: saves mana for a big card", test_ai_saves_mana);
    run("ai: cycles a dead hand", test_ai_cycles_dead_hand);
    run("effect: lightning bolt targets players", test_bolt_targets_players);
    run("stack: counter", test_stack_counter);
    run("stack: counter the counter", test_stack_counter_the_counter);
    run("stack: response rules", test_stack_rules);
    run("stack: target fizzles", test_stack_target_fizzles);
    run("stack: last in, first out", test_stack_lifo);
    run("stack: void staff", test_void_staff);
    run("stack: reflecting shield", test_reflecting_shield);
    run("ai: counters a threat", test_ai_counters_a_threat);
    run("phase 9: fireball hits the same target twice", test_fireball_same_target);
    run("phase 9: azroth's three statuses", test_azroth_three_statuses);
    run("phase 9: zombie blights its killer", test_zombie_blights_killer);
    run("phase 9: whenever a creature enters", test_whenever_enters);
    run("phase 9: remoras don't loop", test_remoras_dont_loop);
    run("phase 9: dragon king", test_dragon_king);
    run("phase 9: return to hand", test_return_effects);
    run("phase 9: transform / destroy / annihilate", test_transform_and_destroy);
    run("phase 9: curse transfer", test_curse_transfer);
    run("phase 9: conditions and eggs", test_conditions_and_eggs);
    run("phase 9: mana burst and draining song", test_mana_burst_and_drain);
    run("phase 9: plague", test_plague);
    run("phase 9: hydra respawns", test_hydra_respawns);
    run("phase 9: scaling effects", test_scaling_effects);
    run("phase 9: deep sea kingdom", test_deep_sea_kingdom);
    run("phase 9: necromance", test_necromance);
    run("phase 9: hand and deck effects", test_hand_and_deck_effects);
    run("phase 9: bloodmoon vampire and minotaur", test_bloodmoon_and_minotaur);
    run("phase 9: godhood at 100 HP", test_godhood);
    run("phase 9: dragon egg never hatches an egg", test_dragon_egg_never_an_egg);
    run("phase 9: scare", test_scare);
    run("phase 9: brainstorm", test_brainstorm);
    run("phase 9: thought reaper", test_thought_reaper);
    run("phase 9: realm of oblivion", test_realm_of_oblivion);
    run("mulligan: rules", test_mulligan_rules);
    run("ai: mulligan", test_ai_mulligan);
    run("replay: seed + decisions = the same game", test_replay_same_game);
    run("concede: main phase, attack, response window", test_concede);
    run("online: games over localhost, desync, forfeit, concede", test_net_match);
    run("ai: burn combo, no Blood Pact near death", test_ai_burn_combo);
    run("cards: amnesia / mind mist target a player", test_target_player_discard);
    run("cards: soul collector", test_soul_collector);
    run("cards: blood pact / life shield", test_hp_cost_spells);
    run("cards: guardian angel", test_guardian_angel);
    run("cards: soul offering", test_soul_offering);
    run("cards: soul burst", test_soul_burst);
    run("attack responses: freeze stops the attack", test_attack_response_freeze);
    run("attack responses: counter-response", test_attack_response_countered);
    run("attack responses: counter can't stop attacks", test_attack_cannot_be_countered);
    run("attack responses: bolt, scare, direct attacks", test_attack_response_other);
    run("attack responses: protection", test_attack_response_protection);
    run("ai: AI vs AI games", test_ai_vs_ai_games);

    printf("\n%d checks, %d failed\n", checks, failures);

    return failures == 0 ? 0 : 1;
}
