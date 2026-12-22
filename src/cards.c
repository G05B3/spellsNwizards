#include "cards.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "cJSON.h"

Color CARD_TYPE_COLORS[CARD_TYPE_COUNT] = {
    [CARD_SPELL]       = OUTLINE_CYAN,
    [CARD_CREATURE]    = OUTLINE_YELLOW,
    [CARD_ARTIFACT]    = OUTLINE_GREEN,
    [CARD_ENVIRONMENT] = WHITE   /* unused/default */
};

Color ATK_TYPE_COLORS[CARD_TYPE_COUNT] = {
    [ATTACK_NONE]       = WHITE,
    [ATTACK_PHYSICAL]    = RED,
    [ATTACK_MAGIC]    = MAGENTA,
    [ATTACK_VOID] = LIGHT_BLUE
};

/*=========================================================
    Helpers
=========================================================*/

static void init_card(Card *card)
{
    int i;

    card->id = -1;
    card->image_id = -1;

    card->name[0] = '\0';

    /* Standard parameters */
    card->cost = 0;
    card->atk = 0;
    card->hp = 0;

    /* Boolean abilities */
    card->first_strike = false;
    card->guardian = false;
    card->healer = false;
    card->vampirism = false;
    card->mana_harvest = false;

    /* Parameterized abilities */
    card->multiple_attacks = 1;
    card->mana_generation = 0;
    card->berserk = 0;

    for (i = 0; i < STATUS_COUNT; i++)
        card->inflicts[i] = 0;

    /* String abilities */
    card->call_kin[0] = '\0';
    card->army[0] = '\0';

    card->effect_count = 0;
    card->usage = 0;
    card->usage_per_activation = false;

    /* Immunities */
    for (i = 0; i < STATUS_COUNT; i++)
        card->status_immunity[i] = false;

    for (i = 0; i < ATTACK_TYPE_COUNT; i++)
        card->attack_immunity[i] = false;

    /* Races */
    for (i = 0; i < RACE_COUNT; i++)
        card->race[i] = false;

    /* Defaults */
    card->card_type = CARD_SPELL;
    card->atk_type = ATTACK_NONE;

    /* Palette defaults to white */
    for (i = 0; i < PALETTE_SIZE; i++)
        card->palette[i] = WHITE;
}


/*=========================================================
    Enum Parsing
=========================================================*/

static int parse_card_type(const char *name, CardType *type)
{
    if (!strcasecmp(name, "spell"))
    {
        *type = CARD_SPELL;
        return 1;
    }

    if (!strcasecmp(name, "creature"))
    {
        *type = CARD_CREATURE;
        return 1;
    }

    if (!strcasecmp(name, "artifact"))
    {
        *type = CARD_ARTIFACT;
        return 1;
    }

    if (!strcasecmp(name, "environment"))
    {
        *type = CARD_ENVIRONMENT;
        return 1;
    }

    return 0;
}


/*-------------------------------------------------------*/

static int parse_attack_type(const char *name, AttackType *type)
{
    if (!strcasecmp(name, "none"))
    {
        *type = ATTACK_NONE;
        return 1;
    }

    if (!strcasecmp(name, "physical") ||
        !strcasecmp(name, "phys"))
    {
        *type = ATTACK_PHYSICAL;
        return 1;
    }

    if (!strcasecmp(name, "magic") ||
        !strcasecmp(name, "mag"))
    {
        *type = ATTACK_MAGIC;
        return 1;
    }

    if (!strcasecmp(name, "void"))
    {
        *type = ATTACK_VOID;
        return 1;
    }

    return 0;
}


/*-------------------------------------------------------*/

static int parse_status_type(
    const char *name,
    StatusEffect *status)
{
    if (!strcasecmp(name, "burn"))
    {
        *status = STATUS_BURN;
        return 1;
    }

    if (!strcasecmp(name, "poison"))
    {
        *status = STATUS_POISON;
        return 1;
    }

    if (!strcasecmp(name, "freeze"))
    {
        *status = STATUS_FREEZE;
        return 1;
    }

    if (!strcasecmp(name, "flinch"))
    {
        *status = STATUS_FLINCH;
        return 1;
    }

    if (!strcasecmp(name, "invincibility"))
    {
        *status = STATUS_INVINCIBILITY;
        return 1;
    }

    if (!strcasecmp(name, "blight"))
    {
        *status = STATUS_BLIGHT;
        return 1;
    }

    if (!strcasecmp(name, "regeneration"))
    {
        *status = STATUS_REGENERATION;
        return 1;
    }

    if (!strcasecmp(name, "parry"))
    {
        *status = STATUS_PARRY;
        return 1;
    }

    if (!strcasecmp(name, "decay"))
    {
        *status = STATUS_DECAY;
        return 1;
    }

    return 0;
}


/*-------------------------------------------------------*/

