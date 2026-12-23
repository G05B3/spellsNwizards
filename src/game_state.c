#include "game_state.h"
#include "controller.h"
#include "rules.h"
#include "turn.h"

#include <string.h>


/*
    A non-interactive controller (AI) that keeps choosing
    illegal actions is stopped after this many failures, so
    a buggy AI cannot hang the game.
*/
#define MAX_FAILED_ACTIONS 16


/*=========================================================
    Initialization
=========================================================*/

void init_game_state(
    GameState *game)
{
    init_game_state_with_players(game, "", "");
}


void init_game_state_with_players(
    GameState *game,
    const char *player_one_name,
    const char *player_two_name)
{
    if (game == NULL)
        return;

    memset(
        game,
        0,
        sizeof(GameState));

    init_player(
        &game->players[PLAYER_ONE],
        player_one_name);

    init_player(
        &game->players[PLAYER_TWO],
        player_two_name);

    init_board_state(
        &game->board);

    game->winner = -1;

    seed_game_random(game, 1);
}


/*=========================================================
    Random numbers (splitmix64: fast, and the same on every
    platform, unlike rand())
=========================================================*/

static uint64_t next_random(
    uint64_t *state)
{
    uint64_t z;

    *state += 0x9E3779B97F4A7C15ULL;

    z = *state;
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;

    return z ^ (z >> 31);
}


void seed_game_random(
    GameState *game,
    uint64_t seed)
{
    if (game == NULL)
        return;

    game->seed = seed;
    game->rng = seed;
}


int game_random(
    GameState *game,
    int n)
{
    if (game == NULL || n <= 0)
        return 0;

    return (int)(next_random(&game->rng) % (uint64_t)n);
}


void fork_game_random(
    GameState *copy)
{
    uint64_t state;

    if (copy == NULL)
        return;

    state = copy->rng ^ 0xD1B54A32D192ED03ULL;
    copy->rng = next_random(&state);
}


/*=========================================================
    Checksum (FNV-1a over values)
=========================================================*/

static void hash_int(
    uint32_t *h,
    long long value)
{
    for (int i = 0; i < 8; i++)
    {
        *h ^= (uint32_t)((unsigned long long)value >> (8 * i)) & 0xFFu;
        *h *= 16777619u;
    }
}


static void hash_card(
    uint32_t *h,
    const Card *card)
{
    if (card == NULL)
    {
        hash_int(h, -1);
        return;
    }

    for (const char *c = card->name; *c != '\0'; c++)
    {
        *h ^= (uint32_t)(unsigned char)*c;
        *h *= 16777619u;
    }

    hash_int(h, 0);
}


static void hash_instance(
    uint32_t *h,
    const CardInstance *instance)
{
    hash_int(h, instance->active);

    if (!instance->active)
        return;

    hash_card(h, instance->card);
    hash_int(h, instance->owner);
    hash_int(h, instance->atk);
    hash_int(h, instance->hp);
    hash_int(h, instance->max_hp);
    hash_int(h, instance->attacks_remaining);
    hash_int(h, instance->atk_type);
    hash_int(h, instance->first_strike);
    hash_int(h, instance->guardian);
    hash_int(h, instance->healer);
    hash_int(h, instance->vampirism);
    hash_int(h, instance->mana_harvest);
    hash_int(h, instance->multiple_attacks);
    hash_int(h, instance->mana_generation);
    hash_int(h, instance->berserk);
    hash_int(h, instance->stored_mana);
    hash_int(h, instance->uid);
    hash_int(h, instance->usage);
    hash_int(h, instance->activated_this_turn);

    for (int s = 0; s < STATUS_COUNT; s++)
    {
        hash_int(h, instance->current_status[s]);
        hash_int(h, instance->status_immunity[s]);
    }

    for (int a = 0; a < ATTACK_TYPE_COUNT; a++)
        hash_int(h, instance->attack_immunity[a]);
}


uint32_t game_checksum(
    const GameState *game)
{
    uint32_t h = 2166136261u;

    if (game == NULL)
        return 0;

    for (int p = 0; p < PLAYER_COUNT; p++)
    {
        const Player *player = &game->players[p];

        hash_int(&h, player->hp);
        hash_int(&h, player->mana);
        hash_int(&h, player->deck_position);

        for (int i = 0; i < MAX_HAND_SIZE; i++)
            hash_card(&h, player->hand[i]);

        for (int i = player->deck_position; i < DECK_SIZE; i++)
            hash_card(&h, player->deck.cards[i]);

        hash_int(&h, game->turns_taken[p]);
        hash_int(&h, game->mulligans_taken[p]);
    }

    for (int side = 0; side < PLAYER_COUNT; side++)
        for (int slot = 0; slot < BOARD_SLOTS; slot++)
            hash_instance(&h, &game->board.cards[side][slot]);

    hash_instance(&h, &game->board.environment);
    hash_int(&h, game->board.last_uid);

    hash_int(&h, game->board.graveyard.count);

    for (int i = 0; i < game->board.graveyard.count && i < MAX_GRAVEYARD_SIZE; i++)
    {
        hash_card(&h, game->board.graveyard.entries[i].card);
        hash_int(&h, game->board.graveyard.entries[i].owner);
        hash_int(&h, game->board.graveyard.entries[i].reason);
    }

    hash_int(&h, game->stack_count);

    for (int i = 0; i < game->stack_count; i++)
    {
        hash_card(&h, game->stack[i].card);
        hash_int(&h, game->stack[i].caster);
    }

    hash_int(&h, game->current_player);
    hash_int(&h, game->phase);
    hash_int(&h, game->round);
    hash_int(&h, game->game_over);
    hash_int(&h, game->winner);
    hash_int(&h, (long long)(game->rng & 0x7FFFFFFFFFFFFFFFULL));
    hash_int(&h, (long long)(game->rng >> 63));

    return h;
}


