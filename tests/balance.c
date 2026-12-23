/*
    AI-vs-AI balance statistics (make balance): every ordered pair of decks
    (no mirrors) GAMES_PER_PAIR times; writes a Markdown
    report. Run from the repo root.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "game_state.h"
#include "controller.h"
#include "turn.h"
#include "rules.h"
#include "deck.h"

#define GAMES_PER_PAIR 8
#define MAX_TURNS 400

static CardDatabase db;
static DeckDatabase decks;
static GameState game;

/* per game */
static bool cast_by[PLAYER_COUNT][MAX_CARDS];
static int game_damage[PLAYER_COUNT];

/* totals */
static int casts[MAX_CARDS];
static int cast_games[MAX_CARDS];      /* (game, player) pairs that cast it */
static int cast_wins[MAX_CARDS];
static long damage_by_card[MAX_CARDS];
static int cast_deck_games[MAX_CARDS][MAX_DECKS];
static double expected[MAX_CARDS];
static int in_decks[MAX_CARDS];
static int responses_to_casts, responses_to_attacks, attacks, attacks_stopped, counters;

static int deck_games[MAX_DECKS], deck_wins[MAX_DECKS], deck_draws[MAX_DECKS];
static int deck_first_games[MAX_DECKS], deck_first_wins[MAX_DECKS];
static long deck_rounds[MAX_DECKS];
static int vs_games[MAX_DECKS][MAX_DECKS], vs_wins[MAX_DECKS][MAX_DECKS];
static int god_wins, hp_wins, deckout_wins, unfinished;

static int card_index(const Card *card)
{
    if (card == NULL)
        return -1;
    return (int)(card - db.cards);
}

static void listener(GameState *g, const GameEvent *e, void *context)
{
    int i;

    (void)context;

    switch (e->type)
    {
    case EV_CARD_CAST:
        i = card_index(e->card);
        if (i >= 0)
        {
            casts[i]++;
            cast_by[e->player][i] = true;
        }
        if (e->amount > 0)
        {
            if (g->stack[0].is_attack)
                responses_to_attacks++;
            else
                responses_to_casts++;
        }
        break;

    case EV_ATTACK_DECLARED:
        attacks++;
        break;

    case EV_ATTACK_FIZZLED:
        attacks_stopped++;
        break;

    case EV_CARD_COUNTERED:
        counters++;
        break;

    case EV_DAMAGED:
        i = card_index(e->damage.source_card);
        if (i >= 0)
            damage_by_card[i] += e->amount;
        break;

    case EV_PLAYER_DAMAGED:
        if (e->damage.cause == DAMAGE_HP_COST)
            break;
        i = card_index(e->damage.source_card);
        if (i >= 0)
            damage_by_card[i] += e->amount;
        if (e->player >= 0 && e->player < PLAYER_COUNT)
            game_damage[1 - e->player] += e->amount;
        break;

    case EV_GAME_OVER:
        if (e->amount == 1)
            god_wins++;
        break;

    default:
        break;
    }
}

static int by_count_desc(const void *a, const void *b)
{
    int x = *(const int *)a, y = *(const int *)b;
    return casts[y] - casts[x];
}

static int deck_order[MAX_DECKS];
static int by_winrate_desc(const void *a, const void *b)
{
    int x = *(const int *)a, y = *(const int *)b;
    double rx = deck_games[x] ? (double)deck_wins[x] / deck_games[x] : 0;
    double ry = deck_games[y] ? (double)deck_wins[y] / deck_games[y] : 0;
    return (ry > rx) - (ry < rx);
}

static int by_castwin_desc(const void *a, const void *b)
{
    int x = *(const int *)a, y = *(const int *)b;
    double rx = cast_games[x] ? (double)cast_wins[x] / cast_games[x] - expected[x] : 0;
    double ry = cast_games[y] ? (double)cast_wins[y] / cast_games[y] - expected[y] : 0;
    return (ry > rx) - (ry < rx);
}