static int parse_race(
    const char *name,
    RaceType *race)
{
    if (!strcasecmp(name, "human"))
    {
        *race = RACE_HUMAN;
        return 1;
    }

    if (!strcasecmp(name, "goblin"))
    {
        *race = RACE_GOBLIN;
        return 1;
    }

    if (!strcasecmp(name, "undead"))
    {
        *race = RACE_UNDEAD;
        return 1;
    }

    if (!strcasecmp(name, "demon"))
    {
        *race = RACE_DEMON;
        return 1;
    }

    if (!strcasecmp(name, "elf"))
    {
        *race = RACE_ELF;
        return 1;
    }

    if (!strcasecmp(name, "sea_creature") ||
        !strcasecmp(name, "sea creature"))
    {
        *race = RACE_SEA_CREATURE;
        return 1;
    }

    if (!strcasecmp(name, "dragon"))
    {
        *race = RACE_DRAGON;
        return 1;
    }

    if (!strcasecmp(name, "mythical_creature") ||
        !strcasecmp(name, "mythical creature"))
    {
        *race = RACE_MYTHICAL_CREATURE;
        return 1;
    }

    if (!strcasecmp(name, "spirit"))
    {
        *race = RACE_SPIRIT;
        return 1;
    }

    if (!strcasecmp(name, "mana_creature") ||
        !strcasecmp(name, "mana creature"))
    {
        *race = RACE_MANA_CREATURE;
        return 1;
    }

    if (!strcasecmp(name, "rock"))
    {
        *race = RACE_ROCK;
        return 1;
    }

    return 0;
}


/*=========================================================
    Simple JSON Helpers
=========================================================*/

static void parse_int_field(
    cJSON *json,
    const char *field,
    int *destination)
{
    cJSON *item =
        cJSON_GetObjectItem(json, field);

    if (cJSON_IsNumber(item))
        *destination = item->valueint;
}



/*=========================================================
    Ability Parsing
=========================================================*/

static void parse_ability(
    Card *card,
    cJSON *ability)
{
    cJSON *type =
        cJSON_GetObjectItem(
            ability,
            "type");

    cJSON *value =
        cJSON_GetObjectItem(
            ability,
            "value");

    if (!cJSON_IsString(type))
        return;


    /*-----------------------------------------------------
        Boolean abilities
    -----------------------------------------------------*/

    if (!strcasecmp(type->valuestring, "Healer"))
    {
        card->healer = true;
        return;
    }

    if (!strcasecmp(type->valuestring, "Vampirism"))
    {
        card->vampirism = true;
        return;
    }

    if (!strcasecmp(type->valuestring, "First Strike"))
    {
        card->first_strike = true;
        return;
    }

    if (!strcasecmp(type->valuestring, "Guardian"))
    {
        card->guardian = true;
        return;
    }

    if (!strcasecmp(type->valuestring, "Mana Harvest"))
    {
        card->mana_harvest = true;
        return;
    }


    /*-----------------------------------------------------
        Integer abilities
    -----------------------------------------------------*/

    if (!strcasecmp(type->valuestring, "Multiple Attacks"))
    {
        if (cJSON_IsNumber(value))
            card->multiple_attacks =
                value->valueint;

        return;
    }

    if (!strcasecmp(type->valuestring, "Mana Generation"))
    {
        if (cJSON_IsNumber(value))
            card->mana_generation =
                value->valueint;

        return;
    }

    if (!strcasecmp(type->valuestring, "Berserk"))
    {
        if (cJSON_IsNumber(value))
            card->berserk =
                value->valueint;

        return;
    }

    if (!strcasecmp(type->valuestring, "Poison Tip"))
    {
        if (cJSON_IsNumber(value))
            card->inflicts[STATUS_POISON] = value->valueint;
        return;
    }

    if (!strcasecmp(type->valuestring, "Flammable"))
    {
        if (cJSON_IsNumber(value))
            card->inflicts[STATUS_BURN] = value->valueint;
        return;
    }

    if (!strcasecmp(type->valuestring, "Cold Touch"))
    {
        if (cJSON_IsNumber(value))
            card->inflicts[STATUS_FREEZE] = value->valueint;
        return;
    }

    if (!strcasecmp(type->valuestring, "Blight Touch"))
    {
        if (cJSON_IsNumber(value))
            card->inflicts[STATUS_BLIGHT] = value->valueint;
        return;
    }

    /*
        Any other on-hit status: {"type": "Inflict",
        "status": "regeneration", "value": 2} (Elf Druid,
        Flinch, ...).
    */
    if (!strcasecmp(type->valuestring, "Inflict"))
    {
        cJSON *status = cJSON_GetObjectItem(ability, "status");
        StatusEffect parsed;

        if (cJSON_IsNumber(value) && cJSON_IsString(status) &&
            parse_status_type(status->valuestring, &parsed))
        {
            card->inflicts[parsed] = value->valueint;
        }
        return;
    }

    /*-----------------------------------------------------
        String abilities
    -----------------------------------------------------*/

    if (!strcasecmp(type->valuestring, "Call Kin"))
    {
        if (cJSON_IsString(value))
        {
            snprintf(
                card->call_kin,
                sizeof(card->call_kin),
                "%s",
                value->valuestring);
        }

        return;
    }

    if (!strcasecmp(type->valuestring, "Army"))
    {
        if (cJSON_IsString(value))
        {
            snprintf(
                card->army,
                sizeof(card->army),
                "%s",
                value->valuestring);
        }

        return;
    }


    /*-----------------------------------------------------
        Attack Immunity
    -----------------------------------------------------*/

    if (!strcasecmp(type->valuestring, "Attack Immunity"))
    {
        if (cJSON_IsArray(value))
        {
            int count =
                cJSON_GetArraySize(value);

            for (int i = 0; i < count; i++)
            {
                cJSON *entry =
                    cJSON_GetArrayItem(
                        value,
                        i);

                if (!cJSON_IsString(entry))
                    continue;

                AttackType attack;

                if (parse_attack_type(
                        entry->valuestring,
                        &attack))
                {
                    card->attack_immunity[attack] = true;
                }
            }
        }

        return;
    }


    /*-----------------------------------------------------
        Status Immunity
    -----------------------------------------------------*/

    if (!strcasecmp(type->valuestring, "Status Immunity"))
    {
        if (cJSON_IsArray(value))
        {
            int count =
                cJSON_GetArraySize(value);

            for (int i = 0; i < count; i++)
            {
                cJSON *entry =
                    cJSON_GetArrayItem(
                        value,
                        i);

                if (!cJSON_IsString(entry))
                    continue;

                StatusEffect status;

                if (parse_status_type(
                        entry->valuestring,
                        &status))
                {
                    card->status_immunity[status] = true;
                }
            }
        }

        return;
    }
}