void add_player_to_game(
    GameState *game,
    int player_index,
    const Player *player)
{
    if (game == NULL ||
        player == NULL ||
        player_index < 0 ||
        player_index >= PLAYER_COUNT)
    {
        return;
    }

    game->players[player_index] = *player;
}


/*=========================================================
    Phases
=========================================================*/

static int too_many_failures(
    const Controller *controller,
    int failures)
{
    return !controller->interactive &&
           failures >= MAX_FAILED_ACTIONS;
}


void main_phase(
    GameState *game,
    int player_index)
{
    Controller *controller;
    int failures = 0;

    if (game == NULL ||
        player_index < 0 ||
        player_index >= PLAYER_COUNT)
    {
        return;
    }

    controller = game->controllers[player_index];

    if (controller == NULL)
        return;

    while (!game->game_over &&
           !too_many_failures(controller, failures))
    {
        int choice = controller->choose_card_to_cast(
            controller, game, player_index);

        if (choice == CHOICE_PASS)
            break;

        if (choice == CHOICE_CONCEDE)
        {
            concede_game(game, player_index);
            break;
        }

        if (choice == CHOICE_ACTIVATE)
        {
            if (activate_artifact(game, player_index) != ACTION_OK)
                failures++;

            check_game_over(game);
            continue;
        }

        if (choice < 0)
        {
            failures++;
            continue;
        }

        if (cast_card(game, player_index, choice) != ACTION_OK)
            failures++;

        check_game_over(game);
    }
}


void attack_phase(
    GameState *game,
    int player_index)
{
    Controller *controller;
    int failures = 0;

    if (game == NULL ||
        player_index < 0 ||
        player_index >= PLAYER_COUNT)
    {
        return;
    }

    controller = game->controllers[player_index];

    if (controller == NULL)
        return;

    while (!game->game_over &&
           !too_many_failures(controller, failures))
    {
        SlotRef attacker;
        Target target;

        int choice = controller->choose_attack(
            controller, game, player_index, &attacker, &target);

        if (choice == CHOICE_PASS)
            break;

        if (choice == CHOICE_CONCEDE)
        {
            concede_game(game, player_index);
            break;
        }

        if (choice < 0)
        {
            failures++;
            continue;
        }

        if (attack(game, attacker, target) != ACTION_OK)
            failures++;

        check_game_over(game);
    }
}


void play_turn(
    GameState *game)
{
    int player;

    if (game == NULL || game->game_over)
        return;

    player = game->current_player;

    begin_turn(game);

    if (!game->game_over)
    {
        set_phase(game, PHASE_MAIN_1);
        main_phase(game, player);
    }

    if (!game->game_over)
    {
        set_phase(game, PHASE_ATTACK);
        attack_phase(game, player);
    }

    if (!game->game_over)
    {
        set_phase(game, PHASE_MAIN_2);
        main_phase(game, player);
    }

    if (!game->game_over)
        end_turn(game);
}


/*
    No choose_bottom_card: the dearest card goes.
*/
static int dearest_card(
    const GameState *game,
    int player)
{
    int best = -1;

    for (int i = 0; i < MAX_HAND_SIZE; i++)
    {
        const Card *card = game->players[player].hand[i];

        if (card != NULL &&
            (best < 0 || card->cost > game->players[player].hand[best]->cost))
        {
            best = i;
        }
    }

    return best;
}


void mulligan_phase(
    GameState *game)
{
    if (game == NULL)
        return;

    for (int n = 0; n < PLAYER_COUNT; n++)
    {
        int player = (game->first_player + n) % PLAYER_COUNT;
        Controller *controller = game->controllers[player];

        if (controller == NULL || controller->choose_mulligan == NULL)
            continue;

        while (game->mulligans_taken[player] < MAX_MULLIGANS &&
               controller->choose_mulligan(
                   controller, game, player, game->mulligans_taken[player]))
        {
            mulligan(game, player);
        }

        for (int left = game->mulligans_taken[player]; left > 0; left--)
        {
            int index = controller->choose_bottom_card != NULL
                ? controller->choose_bottom_card(controller, game, player, left)
                : -1;

            if (index < 0 || index >= MAX_HAND_SIZE ||
                game->players[player].hand[index] == NULL)
            {
                index = dearest_card(game, player);
            }

            if (!put_on_bottom(game, player, index))
                break;
        }
    }
}


void play_game(
    GameState *game)
{
    if (game == NULL)
        return;

    /*
        Open question: who goes first. For now player one.
    */
    start_game(game, PLAYER_ONE);
    mulligan_phase(game);

    while (!game->game_over)
        play_turn(game);
}
