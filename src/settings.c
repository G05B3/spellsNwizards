#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "cJSON.h"
#include "settings.h"


static char name[PLAYER_NAME_LIMIT + 1] = DEFAULT_PLAYER_NAME;
static char address[JOIN_ADDRESS_LIMIT + 1] = "";
static bool loaded = false;


/*
    Copy `text` into `name`, trimmed and cut to the limit.
    Only printable ASCII is kept (the board draws one cell
    per byte).
*/
static void store_name(
    const char *text)
{
    int length = 0;

    while (*text == ' ')
        text++;

    for (; *text && length < PLAYER_NAME_LIMIT; text++)
    {
        if ((unsigned char)*text >= 32 && (unsigned char)*text < 127)
            name[length++] = *text;
    }

    while (length > 0 && name[length - 1] == ' ')
        length--;

    name[length] = '\0';

    if (length == 0)
        snprintf(name, sizeof(name), "%s", DEFAULT_PLAYER_NAME);
}


static void load_settings(void)
{
    FILE *file;
    long size;
    char *text;
    cJSON *json;
    const cJSON *item;

    loaded = true;

    file = fopen(SETTINGS_FILE, "rb");

    if (file == NULL)
        return;

    fseek(file, 0, SEEK_END);
    size = ftell(file);
    rewind(file);

    if (size <= 0 || size > 65536 || (text = malloc((size_t)size + 1)) == NULL)
    {
        fclose(file);
        return;
    }

    size = (long)fread(text, 1, (size_t)size, file);
    text[size] = '\0';
    fclose(file);

    json = cJSON_Parse(text);
    free(text);

    if (json == NULL)
        return;

    item = cJSON_GetObjectItemCaseSensitive(json, "player_name");

    if (cJSON_IsString(item) && item->valuestring != NULL)
        store_name(item->valuestring);

    item = cJSON_GetObjectItemCaseSensitive(json, "join_address");

    if (cJSON_IsString(item) && item->valuestring != NULL)
        snprintf(address, sizeof(address), "%s", item->valuestring);

    cJSON_Delete(json);
}


const char *player_name(void)
{
    if (!loaded)
        load_settings();

    return name;
}


static bool save_settings(void)
{
    cJSON *json;
    char *text;
    FILE *file;
    bool ok;

    json = cJSON_CreateObject();

    if (json == NULL)
        return false;

    cJSON_AddStringToObject(json, "player_name", name);
    cJSON_AddStringToObject(json, "join_address", address);
    text = cJSON_Print(json);
    cJSON_Delete(json);

    if (text == NULL)
        return false;

    file = fopen(SETTINGS_FILE, "wb");
    ok = file != NULL && fprintf(file, "%s\n", text) > 0;

    if (file != NULL)
        ok = fclose(file) == 0 && ok;

    free(text);
    return ok;
}


bool set_player_name(
    const char *new_name)
{
    if (!loaded)
        load_settings();

    store_name(new_name != NULL ? new_name : "");

    return save_settings();
}


const char *last_join_address(void)
{
    if (!loaded)
        load_settings();

    return address;
}


bool set_last_join_address(
    const char *text)
{
    if (!loaded)
        load_settings();

    snprintf(address, sizeof(address), "%s", text != NULL ? text : "");

    return save_settings();
}
