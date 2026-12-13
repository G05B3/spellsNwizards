#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "access.h"
#include "player.h"
#include "deck.h"
#include "board_art.h"
#include "card_artwork.h"
#include "game_state.h"
#include "rules.h"
#include "controller.h"
#include "renderer.h"
#include "platform.h"
#include "session.h"
#include "menu.h"
#include "deck_editor.h"
#include "settings.h"

/*
    The game: deck selection, then human vs AI until
    someone wins. Used by ./initialstate (terminal) and
    ./spellsnwizards (window, or --terminal).
*/

#define CARD_DATABASE_FILE "src/card_info.json"
#define DECK_DIRECTORY     "decks"

/*
    One game: pick the decks, play, wait for a key.
    Returns false if the player backed out of deck selection.
*/
static bool play_one_game(
    CardDatabase *cards,
    DeckDatabase *decks)
{
    static GameState game;
    Deck selected_deck;
    Deck ai_deck;
    int selected;

    Controller human = human_controller();
    Controller ai = ai_controller();

    selected =
        deck_selector_titled(
            decks,
            "Choose YOUR deck",
            "ESC: back to the title screen");

    if (selected < 0)
        return false;

    selected_deck = decks->decks[selected];

    /*
        The AI's deck: chosen by the player, or random.
    */
    selected =
        deck_selector_titled(
            decks,
            "Choose the AI's deck",
            "ESC: random deck");

    if (selected < 0)
        selected = rand() % decks->deck_count;

    ai_deck = decks->decks[selected];

    /*-----------------------------------------------------
        Players: human (bottom) vs AI (top).
    -----------------------------------------------------*/

    init_game_state_with_players(&game, player_name(), "AI");

    game.card_db = cards;
    game.controllers[PLAYER_ONE] = &human;
    game.controllers[PLAYER_TWO] = &ai;

    add_deck_to_player(&game.players[PLAYER_ONE], &selected_deck);
    add_deck_to_player(&game.players[PLAYER_TWO], &ai_deck);

    shuffle_deck(&game.players[PLAYER_ONE].deck);
    shuffle_deck(&game.players[PLAYER_TWO].deck);

    renderer_attach(&game, PLAYER_ONE);

    play_music(MUSIC_BATTLE);

    hide_cursor();
    render_full(&game);

    play_game(&game);

    /*
        Leave the result on screen until a key or click
        (mouse movement doesn't count).
    */
    flush_pending_input();

    while (read_key() == INPUT_MOUSE_MOVE)
        ;

    hide_pass_button();

    return true;
}


int run_game_session(void)
{
    static CardDatabase cards;
    static DeckDatabase decks;

    char name_item[PLAYER_NAME_LIMIT + 8];
    const char *items[] = {
        "Play vs AI",
        "Deck builder",
        "Card browser",
        "Rules",
        name_item,
        "Quit"
    };

    /*
        Seed random number generator.
    */
    srand((unsigned int)time(NULL));

    /*-----------------------------------------------------
        Load card database
    -----------------------------------------------------*/

    printf(
        "Loading card database...\n");

    if (!load_cards(
            &cards,
            CARD_DATABASE_FILE))
    {
        printf(
            "ERROR: could not load '%s'.\n",
            CARD_DATABASE_FILE);

        return 1;
    }

    printf(
        "Loaded %d cards.\n",
        cards.card_count);

    /*-----------------------------------------------------
        Load decks
    -----------------------------------------------------*/

    printf(
        "Loading decks from '%s'...\n",
        DECK_DIRECTORY);

    if (!load_decks(
            &decks,
            &cards,
            DECK_DIRECTORY))
    {
        printf(
            "ERROR: could not load deck directory.\n");

        return 1;
    }

    printf(
        "Loaded %d valid deck(s).\n",
        decks.deck_count);

    if (decks.deck_count == 0)
    {
        printf(
            "No valid decks found.\n");

        return 1;
    }

    /*-----------------------------------------------------
        Title screen
    -----------------------------------------------------*/

    begin_game_input();

    while (1)
    {
        int choice;

        snprintf(name_item, sizeof(name_item), "Name: %s", player_name());

        choice = title_menu(
            "a card game of spells, wizards and worse",
            items, 6);

        if (choice == 0)
            play_one_game(&cards, &decks);
        else if (choice == 1)
            deck_builder_menu(&cards, &decks);
        else if (choice == 2)
            card_browser(&cards);
        else if (choice == 3)
            show_rules();
        else if (choice == 4)
            edit_player_name();
        else
            break;
    }

    end_game_input();
    show_cursor();
    reset_color();
    clear_screen();
    fflush(stdout);

    return 0;
}