/*=========================================================
    Ability Array
=========================================================*/

static void parse_abilities(
    cJSON *json,
    Card *card)
{
    cJSON *abilities =
        cJSON_GetObjectItem(
            json,
            "abilities");

    if (!cJSON_IsArray(abilities))
        return;

    int count =
        cJSON_GetArraySize(abilities);

    for (int i = 0; i < count; i++)
    {
        cJSON *ability =
            cJSON_GetArrayItem(
                abilities,
                i);

        if (!cJSON_IsObject(ability))
            continue;

        parse_ability(
            card,
            ability);
    }
}


/*=========================================================
    Race Array
=========================================================*/

static void parse_races(
    cJSON *json,
    Card *card)
{
    cJSON *races =
        cJSON_GetObjectItem(
            json,
            "race");

    if (!cJSON_IsArray(races))
        return;

    int count =
        cJSON_GetArraySize(races);

    for (int i = 0; i < count; i++)
    {
        cJSON *race =
            cJSON_GetArrayItem(
                races,
                i);

        if (!cJSON_IsString(race))
            continue;

        RaceType race_type;

        if (parse_race(
                race->valuestring,
                &race_type))
        {
            card->race[race_type] = true;
        }
    }
}


/*=========================================================
    Palette
=========================================================*/

static void parse_palette(
    cJSON *json,
    Card *card)
{
    cJSON *palette =
        cJSON_GetObjectItem(
            json,
            "color_palette");

    if (!cJSON_IsArray(palette))
        return;

    int count =
        cJSON_GetArraySize(palette);

    if (count > PALETTE_SIZE)
        count = PALETTE_SIZE;

    for (int i = 0; i < count; i++)
    {
        cJSON *color =
            cJSON_GetArrayItem(
                palette,
                i);

        if (!cJSON_IsString(color))
            continue;

        int c =
            color_from_name(
                color->valuestring);

        if (c >= 0)
            card->palette[i] = (Color)c;
    }
}


/*=========================================================
    Card Parsing
=========================================================*/

/*=========================================================
    Effect Parsing
=========================================================*/

bool find_race(
    const char *name,
    int *race)
{
    RaceType parsed;

    if (name == NULL || !parse_race(name, &parsed))
        return false;

    *race = parsed;
    return true;
}


static const char *json_string(
    cJSON *json,
    const char *field)
{
    cJSON *item = cJSON_GetObjectItem(json, field);

    return cJSON_IsString(item) ? item->valuestring : NULL;
}


static void init_effect(
    Effect *effect)
{
    memset(effect, 0, sizeof(Effect));

    effect->target = EFFECT_TARGET_SELF;
    effect->side = SIDE_ANY;
    effect->race = ANY_RACE;
    effect->status = STATUS_COUNT;
    effect->damage_type = ATTACK_NONE;
    effect->max_cost = NO_COST_LIMIT;
    effect->exclude_race = ANY_RACE;
    effect->atk_filter = ATTACK_NONE;
    effect->convert_to = STATUS_COUNT;
    effect->vs_race = ANY_RACE;
    effect->card_type = CARD_NONE;
    effect->min_status = STATUS_COUNT;
    effect->spawn_status = STATUS_COUNT;
    effect->per.race = ANY_RACE;
    effect->per.status = STATUS_COUNT;
    effect->condition.race = ANY_RACE;
    effect->condition.status = STATUS_COUNT;
    effect->condition.min = -1000000;
    effect->condition.max = 1000000;
}


/*
    "per" / "if": {"count": "creatures", "side": "ally",
    "race": "dragon", "other": true, "status": "burn",
    "spend": true, "min": 4, "max": 3}
*/
static void parse_measure(
    cJSON *json,
    Measure *measure)
{
    static const char *const KINDS[MEASURE_COUNT] = {
        "", "creatures", "counters", "enemy_cards", "own_atk",
        "mana", "trigger_amount", "own_counters", "killed_by",
        "discarded", "destroyed_hp", "destroyed_atk"
    };
    const char *text;
    cJSON *item;

    if (!cJSON_IsObject(json))
        return;

    if ((text = json_string(json, "count")) != NULL)
    {
        for (int k = 1; k < MEASURE_COUNT; k++)
        {
            if (!strcasecmp(text, KINDS[k]))
                measure->kind = k;
        }
    }

    if ((text = json_string(json, "side")) != NULL)
    {
        if (!strcasecmp(text, "ally"))        measure->side = SIDE_ALLY;
        else if (!strcasecmp(text, "enemy"))  measure->side = SIDE_ENEMY;
    }

    if ((text = json_string(json, "race")) != NULL)
        find_race(text, &measure->race);

    if ((text = json_string(json, "status")) != NULL)
        parse_status_type(text, &measure->status);

    measure->other = cJSON_IsTrue(cJSON_GetObjectItem(json, "other"));
    measure->spend = cJSON_IsTrue(cJSON_GetObjectItem(json, "spend"));

    if (cJSON_IsNumber(item = cJSON_GetObjectItem(json, "min")))
        measure->min = item->valueint;

    if (cJSON_IsNumber(item = cJSON_GetObjectItem(json, "max")))
        measure->max = item->valueint;
}


