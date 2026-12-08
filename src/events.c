#include "events.h"
#include "game_state.h"
#include "effects.h"

#include <string.h>


GameEvent make_event(
    EventType type)
{
    GameEvent event;

    memset(&event, 0, sizeof(GameEvent));

    event.type = type;
    event.player = -1;
    event.hand_index = -1;
    event.status = STATUS_COUNT;

    event.target.side = -1;
    event.target.slot = NO_SLOT;

    event.source.side = -1;
    event.source.slot = NO_SLOT;

    event.damage.source.side = -1;
    event.damage.source.slot = NO_SLOT;

    return event;
}


int add_event_listener(
    GameState *game,
    EventListener listener,
    void *context)
{
    if (game == NULL || listener == NULL)
        return 0;

    if (game->listener_count >= MAX_EVENT_LISTENERS)
        return 0;

    game->listeners[game->listener_count] = listener;
    game->listener_contexts[game->listener_count] = context;
    game->listener_count++;

    return 1;
}


void remove_event_listener(
    GameState *game,
    EventListener listener)
{
    if (game == NULL)
        return;

    for (int i = 0; i < game->listener_count; i++)
    {
        if (game->listeners[i] != listener)
            continue;

        for (int j = i; j < game->listener_count - 1; j++)
        {
            game->listeners[j] = game->listeners[j + 1];
            game->listener_contexts[j] = game->listener_contexts[j + 1];
        }

        game->listener_count--;
        return;
    }
}


void emit_event(
    GameState *game,
    const GameEvent *event)
{
    if (game == NULL || event == NULL)
        return;

    if (event->type == EV_PLAYER_DAMAGED || event->type == EV_CARD_LEFT_BOARD)
        game->last_progress_round = game->round;

    queue_event_watchers(game, event);

    for (int i = 0; i < game->listener_count; i++)
    {
        game->listeners[i](
            game,
            event,
            game->listener_contexts[i]);
    }
}
