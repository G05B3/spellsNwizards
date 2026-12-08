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

/*
    The game: deck selection, then human vs AI until
    someone wins. Used by ./initialstate (terminal) and
    ./spellsnwizards (window, or --terminal).
*/

#define CARD_DATABASE_FILE "src/card_info.json"
#define DECK_DIRECTORY     "decks"

int run_game_session(void)
{
    Deck selected_deck;
    Deck ai_deck;

    /*
        Seed random number generator.
    */
    srand((unsigned int)time(NULL));

    /*
        Initialize game and players.
    */
    CardDatabase cards;
    DeckDatabase decks;
    GameState game;
    init_game_state_with_players(&game, "Coninhas", "AI");

    int selected;

    Controller human = human_controller();
    Controller ai = ai_controller();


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
        Selector
    -----------------------------------------------------*/

    selected =
        deck_selector_titled(
            &decks,
            "Choose YOUR deck",
            NULL);

    if (selected < 0)
        return 0;

    selected_deck = decks.decks[selected];

    /*
        The AI's deck: chosen by the player, or random.
    */
    selected =
        deck_selector_titled(
            &decks,
            "Choose the AI's deck",
            "ESC: random deck");

    if (selected < 0)
        selected = rand() % decks.deck_count;

    ai_deck = decks.decks[selected];

    /*-----------------------------------------------------
        Players: human (bottom) vs AI (top).
    -----------------------------------------------------*/

    game.card_db = &cards;
    game.controllers[PLAYER_ONE] = &human;
    game.controllers[PLAYER_TWO] = &ai;

    add_deck_to_player(&game.players[PLAYER_ONE], &selected_deck);
    add_deck_to_player(&game.players[PLAYER_TWO], &ai_deck);

    shuffle_deck(&game.players[PLAYER_ONE].deck);
    shuffle_deck(&game.players[PLAYER_TWO].deck);

    renderer_attach(&game, PLAYER_ONE);

    begin_game_input();
    hide_cursor();
    render_full(&game);

    play_game(&game);

    /*
        Leave the result on screen until a key is pressed.
    */
    flush_pending_input();
    read_key();

    end_game_input();
    show_cursor();
    reset_color();
    gotoxy(1, terminal_height);

    return 0;
}
