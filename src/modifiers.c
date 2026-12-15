#include "modifiers.h"
#include "board_art.h"

#include <strings.h>


/*=========================================================
    Passive sources
=========================================================*/

/*
    The cards whose passive effects are on: the environment,
    then each player's artifact.
*/
typedef struct
{
    const Card *card;
    int owner;
} PassiveSource;

static int passive_sources(
    const GameState *game,
    PassiveSource out[PLAYER_COUNT + 1])
{
    int count = 0;

    if (game->board.environment.active &&
        game->board.environment.card != NULL)
    {
        out[count].card = game->board.environment.card;
        out[count].owner = game->board.environment.owner;
        count++;
    }

    for (int side = 0; side < PLAYER_COUNT; side++)
    {
        const CardInstance *artifact = &game->board.cards[side][ARTIFACT_SLOT];

        if (artifact->active && artifact->card != NULL)
        {
            out[count].card = artifact->card;
            out[count].owner = side;
            count++;
        }
    }

    return count;
}


/*
    Calls `visit` for every active passive effect with this
    ID. Stops early if `visit` returns false.
*/
typedef bool (*PassiveVisitor)(
    const Effect *effect,
    int owner,
    void *context);

static void for_each_passive(
    const GameState *game,
    EffectId id,
    PassiveVisitor visit,
    void *context)
{
    PassiveSource sources[PLAYER_COUNT + 1];
    int count;

    if (game == NULL)
        return;

    count = passive_sources(game, sources);

    for (int i = 0; i < count; i++)
    {
        const Card *card = sources[i].card;

        for (int e = 0; e < card->effect_count; e++)
        {
            const Effect *effect = &card->effects[e];

            if (effect->trigger != TRIGGER_PASSIVE || effect->id != id)
                continue;

            if (!visit(effect, sources[i].owner, context))
                return;
        }
    }
}


/*
    Side filter relative to the passive card's owner.
*/
static bool side_matches(
    const Effect *effect,
    int owner,
    int side)
{
    if (effect->side == SIDE_ALLY)
        return side == owner;

    if (effect->side == SIDE_ENEMY)
        return side != owner;

    return true;
}


static bool card_matches(
    const Effect *effect,
    const Card *card)
{
    if (card == NULL)
        return false;

    if (effect->race != ANY_RACE && !card->race[effect->race])
        return false;

    if (effect->exclude_race != ANY_RACE && card->race[effect->exclude_race])
        return false;

    return true;
}


static bool creature_matches(
    const Effect *effect,
    int owner,
    const CardInstance *instance)
{
    if (instance == NULL || !instance->active)
        return false;

    if (!side_matches(effect, owner, instance->owner))
        return false;

    if (effect->atk_filter != ATTACK_NONE && instance->atk_type != effect->atk_filter)
        return false;

    return card_matches(effect, instance->card);
}


/*
    On-hit ability names (same as cards.c).
*/
static StatusEffect inflict_ability_status(
    const char *name)
{
    if (!strcasecmp(name, "Poison Tip"))   return STATUS_POISON;
    if (!strcasecmp(name, "Flammable"))    return STATUS_BURN;
    if (!strcasecmp(name, "Cold Touch"))   return STATUS_FREEZE;
    if (!strcasecmp(name, "Blight Touch")) return STATUS_BLIGHT;

    return STATUS_COUNT;
}


/*=========================================================
    Costs and mana
=========================================================*/

typedef struct
{
    int player;
    const Card *card;
    int total;
} CardSum;

static bool add_cost(
    const Effect *effect,
    int owner,
    void *context)
{
    CardSum *sum = context;

    if (side_matches(effect, owner, sum->player) &&
        card_matches(effect, sum->card))
    {
        sum->total += effect->amount;
    }

    return true;
}


int effective_cost(
    const GameState *game,
    int player,
    const Card *card)
{
    CardSum sum = { player, card, 0 };

    if (card == NULL)
        return 0;

    for_each_passive(game, EFFECT_COST_MODIFIER, add_cost, &sum);

    return card->cost + sum.total > 0 ? card->cost + sum.total : 0;
}


static bool add_income(
    const Effect *effect,
    int owner,
    void *context)
{
    CardSum *sum = context;

    if (side_matches(effect, owner, sum->player))
        sum->total += effect->amount;

    return true;
}


int extra_mana_income(
    const GameState *game,
    int player)
{
    CardSum sum = { player, NULL, 0 };

    for_each_passive(game, EFFECT_MANA_INCOME, add_income, &sum);

    return sum.total;
}


typedef struct
{
    int player;
    const GameState *game;
    int total;
} HandQuery;

static bool find_draw_limit(
    const Effect *effect,
    int owner,
    void *context)
{
    HandQuery *sum = context;
    int in_hand = 0;

    if (!side_matches(effect, owner, sum->player))
        return true;

    for (int i = 0; i < MAX_HAND_SIZE; i++)
    {
        if (sum->game->players[sum->player].hand[i] != NULL)
            in_hand++;
    }

    if (in_hand >= effect->amount)
    {
        sum->total = 1;
        return false;
    }

    return true;
}