static Effect *add_effect(
    Card *card)
{
    Effect *effect;

    if (card->effect_count >= MAX_CARD_EFFECTS)
    {
        printf("Warning: '%s' has more than %d effects.\n",
               card->name, MAX_CARD_EFFECTS);
        return NULL;
    }

    effect = &card->effects[card->effect_count++];
    init_effect(effect);

    return effect;
}


/*
    "Soldier" (a card name) or "Human" (a race).
*/
static void set_summon_what(
    Effect *effect,
    const char *what)
{
    if (!find_race(what, &effect->race))
        snprintf(effect->card_name, sizeof(effect->card_name), "%s", what);
}


/*
    Army: on enter, fill your side. Call Kin: one creature
    at the start of each of your turns. When they name a
    race, the creatures must cost less than the caller
    ("weaker or cheaper").
*/
static void parse_keyword_effects(
    Card *card)
{
    Effect *effect;

    if (card->army[0] != '\0' && (effect = add_effect(card)) != NULL)
    {
        effect->id = EFFECT_SUMMON;
        effect->trigger = TRIGGER_ON_ENTER;
        effect->target = EFFECT_TARGET_PLAYER;
        effect->side = SIDE_ALLY;
        effect->amount = EFFECT_ALL;
        set_summon_what(effect, card->army);

        if (effect->race != ANY_RACE)
            effect->max_cost = card->cost - 1;
    }

    if (card->call_kin[0] != '\0' && (effect = add_effect(card)) != NULL)
    {
        effect->id = EFFECT_SUMMON;
        effect->trigger = TRIGGER_TURN_START;
        effect->target = EFFECT_TARGET_PLAYER;
        effect->side = SIDE_ALLY;
        effect->amount = 1;
        set_summon_what(effect, card->call_kin);

        if (effect->race != ANY_RACE)
            effect->max_cost = card->cost - 1;
    }
}


static int parse_trigger(
    const char *name,
    EffectTrigger *trigger)
{
    for (int t = TRIGGER_ON_CAST; t < TRIGGER_COUNT; t++)
    {
        if (!strcasecmp(name, effect_trigger_name(t)))
        {
            *trigger = t;
            return 1;
        }
    }

    return 0;
}


