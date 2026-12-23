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
#include "game_stats.h"
#include "online.h"

/*
    The game: deck selection, then human vs AI until
    someone wins. Used by ./initialstate (terminal) and
    ./spellsnwizards (window, or --terminal).
*/

#define CARD_DATABASE_FILE "src/card_info.json"
#define DECK_DIRECTORY     "decks"

/*
    One game with the given decks, then the end screen.
*/
static EndChoice play_one_game(
    CardDatabase *cards,
    Deck *player_deck,
    Deck *ai_deck)
{
    static GameState game;
    static GameStats stats;
    Deck my_deck = *player_deck;
    Deck their_deck = *ai_deck;

    Controller human = human_controller();
    Controller ai = ai_controller();

    /*-----------------------------------------------------
        Players: human (bottom) vs AI (top).
    -----------------------------------------------------*/

    init_game_state_with_players(&game, player_name(), "AI");

    game.card_db = cards;
    game.controllers[PLAYER_ONE] = &human;
    game.controllers[PLAYER_TWO] = &ai;

    add_deck_to_player(&game.players[PLAYER_ONE], &my_deck);
    add_deck_to_player(&game.players[PLAYER_TWO], &their_deck);

    /*
        A fresh seed for each game; everything random in it
        comes from the game's own generator (game.seed
        reproduces it).
    */
    seed_game_random(&game, ((uint64_t)rand() << 32) ^ (uint64_t)rand() ^
                            (uint64_t)time(NULL));

    shuffle_remaining_deck(&game, PLAYER_ONE);
    shuffle_remaining_deck(&game, PLAYER_TWO);

    renderer_attach(&game, PLAYER_ONE);
    game_stats_attach(&game, &stats);

    play_music(MUSIC_BATTLE);

    hide_cursor();
    render_full(&game);

    play_game(&game);

    /*
        Leave the final board on screen until a key or
        click (mouse movement doesn't count).
    */
    flush_pending_input();

    while (read_key() == INPUT_MOUSE_MOVE)
        ;

    hide_pass_button();
    hide_concede_button();

    return end_screen(&game, &stats, PLAYER_ONE);
}


/*
    Deck selection, then games until the player goes back
    to the title. "Play again" keeps both decks.
*/
static void play_vs_ai(
    CardDatabase *cards,
    DeckDatabase *decks)
{
    while (1)
    {
        Deck *player_deck;
        Deck *ai_deck;
        EndChoice choice;
        int selected;

        selected =
            deck_selector_titled(
                decks,
                "Choose YOUR deck",
                "ESC: back to the title screen");

        if (selected < 0)
            return;

        player_deck = &decks->decks[selected];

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

        ai_deck = &decks->decks[selected];

        do
            choice = play_one_game(cards, player_deck, ai_deck);
        while (choice == END_PLAY_AGAIN);

        if (choice == END_TITLE)
            return;
    }
}


int run_game_session(void)
{
    static CardDatabase cards;
    static DeckDatabase decks;

    char name_item[PLAYER_NAME_LIMIT + 8];
    const char *items[] = {
        "Play vs AI",
        "Play online",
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
            items, 7);

        if (choice == 0)
            play_vs_ai(&cards, &decks);
        else if (choice == 1)
            play_online(&cards, &decks);
        else if (choice == 2)
            deck_builder_menu(&cards, &decks);
        else if (choice == 3)
            card_browser(&cards);
        else if (choice == 4)
            show_rules();
        else if (choice == 5)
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