bool draw_step_skipped(
    const GameState *game,
    int player)
{
    HandQuery sum = { player, game, 0 };

    for_each_passive(game, EFFECT_DRAW_STEP_LIMIT, find_draw_limit, &sum);

    return sum.total > 0;
}


/*=========================================================
    Abilities
=========================================================*/

typedef struct
{
    const CardInstance *instance;
    const char *ability;
    StatusEffect status;
    int total;
    bool found;
} AbilityQuery;

static bool find_nullified(
    const Effect *effect,
    int owner,
    void *context)
{
    AbilityQuery *query = context;

    if (!strcasecmp(effect->ability, query->ability) &&
        creature_matches(effect, owner, query->instance))
    {
        query->found = true;
        return false;
    }

    return true;
}


static bool ability_nullified(
    const GameState *game,
    const CardInstance *instance,
    const char *ability)
{
    AbilityQuery query = { instance, ability, STATUS_COUNT, 0, false };

    for_each_passive(game, EFFECT_NULLIFY_ABILITY, find_nullified, &query);

    return query.found;
}


int effective_mana_generation(
    const GameState *game,
    const CardInstance *instance)
{
    if (instance == NULL || instance->mana_generation <= 0)
        return 0;

    return ability_nullified(game, instance, "Mana Generation")
        ? 0 : instance->mana_generation;
}


bool effective_mana_harvest(
    const GameState *game,
    const CardInstance *instance)
{
    return instance != NULL && instance->mana_harvest &&
           !ability_nullified(game, instance, "Mana Harvest");
}


/*
    Dragon's Den: creatures that have Berserk get +X. Bonuses
    from several cards don't stack: the highest counts.
*/
static bool find_berserk_bonus(
    const Effect *effect,
    int owner,
    void *context)
{
    AbilityQuery *query = context;

    if (!strcasecmp(effect->ability, "Berserk") &&
        creature_matches(effect, owner, query->instance) &&
        effect->ability_value > query->total)
    {
        query->total = effect->ability_value;
    }

    return true;
}


int effective_berserk(
    const GameState *game,
    const CardInstance *instance)
{
    AbilityQuery query = { instance, "Berserk", STATUS_COUNT, 0, false };

    if (instance == NULL || instance->berserk <= 0)
        return 0;

    for_each_passive(game, EFFECT_ABILITY_BONUS, find_berserk_bonus, &query);

    return instance->berserk + query.total;
}


/*
    Swamp: matching creatures that don't inflict the status
    get it at X.
*/
static bool find_inflict_bonus(
    const Effect *effect,
    int owner,
    void *context)
{
    AbilityQuery *query = context;

    if (inflict_ability_status(effect->ability) == query->status &&
        creature_matches(effect, owner, query->instance) &&
        effect->ability_value > query->total)
    {
        query->total = effect->ability_value;
    }

    return true;
}


int effective_inflict(
    const GameState *game,
    const CardInstance *instance,
    StatusEffect status)
{
    AbilityQuery query = { instance, "", status, 0, false };

    if (instance == NULL || instance->card == NULL ||
        status < 0 || status >= STATUS_COUNT)
    {
        return 0;
    }

    if (instance->card->inflicts[status] > 0)
        return instance->card->inflicts[status];

    for_each_passive(game, EFFECT_ABILITY_BONUS, find_inflict_bonus, &query);

    return query.total;
}


static bool find_attack_limit(
    const Effect *effect,
    int owner,
    void *context)
{
    AbilityQuery *query = context;

    if (creature_matches(effect, owner, query->instance) &&
        (!query->found || effect->amount < query->total))
    {
        query->total = effect->amount;
        query->found = true;
    }

    return true;
}


/*
    Deep Sea Kingdom: matching creatures get +X Multiple
    Attacks.
*/
static bool find_attack_bonus(
    const Effect *effect,
    int owner,
    void *context)
{
    AbilityQuery *query = context;

    if (!strcasecmp(effect->ability, "Multiple Attacks") &&
        creature_matches(effect, owner, query->instance))
    {
        query->total += effect->ability_value;
    }

    return true;
}


int effective_attacks(
    const GameState *game,
    const CardInstance *instance)
{
    AbilityQuery query = { instance, "", STATUS_COUNT, 0, false };
    AbilityQuery bonus = { instance, "", STATUS_COUNT, 0, false };
    int attacks;

    if (instance == NULL)
        return 0;

    attacks = instance->multiple_attacks;

    /*
        Creatures that never attack (Multiple Attacks 0)
        don't get extra attacks.
    */
    if (attacks > 0)
    {
        for_each_passive(game, EFFECT_ABILITY_BONUS, find_attack_bonus, &bonus);
        attacks += bonus.total;
    }

    for_each_passive(game, EFFECT_ATTACK_LIMIT, find_attack_limit, &query);

    if (query.found && query.total < attacks)
        return query.total;

    return attacks;
}