static void parse_effects(
    cJSON *json,
    Card *card)
{
    cJSON *effects = cJSON_GetObjectItem(json, "effects");
    int count;

    if (!cJSON_IsArray(effects))
        return;

    count = cJSON_GetArraySize(effects);

    for (int i = 0; i < count; i++)
    {
        cJSON *item = cJSON_GetArrayItem(effects, i);
        const char *text;
        Effect *effect;
        int id = 0;

        if (!cJSON_IsObject(item))
            continue;

        parse_int_field(item, "id", &id);

        if (id <= EFFECT_NONE || id >= EFFECT_ID_COUNT)
        {
            printf("Warning: '%s' has an unknown effect id %d.\n",
                   card->name, id);
            continue;
        }

        if ((effect = add_effect(card)) == NULL)
            return;

        effect->id = id;

        text = json_string(item, "trigger");

        if (text == NULL || !parse_trigger(text, &effect->trigger))
        {
            printf("Warning: '%s' effect %d has no valid trigger.\n",
                   card->name, id);
            card->effect_count--;
            continue;
        }

        if ((text = json_string(item, "target")) != NULL)
        {
            if (!strcasecmp(text, "self"))        effect->target = EFFECT_TARGET_SELF;
            else if (!strcasecmp(text, "chosen")) effect->target = EFFECT_TARGET_CHOSEN;
            else if (!strcasecmp(text, "all"))    effect->target = EFFECT_TARGET_ALL;
            else if (!strcasecmp(text, "random")) effect->target = EFFECT_TARGET_RANDOM;
            else if (!strcasecmp(text, "player")) effect->target = EFFECT_TARGET_PLAYER;
            else if (!strcasecmp(text, "subject")) effect->target = EFFECT_TARGET_SUBJECT;
            else if (!strcasecmp(text, "killer")) effect->target = EFFECT_TARGET_KILLER;
            else if (!strcasecmp(text, "chosen_player"))
            {
                effect->target = EFFECT_TARGET_CHOSEN;
                effect->players = true;
                effect->only_players = true;
            }
        }

        if ((text = json_string(item, "side")) != NULL)
        {
            if (!strcasecmp(text, "ally"))        effect->side = SIDE_ALLY;
            else if (!strcasecmp(text, "enemy"))  effect->side = SIDE_ENEMY;
            else                                  effect->side = SIDE_ANY;
        }

        effect->watch_side = SIDE_ANY;

        if ((text = json_string(item, "watch")) != NULL)
        {
            if (!strcasecmp(text, "ally"))        effect->watch_side = SIDE_ALLY;
            else if (!strcasecmp(text, "enemy"))  effect->watch_side = SIDE_ENEMY;
        }

        effect->other = cJSON_IsTrue(cJSON_GetObjectItem(item, "other"));

        if ((text = json_string(item, "race")) != NULL)
            find_race(text, &effect->race);

        if ((text = json_string(item, "status")) != NULL)
            parse_status_type(text, &effect->status);

        if ((text = json_string(item, "damage_type")) != NULL)
        {
            if (!strcasecmp(text, "destroyed"))
                effect->destroyed_type = true;
            else
                parse_attack_type(text, &effect->damage_type);
        }

        effect->hp_cost = cJSON_IsTrue(cJSON_GetObjectItem(item, "hp_cost"));

        if ((text = json_string(item, "card")) != NULL)
            snprintf(effect->card_name, sizeof(effect->card_name), "%s", text);

        if ((text = json_string(item, "ability")) != NULL)
            snprintf(effect->ability, sizeof(effect->ability), "%s", text);

        if ((text = json_string(item, "exclude_race")) != NULL)
            find_race(text, &effect->exclude_race);

        if ((text = json_string(item, "atk_filter")) != NULL)
            parse_attack_type(text, &effect->atk_filter);

        if ((text = json_string(item, "convert_to")) != NULL)
            parse_status_type(text, &effect->convert_to);

        effect->nullify = cJSON_IsTrue(cJSON_GetObjectItem(item, "nullify"));
        effect->or_player = cJSON_IsTrue(cJSON_GetObjectItem(item, "or_player"));
        effect->players = effect->players || cJSON_IsTrue(cJSON_GetObjectItem(item, "players"));

        parse_int_field(item, "mana", &effect->mana);
        parse_int_field(item, "amount", &effect->amount);
        parse_int_field(item, "atk", &effect->atk);
        parse_int_field(item, "hp", &effect->hp);
        parse_int_field(item, "max_cost", &effect->max_cost);
        parse_int_field(item, "value", &effect->ability_value);

        /*
            Phase 9 parameters.
        */
        parse_measure(cJSON_GetObjectItem(item, "per"), &effect->per);
        parse_measure(cJSON_GetObjectItem(item, "if"), &effect->condition);

        effect->same_target = cJSON_IsTrue(cJSON_GetObjectItem(item, "same_target"));
        effect->linked = cJSON_IsTrue(cJSON_GetObjectItem(item, "linked"));
        effect->watch_self = cJSON_IsTrue(cJSON_GetObjectItem(item, "watch_self"));
        effect->drain = cJSON_IsTrue(cJSON_GetObjectItem(item, "drain"));
        effect->keep_permanent = cJSON_IsTrue(cJSON_GetObjectItem(item, "keep_permanent"));
        effect->refund = cJSON_IsTrue(cJSON_GetObjectItem(item, "refund"));
        effect->annihilate = cJSON_IsTrue(cJSON_GetObjectItem(item, "annihilate"));
        effect->artifacts = cJSON_IsTrue(cJSON_GetObjectItem(item, "artifacts"));
        effect->unique = cJSON_IsTrue(cJSON_GetObjectItem(item, "unique"));

        if ((text = json_string(item, "vs_race")) != NULL)
            find_race(text, &effect->vs_race);

        parse_int_field(item, "vs_amount", &effect->vs_amount);

        if ((text = json_string(item, "card_type")) != NULL)
        {
            CardType type;

            if (parse_card_type(text, &type))
                effect->card_type = type;
        }

        if ((text = json_string(item, "min_status")) != NULL)
            parse_status_type(text, &effect->min_status);

        parse_int_field(item, "status_min", &effect->status_min);

        if ((text = json_string(item, "spawn_status")) != NULL)
            parse_status_type(text, &effect->spawn_status);

        parse_int_field(item, "status_amount", &effect->status_amount);

        if ((text = json_string(item, "spawn_ability")) != NULL)
            snprintf(effect->spawn_ability, sizeof(effect->spawn_ability), "%s", text);

        parse_int_field(item, "spawn_ability_value", &effect->spawn_ability_value);
    }
}


static int parse_card(
    cJSON *json,
    Card *card)
{
    cJSON *name;
    cJSON *image;

    init_card(card);

    name =
        cJSON_GetObjectItem(
            json,
            "name");

    image =
        cJSON_GetObjectItem(
            json,
            "image_id");

    /*
        Name is the only mandatory field.
    */

    if (!cJSON_IsString(name))
        return 0;

    snprintf(
        card->name,
        sizeof(card->name),
        "%s",
        name->valuestring);


    /*-----------------------------------------------------
        Image
    -----------------------------------------------------*/

    if (cJSON_IsNumber(image))
        card->image_id =
            image->valueint;


    /*-----------------------------------------------------
        Standard parameters
    -----------------------------------------------------*/

    parse_int_field(
        json,
        "cost",
        &card->cost);

    parse_int_field(
        json,
        "atk",
        &card->atk);

    parse_int_field(
        json,
        "hp",
        &card->hp);


    /*-----------------------------------------------------
        Card type
    -----------------------------------------------------*/

    cJSON *card_type =
        cJSON_GetObjectItem(
            json,
            "card_type");

    if (cJSON_IsString(card_type))
    {
        parse_card_type(
            card_type->valuestring,
            &card->card_type);
    }


    /*-----------------------------------------------------
        Attack type
    -----------------------------------------------------*/

    cJSON *atk_type =
        cJSON_GetObjectItem(
            json,
            "atk_type");

    if (cJSON_IsString(atk_type))
    {
        parse_attack_type(
            atk_type->valuestring,
            &card->atk_type);
    }


    /*-----------------------------------------------------
        Palette
    -----------------------------------------------------*/

    parse_palette(
        json,
        card);


    /*-----------------------------------------------------
        Abilities
    -----------------------------------------------------*/

    parse_abilities(
        json,
        card);


    /*-----------------------------------------------------
        Races
    -----------------------------------------------------*/

    parse_races(
        json,
        card);


    /*-----------------------------------------------------
        Effects (after abilities: Army / Call Kin become
        the first effects)
    -----------------------------------------------------*/

    parse_keyword_effects(card);

    parse_effects(
        json,
        card);

    /*-----------------------------------------------------
        Artifact Usage
    -----------------------------------------------------*/

    parse_int_field(json, "usage", &card->usage);

    {
        cJSON *usage_type = cJSON_GetObjectItem(json, "usage_type");

        card->usage_per_activation =
            cJSON_IsString(usage_type) &&
            !strcasecmp(usage_type->valuestring, "activations");
    }

    return 1;
}