int main(int argc, char **argv)
{
    Controller a = ai_controller();
    Controller b = ai_controller();
    const char *out_path = argc > 1 ? argv[1] : "balance_report.md";
    int total = 0;
    long total_rounds = 0;
    time_t started = time(NULL);
    FILE *out;

    srand(12345);

    if (!load_cards(&db, "src/card_info.json") || !load_decks(&decks, &db, "decks"))
        return 1;

    for (int d = 0; d < decks.deck_count; d++)
    {
        bool seen[MAX_CARDS] = { false };

        for (int c = 0; c < DECK_SIZE; c++)
        {
            int i = card_index(decks.decks[d].cards[c]);
            if (i >= 0 && !seen[i])
            {
                seen[i] = true;
                in_decks[i]++;
            }
        }
    }

    for (int d1 = 0; d1 < decks.deck_count; d1++)
    for (int d2 = 0; d2 < decks.deck_count; d2++)
    {
        if (d1 == d2)
            continue;

        for (int n = 0; n < GAMES_PER_PAIR; n++)
        {
            int turns = 0;
            int deck_of[2] = { d1, d2 };

            init_game_state_with_players(&game, "A", "B");
            game.card_db = &db;
            game.controllers[0] = &a;
            game.controllers[1] = &b;
            add_deck_to_player(&game.players[0], &decks.decks[d1]);
            add_deck_to_player(&game.players[1], &decks.decks[d2]);
            seed_game_random(&game, (uint64_t)rand());
            shuffle_remaining_deck(&game, 0);
            shuffle_remaining_deck(&game, 1);

            memset(cast_by, 0, sizeof(cast_by));
            memset(game_damage, 0, sizeof(game_damage));
            add_event_listener(&game, listener, NULL);

            start_game(&game, PLAYER_ONE);
            mulligan_phase(&game);

            while (!game.game_over && turns < MAX_TURNS)
            {
                play_turn(&game);
                turns++;
            }

            total++;
            total_rounds += game.round;

            for (int p = 0; p < PLAYER_COUNT; p++)
            {
                int d = deck_of[p];
                bool won = game.game_over && game.winner == p;

                deck_games[d]++;
                deck_rounds[d] += game.round;
                deck_wins[d] += won;
                deck_draws[d] += !game.game_over || game.winner < 0;
                vs_games[d][deck_of[1 - p]]++;
                vs_wins[d][deck_of[1 - p]] += won;

                if (p == PLAYER_ONE)
                {
                    deck_first_games[d]++;
                    deck_first_wins[d] += won;
                }

                for (int i = 0; i < db.card_count; i++)
                {
                    if (cast_by[p][i])
                    {
                        cast_deck_games[i][d]++;
                        cast_games[i]++;
                        cast_wins[i] += won;
                    }
                }
            }

            if (!game.game_over)
                unfinished++;
            else if (game.winner >= 0 && game.players[1 - game.winner].hp <= 0)
                hp_wins++;
            else if (game.winner >= 0)
                deckout_wins++;
        }

        
    }

    fprintf(stderr, "\n");
    deckout_wins -= god_wins;

    out = fopen(out_path, "w");
    if (out == NULL)
        return 1;

    fprintf(out, "# Balance report: AI vs AI\n\n");
    fprintf(out, "%d games: every deck against every other deck, %d games per pairing in each seat order "
                 "(%d per matchup). Same AI on both sides; responses to casts and attacks on. "
                 "Fixed random seed, so a rerun gives the same games. Took %ld s.\n\n",
            total, GAMES_PER_PAIR, 2 * GAMES_PER_PAIR, (long)(time(NULL) - started));
    fprintf(out, "**How games ended**: %d by HP, %d by Godhood (100 HP), %d by deck-out, %d hit the %d-turn cap (counted as draws). "
                 "%.1f rounds on average.\n\n",
            hp_wins, god_wins, deckout_wins, unfinished, MAX_TURNS,
            total ? (double)total_rounds / total : 0.0);
    fprintf(out, "**Stack**: %d attacks, %d stopped by a response; %d responses to attacks, %d responses to casts, %d counters.\n\n",
            attacks, attacks_stopped, responses_to_attacks, responses_to_casts, counters);
    fprintf(out, "Read with care: each deck played only %d games, so a win rate is about ±3.5%% (one standard error). "
                 "The AI is simple, so a deck that needs careful play can look weaker than it is.\n\n",
            deck_games[0]);

    /* decks */
    for (int d = 0; d < decks.deck_count; d++)
        deck_order[d] = d;
    qsort(deck_order, decks.deck_count, sizeof(int), by_winrate_desc);

    fprintf(out, "## Decks\n\n| Deck | Games | Win %% | Win %% going first | Win %% going second | Draws | Avg rounds |\n|---|---|---|---|---|---|---|\n");
    for (int k = 0; k < decks.deck_count; k++)
    {
        int d = deck_order[k];
        int second_games = deck_games[d] - deck_first_games[d];
        int second_wins = deck_wins[d] - deck_first_wins[d];

        fprintf(out, "| %s | %d | **%.0f%%** | %.0f%% | %.0f%% | %d | %.1f |\n",
                decks.decks[d].name, deck_games[d],
                100.0 * deck_wins[d] / deck_games[d],
                deck_first_games[d] ? 100.0 * deck_first_wins[d] / deck_first_games[d] : 0,
                second_games ? 100.0 * second_wins / second_games : 0,
                deck_draws[d], (double)deck_rounds[d] / deck_games[d]);
    }

    {
        int first_games = 0, first_wins = 0;
        for (int d = 0; d < decks.deck_count; d++)
        {
            first_games += deck_first_games[d];
            first_wins += deck_first_wins[d];
        }
        fprintf(out, "\nGoing first wins %.0f%% of games overall.\n\n", 100.0 * first_wins / first_games);
    }

    /* matchups */
    fprintf(out, "## Matchups\n\nRow deck's wins out of %d against the column deck.\n\n|  |", 2 * GAMES_PER_PAIR);
    for (int k = 0; k < decks.deck_count; k++)
        fprintf(out, " %d |", k + 1);
    fprintf(out, "\n|---|");
    for (int k = 0; k < decks.deck_count; k++)
        fprintf(out, "---|");
    fprintf(out, "\n");
    for (int r = 0; r < decks.deck_count; r++)
    {
        int d = deck_order[r];
        fprintf(out, "| %d. %s |", r + 1, decks.decks[d].name);
        for (int c = 0; c < decks.deck_count; c++)
        {
            int e = deck_order[c];
            if (d == e)
                fprintf(out, " - |");
            else
                fprintf(out, " %d |", vs_wins[d][e]);
        }
        fprintf(out, "\n");
    }

    /* cards */
    {
        int order[MAX_CARDS];
        int n = 0;

        for (int i = 0; i < db.card_count; i++)
        {
            double sum = 0;

            for (int d = 0; d < decks.deck_count; d++)
                sum += cast_deck_games[i][d] * (double)deck_wins[d] / deck_games[d];

            expected[i] = cast_games[i] ? sum / cast_games[i] : 0;

            if (cast_games[i] >= 10)
                order[n++] = i;
        }

        qsort(order, n, sizeof(int), by_castwin_desc);

        fprintf(out, "\n## Cards: win rate when cast\n\n"
                     "For each card cast in 10+ player-games: how often the player who cast it won that game, next to the "
                     "win rate of the deck(s) it was cast from. **Difference** is the useful column (sorted by it): above 0, games "
                     "where the card got cast went better than that deck's usual; below 0, worse. It's a hint, not proof: "
                     "a card that's only castable once you're ahead (or desperate) shifts it too, and cards in a single deck "
                     "are measured against that deck only.\n\n"
                     "| Card | Type | Cost | In decks | Times cast | Player-games cast | Win %% when cast | Deck's win %% | Difference | Damage dealt |\n|---|---|---|---|---|---|---|---|---|---|\n");
        for (int k = 0; k < n; k++)
        {
            int i = order[k];
            static const char *const TYPES[] = { "Spell", "Creature", "Artifact", "Environment", "?", "?", "?" };
            int t = db.cards[i].card_type;

            double rate = (double)cast_wins[i] / cast_games[i];

            fprintf(out, "| %s | %s | %d | %d | %d | %d | %.0f%% | %.0f%% | **%+.0f** | %ld |\n",
                    db.cards[i].name, (t >= 0 && t < 7) ? TYPES[t] : "?", db.cards[i].cost, in_decks[i],
                    casts[i], cast_games[i], 100.0 * rate, 100.0 * expected[i],
                    100.0 * (rate - expected[i]), damage_by_card[i]);
        }

        n = 0;
        for (int i = 0; i < db.card_count; i++)
            if (casts[i] > 0)
                order[n++] = i;
        qsort(order, n, sizeof(int), by_count_desc);

        fprintf(out, "\n## Most cast\n\n| Card | Times cast | Damage dealt |\n|---|---|---|\n");
        for (int k = 0; k < n && k < 20; k++)
            fprintf(out, "| %s | %d | %ld |\n", db.cards[order[k]].name, casts[order[k]], damage_by_card[order[k]]);

        fprintf(out, "\n## In a deck but never or rarely cast (under 5 times)\n\n");
        for (int i = 0; i < db.card_count; i++)
            if (in_decks[i] > 0 && casts[i] < 5)
                fprintf(out, "- %s (%d mana, in %d deck%s): cast %d times\n", db.cards[i].name, db.cards[i].cost,
                        in_decks[i], in_decks[i] == 1 ? "" : "s", casts[i]);

        fprintf(out, "\n## Not in any deck (no data)\n\n");
        {
            bool first = true;
            for (int i = 0; i < db.card_count; i++)
                if (in_decks[i] == 0)
                {
                    fprintf(out, "%s%s", first ? "" : ", ", db.cards[i].name);
                    first = false;
                }
            fprintf(out, "\n");
        }
    }

    fclose(out);
    return 0;
}