/*=========================================================
    Statuses
=========================================================*/

typedef struct
{
    const CardInstance *instance;
    StatusEffect status;
    const Effect *found;
    int total;
} StatusQuery;

static bool find_nullified_status(
    const Effect *effect,
    int owner,
    void *context)
{
    StatusQuery *query = context;

    (void)owner;

    if (effect->status == query->status && effect->nullify)
    {
        query->found = effect;
        return false;
    }

    return true;
}


static bool find_status_immunity(
    const Effect *effect,
    int owner,
    void *context)
{
    StatusQuery *query = context;

    if (effect->status == query->status &&
        creature_matches(effect, owner, query->instance))
    {
        query->found = effect;
        return false;
    }

    return true;
}


bool status_blocked(
    const GameState *game,
    const CardInstance *instance,
    StatusEffect status)
{
    StatusQuery query = { instance, status, NULL, 0 };

    if (status < 0 || status >= STATUS_COUNT)
        return true;

    if (instance != NULL && instance->status_immunity[status])
        return true;

    for_each_passive(game, EFFECT_STATUS_RULE, find_nullified_status, &query);

    if (query.found != NULL)
        return true;

    if (instance != NULL)
        for_each_passive(game, EFFECT_STATUS_IMMUNITY, find_status_immunity, &query);

    return query.found != NULL;
}


bool status_active(
    const GameState *game,
    const CardInstance *instance,
    StatusEffect status)
{
    if (instance == NULL || !instance->active ||
        status < 0 || status >= STATUS_COUNT ||
        instance->current_status[status] <= 0)
    {
        return false;
    }

    return !status_blocked(game, instance, status);
}


static bool add_tick_bonus(
    const Effect *effect,
    int owner,
    void *context)
{
    StatusQuery *query = context;

    (void)owner;

    if (effect->status == query->status && !effect->nullify &&
        effect->convert_to == STATUS_COUNT)
    {
        query->total += effect->amount;
    }

    return true;
}


int status_tick_bonus(
    const GameState *game,
    StatusEffect status)
{
    StatusQuery query = { NULL, status, NULL, 0 };

    for_each_passive(game, EFFECT_STATUS_RULE, add_tick_bonus, &query);

    return query.total;
}


static bool find_conversion(
    const Effect *effect,
    int owner,
    void *context)
{
    StatusQuery *query = context;

    (void)owner;

    if (effect->status == query->status && effect->convert_to != STATUS_COUNT)
    {
        query->found = effect;
        return false;
    }

    return true;
}


bool status_conversion(
    const GameState *game,
    StatusEffect status,
    StatusEffect *convert_to,
    int *keep)
{
    StatusQuery query = { NULL, status, NULL, 0 };

    for_each_passive(game, EFFECT_STATUS_RULE, find_conversion, &query);

    if (query.found == NULL)
        return false;

    *convert_to = query.found->convert_to;
    *keep = query.found->ability_value;

    return true;
}


static bool find_death_threshold(
    const Effect *effect,
    int owner,
    void *context)
{
    StatusQuery *query = context;

    (void)owner;

    if (effect->status == query->status && effect->amount > 0 &&
        (query->total == 0 || effect->amount < query->total))
    {
        query->total = effect->amount;
    }

    return true;
}


int status_death_threshold(
    const GameState *game,
    StatusEffect status)
{
    StatusQuery query = { NULL, status, NULL, 0 };

    for_each_passive(game, EFFECT_STATUS_DEATH, find_death_threshold, &query);

    return query.total;
}


/*=========================================================
    Spells (the casting stack)
=========================================================*/

typedef struct
{
    int player;
    const void *found;
} SpellQuery;

static bool find_spell_rule(
    const Effect *effect,
    int owner,
    void *context)
{
    SpellQuery *query = context;

    if (side_matches(effect, owner, query->player))
    {
        query->found = effect;
        return false;
    }

    return true;
}


bool spells_locked(
    const GameState *game,
    int player)
{
    SpellQuery query = { player, NULL };

    for_each_passive(game, EFFECT_SPELL_LOCK, find_spell_rule, &query);

    return query.found != NULL;
}


const Card *spell_reflector(
    const GameState *game,
    int player)
{
    PassiveSource sources[PLAYER_COUNT + 1];
    int count;

    if (game == NULL)
        return NULL;

    count = passive_sources(game, sources);

    for (int i = 0; i < count; i++)
    {
        const Card *card = sources[i].card;

        for (int e = 0; e < card->effect_count; e++)
        {
            const Effect *effect = &card->effects[e];

            if (effect->trigger == TRIGGER_PASSIVE &&
                effect->id == EFFECT_SPELL_REFLECT &&
                side_matches(effect, sources[i].owner, player))
            {
                return card;
            }
        }
    }

    return NULL;
}