/*=========================================================
    Public Functions
=========================================================*/

int load_cards(
    CardDatabase *db,
    const char *filename)
{
    FILE *f;

    long size;

    char *buffer;

    cJSON *root;
    cJSON *array;

    int i;

    memset(
        db,
        0,
        sizeof(*db));

    db->card_count = 0;

    f = fopen(
        filename,
        "rb");

    if (!f)
        return 0;

    fseek(
        f,
        0,
        SEEK_END);

    size = ftell(f);

    rewind(f);

    buffer = malloc(
        size + 1);

    if (!buffer)
    {
        fclose(f);
        return 0;
    }

    fread(
        buffer,
        1,
        size,
        f);

    buffer[size] = '\0';

    fclose(f);

    root =
        cJSON_Parse(buffer);

    free(buffer);

    if (!root)
        return 0;

    array =
        cJSON_GetObjectItem(
            root,
            "cards");

    if (!cJSON_IsArray(array))
    {
        cJSON_Delete(root);
        return 0;
    }

    for (i = 0;
         i < cJSON_GetArraySize(array) &&
         db->card_count < MAX_CARDS;
         i++)
    {
        cJSON *entry =
            cJSON_GetArrayItem(
                array,
                i);

        if (!cJSON_IsObject(entry))
            continue;

        if (!parse_card(
                entry,
                &db->cards[db->card_count]))
        {
            continue;
        }

        /*
            ID is assigned according to the
            position in the loaded database.
        */

        db->cards[db->card_count].id =
            db->card_count;

        db->card_count++;
    }

    cJSON_Delete(root);

    return 1;
}


/*-------------------------------------------------------*/

Card *find_card_by_name(
    CardDatabase *db,
    const char *name)
{
    if (db == NULL || name == NULL)
        return NULL;

    for (int i = 0; i < db->card_count; i++)
    {
        if (!strcasecmp(db->cards[i].name, name))
            return &db->cards[i];
    }

    return NULL;
}


/*-------------------------------------------------------*/

Card *get_card(
    CardDatabase *db,
    int id)
{
    if (id < 0 ||
        id >= db->card_count)
    {
        return NULL;
    }

    return &db->cards[id];
}

/*=========================================================
    Statistics
=========================================================*/

