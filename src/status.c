#include "status.h"
#include "modifiers.h"


/*=========================================================
    Helpers
=========================================================*/

static int valid_status(
    StatusEffect status)
{
    return status >= 0 && status < STATUS_COUNT;
}


bool is_duration_status(
    StatusEffect status)
{
    return status != STATUS_BLIGHT &&
           status != STATUS_DECAY;
}


int has_status(
    const CardInstance *instance,
    StatusEffect status)
{
    if (instance == NULL || !instance->active || !valid_status(status))
        return 0;

    return instance->current_status[status] > 0;
}


static GameEvent status_event(
    EventType type,
    const CardInstance *instance,
    SlotRef target,
    StatusEffect status,
    int amount)
{
    GameEvent event = make_event(type);

    event.player = instance->owner;
    event.target = target;
    event.card = instance->card;
    event.status = status;
    event.amount = amount;

    return event;
}


static DamageInfo status_damage(
    const GameState *game,
    StatusEffect status)
{
    SlotRef none;
    DamageInfo info;

    none.side = -1;
    none.slot = NO_SLOT;

    info = make_damage(game, ATTACK_NONE, DAMAGE_STATUS, none);
    info.status = status;

    return info;
}


/*=========================================================
    Apply / Remove
=========================================================*/

int remove_status(
    GameState *game,
    SlotRef target,
    StatusEffect status,
    int amount)
{
    CardInstance *instance = instance_at(game, target);
    GameEvent event;
    int removed;

    if (instance == NULL || !valid_status(status))
        return 0;

    removed = instance->current_status[status];

    if (amount >= 0 && amount < removed)
        removed = amount;

    if (removed <= 0)
        return 0;

    instance->current_status[status] -= removed;

    event = status_event(
        EV_STATUS_REMOVED, instance, target, status, removed);

    emit_event(game, &event);

    return removed;
}


int apply_status(
    GameState *game,
    SlotRef target,
    StatusEffect status,
    int amount,
    SlotRef source)
{
    CardInstance *instance = instance_at(game, target);
    GameEvent event;

    if (instance == NULL || !valid_status(status) || amount <= 0)
        return 0;

    /*
        Snowstorm: Freeze X is inflicted as Blight X +
        Freeze `keep`.
    */
    {
        static bool converting = false;   /* no chains of conversions */
        StatusEffect convert_to;
        int keep;

        if (!converting &&
            status_conversion(game, status, &convert_to, &keep) &&
            convert_to != status)
        {
            int added;

            converting = true;
            added = apply_status(game, target, convert_to, amount, source);
            converting = false;

            if (keep > 0 && instance_at(game, target) != NULL)
            {
                instance = instance_at(game, target);

                if (!status_blocked(game, instance, status))
                {
                    instance->current_status[status] += keep;

                    event = status_event(
                        EV_STATUS_APPLIED, instance, target, status, keep);
                    event.source = source;
                    emit_event(game, &event);

                    added += keep;
                }
            }

            return added;
        }
    }

    if (status_blocked(game, instance, status))
    {
        event = status_event(
            EV_STATUS_RESISTED, instance, target, status, amount);

        event.source = source;

        emit_event(game, &event);

        return 0;
    }

    instance->current_status[status] += amount;

    event = status_event(
        EV_STATUS_APPLIED, instance, target, status, amount);

    event.source = source;

    emit_event(game, &event);

    /*
        Burn thaws a frozen creature.
    */
    if (status == STATUS_BURN)
        remove_status(game, target, STATUS_FREEZE, -1);

    /*
        Blight: -X ATK / -X HP right away (permanent).
        Phase 6: Snowstorm turns Freeze X into Blight X +
        Freeze 1 here.
    */
    if (status == STATUS_BLIGHT)
    {
        DamageInfo info = status_damage(game, STATUS_BLIGHT);

        modify_atk(game, target, -amount);
        deal_damage(game, target, amount, &info);
    }

    return amount;
}


int clear_statuses(
    GameState *game,
    SlotRef target,
    bool keep_permanent)
{
    int removed = 0;

    for (int s = 0; s < STATUS_COUNT; s++)
    {
        if (keep_permanent && !is_duration_status(s))
            continue;

        removed += remove_status(game, target, s, -1);
    }

    return removed;
}


