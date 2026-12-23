#include "game_stats.h"
#include "game_state.h"

#include <string.h>


static void add_card_damage(
    PlayerStats *stats,
    const Card *card,
    int amount)
{
    if (card == NULL || amount <= 0)
        return;

    if (amount > stats->biggest_hit)
    {
        stats->biggest_hit = amount;
        stats->biggest_hit_card = card;
    }

    for (int i = 0; i < stats->card_count; i++)
    {
        if (stats->cards[i].card == card)
        {
            stats->cards[i].damage += amount;
            return;
        }
    }

    if (stats->card_count < STATS_MAX_CARDS)
    {
        stats->cards[stats->card_count].card = card;
        stats->cards[stats->card_count].damage = amount;
        stats->card_count++;
    }
}


static bool valid_player(
    int player)
{
    return player >= 0 && player < PLAYER_COUNT;
}


static void on_event(
    GameState *game,
    const GameEvent *event,
    void *context)
{
    GameStats *stats = context;
    int dealer;

    (void)game;

    switch (event->type)
    {
    case EV_PLAYER_DAMAGED:
        /*
            HP paid for one's own card (Blood Pact) isn't
            damage the opponent dealt.
        */
        if (!valid_player(event->player) || event->damage.cause == DAMAGE_HP_COST)
            break;

        dealer = 1 - event->player;
        stats->players[dealer].damage_to_player += event->amount;
        add_card_damage(&stats->players[dealer], event->damage.source_card, event->amount);
        break;

    case EV_DAMAGED:
        if (!valid_player(event->target.side))
            break;

        dealer = 1 - event->target.side;
        stats->players[dealer].damage_to_creatures += event->amount;
        add_card_damage(&stats->players[dealer], event->damage.source_card, event->amount);
        break;

    case EV_CARD_LEFT_BOARD:
        if (!valid_player(event->target.side) || event->card == NULL ||
            event->card->card_type != CARD_CREATURE)
        {
            break;
        }

        if (event->amount == GRAVE_DESTROYED || event->amount == GRAVE_ANNIHILATED)
            stats->players[1 - event->target.side].creatures_destroyed++;
        break;

    case EV_CARD_CAST:
        if (valid_player(event->player))
            stats->players[event->player].cards_cast++;
        break;

    case EV_PLAYER_HEALED:
        if (valid_player(event->player))
            stats->players[event->player].hp_healed += event->amount;
        break;

    case EV_GAME_OVER:
        stats->godhood = event->amount == GAME_END_GODHOOD;
        break;

    default:
        break;
    }
}


void game_stats_attach(
    GameState *game,
    GameStats *stats)
{
    memset(stats, 0, sizeof(*stats));

    add_event_listener(game, on_event, stats);
}


const Card *best_card(
    const PlayerStats *stats,
    int *damage)
{
    const CardDamage *best = NULL;

    for (int i = 0; i < stats->card_count; i++)
    {
        if (best == NULL || stats->cards[i].damage > best->damage)
            best = &stats->cards[i];
    }

    if (damage != NULL)
        *damage = best != NULL ? best->damage : 0;

    return best != NULL ? best->card : NULL;
}