void print_statistics(const CardDatabase *db)
{
    int i;

    int card_type_count[CARD_TYPE_COUNT] = {0};
    int race_count[RACE_COUNT] = {0};

    int first_strike_count = 0;
    int guardian_count = 0;
    int healer_count = 0;
    int vampirism_count = 0;
    int mana_harvest_count = 0;

    int multiple_attacks_count = 0;
    int mana_generation_count = 0;
    int berserk_count = 0;

    int inflicts_count[STATUS_COUNT] = {0};

    int call_kin_count = 0;
    int army_count = 0;

    int attack_immunity_count[ATTACK_TYPE_COUNT] = {0};
    int status_immunity_count[STATUS_COUNT] = {0};

    int min_cost = 0;
    int max_cost = 0;

    int min_atk = 0;
    int max_atk = 0;

    int min_hp = 0;
    int max_hp = 0;

    int creature_count = 0;

    int min_cost_initialized = 0;
    int min_atk_initialized = 0;
    int min_hp_initialized = 0;

    /*
        Count basic statistics.
    */

    for (i = 0; i < db->card_count; i++)
    {
        const Card *card = &db->cards[i];

        /*-----------------------------------------
            Card type
        -----------------------------------------*/

        if (card->card_type >= 0 &&
            card->card_type < CARD_TYPE_COUNT)
        {
            card_type_count[card->card_type]++;
        }

        /*-----------------------------------------
            Races
        -----------------------------------------*/

        for (int r = 0; r < RACE_COUNT; r++)
        {
            if (card->race[r])
                race_count[r]++;
        }

        /*-----------------------------------------
            Boolean abilities
        -----------------------------------------*/

        if (card->first_strike)
            first_strike_count++;

        if (card->guardian)
            guardian_count++;

        if (card->healer)
            healer_count++;

        if (card->vampirism)
            vampirism_count++;

        if (card->mana_harvest)
            mana_harvest_count++;

        /*-----------------------------------------
            Parameterized abilities
        -----------------------------------------*/

        if (card->multiple_attacks > 1)
            multiple_attacks_count++;

        if (card->mana_generation > 0)
            mana_generation_count++;

        if (card->berserk > 0)
            berserk_count++;

        for (int st = 0; st < STATUS_COUNT; st++)
        {
            if (card->inflicts[st] > 0)
                inflicts_count[st]++;
        }

        /*-----------------------------------------
            String abilities
        -----------------------------------------*/

        if (card->call_kin[0] != '\0')
            call_kin_count++;

        if (card->army[0] != '\0')
            army_count++;

        /*-----------------------------------------
            Attack immunities
        -----------------------------------------*/

        for (int a = 0; a < ATTACK_TYPE_COUNT; a++)
        {
            if (card->attack_immunity[a])
                attack_immunity_count[a]++;
        }

        /*-----------------------------------------
            Status immunities
        -----------------------------------------*/

        for (int s = 0; s < STATUS_COUNT; s++)
        {
            if (card->status_immunity[s])
                status_immunity_count[s]++;
        }

        /*-----------------------------------------
            On-cast / on-death
        -----------------------------------------*/

        /*
            These are currently represented by the
            actual value. Since 0 is also potentially
            meaningful, this assumes that "no effect"
            is represented by 0.
        */

        /*
        if (card->on_cast != 0)
            on_cast_count++;

        if (card->on_death != 0)
            on_death_count++;
        */

        /*-----------------------------------------
            Cost
        -----------------------------------------*/

        if (!min_cost_initialized ||
            card->cost < min_cost)
        {
            min_cost = card->cost;
            min_cost_initialized = 1;
        }

        if (card->cost > max_cost)
            max_cost = card->cost;

        /*-----------------------------------------
            Creature combat statistics
        -----------------------------------------*/

        if (card->card_type == CARD_CREATURE)
        {
            creature_count++;

            if (!min_atk_initialized ||
                card->atk < min_atk)
            {
                min_atk = card->atk;
                min_atk_initialized = 1;
            }

            if (card->atk > max_atk)
                max_atk = card->atk;

            if (!min_hp_initialized ||
                card->hp < min_hp)
            {
                min_hp = card->hp;
                min_hp_initialized = 1;
            }

            if (card->hp > max_hp)
                max_hp = card->hp;
        }
    }

        /*=====================================================
        Print
    =====================================================*/

    printf("\n");
    printf("============================================================\n");
    printf("                       CARD STATISTICS\n");
    printf("============================================================\n");

    /*
        Two-column layout.
        Each column is 30 characters wide.
    */

    printf("\n");
    printf("%-32s%-32s\n",
           "GENERAL",
           "MANA COST");
    printf("------------------------------------------------------------\n");

    printf("%-25s %4d    %-25s %4d\n",
           "Total cards:", db->card_count,
           "Lowest cost:",
           db->card_count > 0 ? min_cost : 0);

    printf("%-25s %4d    %-25s %4d\n",
           "Creatures:",
           card_type_count[CARD_CREATURE],
           "Highest cost:",
           db->card_count > 0 ? max_cost : 0);

    printf("%-25s %4d\n",
           "Spells:",
           card_type_count[CARD_SPELL]);

    printf("%-25s %4d\n",
           "Artifacts:",
           card_type_count[CARD_ARTIFACT]);

    printf("%-25s %4d\n",
           "Environments:",
           card_type_count[CARD_ENVIRONMENT]);


    /*=====================================================
        Creature Combat / Boolean Abilities
    =====================================================*/

    printf("\n");
    printf("%-32s%-32s\n",
           "CREATURE COMBAT",
           "BOOLEAN ABILITIES");
    printf("------------------------------------------------------------\n");

    printf("%-25s %4d    %-25s %4d\n",
           "Creatures:",
           creature_count,
           "First Strike:",
           first_strike_count);

    if (creature_count > 0)
    {
        printf("%-25s %4d    %-25s %4d\n",
               "Lowest attack:",
               min_atk,
               "Guardian:",
               guardian_count);

        printf("%-25s %4d    %-25s %4d\n",
               "Highest attack:",
               max_atk,
               "Healer:",
               healer_count);

        printf("%-25s %4d    %-25s %4d\n",
               "Lowest HP:",
               min_hp,
               "Vampirism:",
               vampirism_count);

        printf("%-25s %4d    %-25s %4d\n",
               "Highest HP:",
               max_hp,
               "Mana Harvest:",
               mana_harvest_count);
    }
    else
    {
        printf("%-25s %4s    %-25s %4d\n",
               "Lowest attack:",
               "-",
               "Guardian:",
               guardian_count);

        printf("%-25s %4s    %-25s %4d\n",
               "Highest attack:",
               "-",
               "Healer:",
               healer_count);

        printf("%-25s %4s    %-25s %4d\n",
               "Lowest HP:",
               "-",
               "Vampirism:",
               vampirism_count);

        printf("%-25s %4s    %-25s %4d\n",
               "Highest HP:",
               "-",
               "Mana Harvest:",
               mana_harvest_count);
    }


    /*=====================================================
        Parameterized Abilities / Attack Immunities
    =====================================================*/

    printf("\n");
    printf("%-32s%-32s\n",
           "PARAMETERIZED ABILITIES",
           "ATTACK IMMUNITIES");
    printf("------------------------------------------------------------\n");

    printf("%-25s %4d    %-25s %4d\n",
           "Multiple Attacks:",
           multiple_attacks_count,
           "None:",
           attack_immunity_count[ATTACK_NONE]);

    printf("%-25s %4d    %-25s %4d\n",
           "Mana Generation:",
           mana_generation_count,
           "Physical:",
           attack_immunity_count[ATTACK_PHYSICAL]);

    printf("%-25s %4d    %-25s %4d\n",
           "Berserk:",
           berserk_count,
           "Magic:",
           attack_immunity_count[ATTACK_MAGIC]);

    printf("%-25s %4d    %-25s %4d\n",
           "Poison Tip:",
           inflicts_count[STATUS_POISON],
           "Void:",
           attack_immunity_count[ATTACK_VOID]);

    printf("%-25s %4d\n",
           "Flammable:",
           inflicts_count[STATUS_BURN]);

    printf("%-25s %4d\n",
           "Cold Touch:",
           inflicts_count[STATUS_FREEZE]);

    printf("%-25s %4d\n",
           "Blight Touch:",
           inflicts_count[STATUS_BLIGHT]);

    printf("%-25s %4d\n",
           "Call Kin:",
           call_kin_count);

    printf("%-25s %4d\n",
           "Army:",
           army_count);


    /*=====================================================
        Status Immunities / Races
    =====================================================*/

    printf("\n");
    printf("%-32s%-32s\n",
           "STATUS IMMUNITIES",
           "RACES");
    printf("------------------------------------------------------------\n");

    printf("%-25s %4d    %-25s %4d\n",
           "Burn:",
           status_immunity_count[STATUS_BURN],
           "Human:",
           race_count[RACE_HUMAN]);

    printf("%-25s %4d    %-25s %4d\n",
           "Poison:",
           status_immunity_count[STATUS_POISON],
           "Goblin:",
           race_count[RACE_GOBLIN]);

    printf("%-25s %4d    %-25s %4d\n",
           "Freeze:",
           status_immunity_count[STATUS_FREEZE],
           "Undead:",
           race_count[RACE_UNDEAD]);

    printf("%-25s %4d    %-25s %4d\n",
           "Flinch:",
           status_immunity_count[STATUS_FLINCH],
           "Demon:",
           race_count[RACE_DEMON]);

    printf("%-25s %4d    %-25s %4d\n",
           "Invincibility:",
           status_immunity_count[STATUS_INVINCIBILITY],
           "Elf:",
           race_count[RACE_ELF]);

    printf("%-25s %4d    %-25s %4d\n",
           "Blight:",
           status_immunity_count[STATUS_BLIGHT],
           "Sea Creature:",
           race_count[RACE_SEA_CREATURE]);

    printf("%-25s %4d    %-25s %4d\n",
           "Regeneration:",
           status_immunity_count[STATUS_REGENERATION],
           "Dragon:",
           race_count[RACE_DRAGON]);

    printf("%-25s %4d    %-25s %4d\n",
           "Parry:",
           status_immunity_count[STATUS_PARRY],
           "Mythical Creature:",
           race_count[RACE_MYTHICAL_CREATURE]);


    printf("\n");
    printf("============================================================\n");
}