int transfer_statuses(
    GameState *game,
    SlotRef from,
    SlotRef to)
{
    CardInstance *source = instance_at(game, from);
    int counters[STATUS_COUNT];
    int moved = 0;

    if (source == NULL || instance_at(game, to) == NULL)
        return 0;

    for (int s = 0; s < STATUS_COUNT; s++)
        counters[s] = source->current_status[s];

    clear_statuses(game, from, false);

    for (int s = 0; s < STATUS_COUNT; s++)
        moved += apply_status(game, to, s, counters[s], from);

    return moved;
}


int count_status_on_board(
    const GameState *game,
    StatusEffect status)
{
    int total = 0;

    if (game == NULL || !valid_status(status))
        return 0;

    for (int side = 0; side < PLAYER_COUNT; side++)
    {
        for (int slot = FIRST_CREATURE_SLOT; slot < BOARD_SLOTS; slot++)
        {
            const CardInstance *instance = &game->board.cards[side][slot];

            if (instance->active)
                total += instance->current_status[status];
        }
    }

    return total;
}


void inflict_on_hit(
    GameState *game,
    SlotRef attacker,
    SlotRef target)
{
    CardInstance *source = instance_at(game, attacker);
    int inflicts[STATUS_COUNT];

    if (source == NULL)
        return;

    /*
        Copy first: applying statuses may change the board.
    */
    for (int s = 0; s < STATUS_COUNT; s++)
        inflicts[s] = effective_inflict(game, source, s);

    for (int s = 0; s < STATUS_COUNT; s++)
    {
        if (s != STATUS_BURN && inflicts[s] > 0)
            apply_status(game, target, s, inflicts[s], attacker);
    }

    if (inflicts[STATUS_BURN] > 0)
        apply_status(game, target, STATUS_BURN, inflicts[STATUS_BURN], attacker);
}


/*=========================================================
    Ticks
=========================================================*/

static SlotRef slot_of(
    int side,
    int slot)
{
    SlotRef ref;

    ref.side = side;
    ref.slot = slot;

    return ref;
}


void tick_statuses_turn_start(
    GameState *game,
    int player)
{
    if (game == NULL)
        return;

    /*
        Decay: every creature, every turn.
    */
    for (int side = 0; side < PLAYER_COUNT; side++)
    {
        for (int slot = FIRST_CREATURE_SLOT; slot < BOARD_SLOTS; slot++)
        {
            CardInstance *instance = &game->board.cards[side][slot];

            if (status_active(game, instance, STATUS_DECAY))
            {
                DamageInfo info = status_damage(game, STATUS_DECAY);

                deal_damage(
                    game, slot_of(side, slot),
                    instance->current_status[STATUS_DECAY], &info);
            }
        }
    }

    /*
        The current player's creatures.
    */
    for (int slot = FIRST_CREATURE_SLOT; slot < BOARD_SLOTS; slot++)
    {
        CardInstance *instance = &game->board.cards[player][slot];
        SlotRef ref = slot_of(player, slot);

        if (!instance->active)
            continue;

        if (status_active(game, instance, STATUS_POISON))
        {
            DamageInfo info = status_damage(game, STATUS_POISON);

            modify_atk(game, ref, -1);
            deal_damage(game, ref, 1, &info);
            remove_status(game, ref, STATUS_POISON, 1);
        }

        if (status_active(game, instance, STATUS_BURN))
        {
            /*
                Scorched Lands: +1 damage per tick.
            */
            DamageInfo info = status_damage(game, STATUS_BURN);

            deal_damage(game, ref, 1 + status_tick_bonus(game, STATUS_BURN), &info);
            remove_status(game, ref, STATUS_BURN, 1);
        }

        if (status_active(game, instance, STATUS_REGENERATION))
        {
            heal_creature(game, ref, 1);
            remove_status(game, ref, STATUS_REGENERATION, 1);
        }

        if (has_status(instance, STATUS_INVINCIBILITY))
            remove_status(game, ref, STATUS_INVINCIBILITY, 1);

        if (has_status(instance, STATUS_PARRY))
            remove_status(game, ref, STATUS_PARRY, 1);
    }
}


void tick_statuses_turn_end(
    GameState *game,
    int player)
{
    if (game == NULL)
        return;

    for (int slot = FIRST_CREATURE_SLOT; slot < BOARD_SLOTS; slot++)
    {
        CardInstance *instance = &game->board.cards[player][slot];
        SlotRef ref = slot_of(player, slot);

        if (!instance->active)
            continue;

        if (has_status(instance, STATUS_FREEZE))
            remove_status(game, ref, STATUS_FREEZE, 1);

        if (has_status(instance, STATUS_FLINCH))
            remove_status(game, ref, STATUS_FLINCH, 1);
    }
}