/*=========================================================
    Display Names
=========================================================*/

const char *card_type_name(
    CardType type)
{
    switch (type)
    {
    case CARD_SPELL:       return "Spell";
    case CARD_CREATURE:    return "Creature";
    case CARD_ARTIFACT:    return "Artifact";
    case CARD_ENVIRONMENT: return "Environment";
    default:               return "None";
    }
}


const char *attack_type_name(
    AttackType type)
{
    switch (type)
    {
    case ATTACK_PHYSICAL: return "Physical";
    case ATTACK_MAGIC:    return "Magic";
    case ATTACK_VOID:     return "Void";
    default:              return "None";
    }
}


const char *status_name(
    StatusEffect status)
{
    switch (status)
    {
    case STATUS_BURN:          return "Burn";
    case STATUS_POISON:        return "Poison";
    case STATUS_FREEZE:        return "Freeze";
    case STATUS_FLINCH:        return "Flinch";
    case STATUS_INVINCIBILITY: return "Invincibility";
    case STATUS_BLIGHT:        return "Blight";
    case STATUS_REGENERATION:  return "Regeneration";
    case STATUS_PARRY:         return "Parry";
    case STATUS_DECAY:         return "Decay";
    default:                   return "?";
    }
}


const char *effect_trigger_name(
    EffectTrigger trigger)
{
    switch (trigger)
    {
    case TRIGGER_ON_CAST:    return "on_cast";
    case TRIGGER_ON_ENTER:   return "on_enter";
    case TRIGGER_ON_DEATH:   return "on_death";
    case TRIGGER_TURN_START: return "turn_start";
    case TRIGGER_ANY_DEATH:  return "any_death";
    case TRIGGER_ACTIVATED:  return "activated";
    case TRIGGER_PASSIVE:    return "passive";
    case TRIGGER_CREATURE_ENTERS: return "creature_enters";
    case TRIGGER_ON_KILL:         return "on_kill";
    case TRIGGER_ATK_GAINED:      return "atk_gained";
    case TRIGGER_HP_GAINED:       return "hp_gained";
    case TRIGGER_STATUS_GAINED:   return "status_gained";
    case TRIGGER_CARD_DISCARDED:  return "card_discarded";
    case TRIGGER_CARD_DRAWN:      return "card_drawn";
    case TRIGGER_BEFORE_DRAW:     return "before_draw";
    default:                 return "";
    }
}


const char *race_name(
    RaceType race)
{
    switch (race)
    {
    case RACE_HUMAN:             return "Human";
    case RACE_GOBLIN:            return "Goblin";
    case RACE_UNDEAD:            return "Undead";
    case RACE_DEMON:             return "Demon";
    case RACE_ELF:               return "Elf";
    case RACE_SEA_CREATURE:      return "Sea Creature";
    case RACE_DRAGON:            return "Dragon";
    case RACE_MYTHICAL_CREATURE: return "Mythical";
    case RACE_SPIRIT:            return "Spirit";
    case RACE_MANA_CREATURE:     return "Mana Creature";
    case RACE_ROCK:              return "Rock";
    default:                     return "?";
    }
}
