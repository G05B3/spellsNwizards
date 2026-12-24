#include "platform.h"
#include "card_artwork.h"
#include "card_art_ported.h"
#include "card_art_extra.h"

#include <stdio.h>
#include <string.h>

/*=========================================================
    Credits
===========================================================

    ASCII art by other artists, as credited in the original
    game (../ASCII_Card_Game/cards.c):

        Elf Mage - Morfina
        Minotaur, Wyvern - Shanaka Dias
        Vampire, Vampire Bite (Vampiric Rite), Magic Spirit,
            Fire Elemental - Joan G. Stark
        Coloured dragons (the dragons) - Roland Waylor
        Dragon Lord (Dragon King) - [nosign]
        Skeleton - jjs
        Lightning Bolt - Dave Bird
        Electromancer (and its Pyromancer / Cryomancer
            reskins) - Dave Bird, Ts97, l42

    Chosen by the author (ascii_art_proposal.txt):

        Blood Moon, Frostbite, Shoal Fish, Scorched Lands,
            Azroth, Mermaid, Remora, Scare, Brainstorm - Joan G. Stark
        Orym, the Keen Eye - SSt (asciiart.website/art/6672)
        Dragon Egg, Leviathan Egg - Hayley Jane Wakenshaw (hjw)
        Fated Meteor - after Joan G. Stark's Blood Moon
        Soul Collector, Guardian Angel - Joan G. Stark
        Blood Pact - gnv
=========================================================*/

typedef struct
{
    const char *card;
    const char *artist;
} ArtCredit;

static const ArtCredit ART_CREDITS[] = {
    { "Elf Mage",        "Morfina" },
    { "Minotaur",        "Shanaka Dias" },
    { "Wyvern",          "Shanaka Dias" },
    { "Vampire",         "Joan G. Stark" },
    { "Bloodmoon Vampire", "Joan G. Stark (recoloured)" },
    { "Vampiric Rite",   "Joan G. Stark" },
    { "Magic Spirit",    "Joan G. Stark" },
    { "Fire Elemental",  "Joan G. Stark" },
    { "Armored Dragon",  "Roland Waylor" },
    { "Flaming Dragon",  "Roland Waylor" },
    { "Wise Dragon",     "Roland Waylor" },
    { "Ancient Dragon",  "Roland Waylor" },
    { "Bone Dragon",     "Roland Waylor" },
    { "Dragon King",     "unsigned ([nosign])" },
    { "Skeleton",        "jjs" },
    { "Blighted Skeleton", "jjs (recoloured, cracked)" },
    { "Lightning Bolt",  "Dave Bird" },
    { "Electromancer",   "Dave Bird, Ts97, l42" },
    { "Pyromancer",      "Dave Bird, Ts97, l42 (recoloured)" },
    { "Cryomancer",      "Dave Bird, Ts97, l42 (recoloured)" },
    { "Blood Moon",      "Joan G. Stark" },
    { "Frostbite",       "Joan G. Stark" },
    { "Shoal Fish",      "Joan G. Stark" },
    { "Scorched Lands",  "Joan G. Stark (trimmed)" },
    { "Azroth",          "Joan G. Stark (trimmed)" },
    { "Mermaid",         "Joan G. Stark (cropped)" },
    { "Scare",           "Joan G. Stark (trimmed)" },
    { "Brainstorm",      "Joan G. Stark" },
    { "Orym, the Keen Eye", "SSt (asciiart.website, cropped)" },
    { "Remora",          "Joan G. Stark (cropped, bubbles added)" },
    { "Dragon Egg",      "Hayley Jane Wakenshaw (cracks added)" },
    { "Leviathan Egg",   "Hayley Jane Wakenshaw (cracks added)" },
    { "Healing Spirit",  "Joan G. Stark (recoloured)" },
    { "Fated Meteor",    "after Joan G. Stark's Blood Moon" },
    { "Soul Collector",  "Joan G. Stark (jgs)" },
    { "Guardian Angel",  "Joan G. Stark (jgs)" },
    { "Blood Pact",      "gnv" },
};


const char *art_credit(
    const Card *card)
{
    if (card == NULL)
        return NULL;

    for (size_t i = 0; i < sizeof(ART_CREDITS) / sizeof(ART_CREDITS[0]); i++)
    {
        if (!strcmp(card->name, ART_CREDITS[i].card))
            return ART_CREDITS[i].artist;
    }

    return NULL;
}


/*=========================================================
    Primitive Drawing
=========================================================*/

void draw_outline(
    int x,
    int y,
    Color color)
{
    int i, j;

    set_color(color);

    gotoxy(x, y);

    printf(TL);

    for (i = 0; i < CLENGTH; i++)
        printf(HZ);

    printf(TR);

    for (j = 0; j < CHEIGHT; j++)
    {
        gotoxy(x, y + j + 1);

        if (j != 1)
        {
            printf(VL);

            gotoxy(x + CLENGTH + 1, y + j + 1);
            printf(VL);
        }
        else
        {
            printf(D1);

            for (i = 0; i < CLENGTH; i++)
                printf(HZ);

            printf(D2);
        }
    }

    gotoxy(x, y + CHEIGHT + 1);

    printf(BL);

    for (i = 0; i < CLENGTH; i++)
        printf(HZ);

    printf(BR);

    reset_color();
    fflush(stdout);
}

/*-------------------------------------------------------*/

void draw_card(
    int x,
    int y,
    const Card *card)
{
    int len;

    Color outline_color;

    if (card->card_type == CARD_ENVIRONMENT || card->card_type == CARD_NONE)
        outline_color = card->palette[0];
    else
        outline_color = CARD_TYPE_COLORS[card->card_type];

    draw_outline(x, y, outline_color);

    /*
        Card name
    */

    len = strlen(card->name);

    draw_text(
        x + CLENGTH / 2 - len / 2 + 1,
        y + 1,
        WHITE,
        "%s",
        card->name);

    /*
        Cost
    */

    if (card->card_type != CARD_NONE)
    {
        set_color(outline_color);

        gotoxy(x + CLENGTH + 2, y);

        printf(TL HZ HZ TR);

        gotoxy(x + CLENGTH + 2, y + 1);

        printf(VL "  " VL);

        gotoxy(x + CLENGTH + 2, y + 2);

        printf(BL HZ HZ BR);

        draw_text(
            x + CLENGTH + 3,
            y + 1,
            CYAN,
            "%2d",
            card->cost);

        reset_color();

        /*
            Creature stats

            Replace condition later by

                card->isCreature
        */

        if (card->card_type == CARD_CREATURE)
        {
            /*
                Attack
            */

            set_color(outline_color);

            gotoxy(x + CLENGTH + 2,
                   y + CHEIGHT - 4);

            printf(TL HZ HZ TR);

            gotoxy(x + CLENGTH + 2,
                   y + CHEIGHT - 3);

            printf(VL "  " VL);

            gotoxy(x + CLENGTH + 2,
                   y + CHEIGHT - 2);

            printf(BL HZ HZ BR);

            draw_text(
                x + CLENGTH + 3,
                y + CHEIGHT - 3,
                ATK_TYPE_COLORS[card->atk_type],
                "%2d",
                card->atk);

            /*
                HP
            */

            set_color(outline_color);

            gotoxy(x + CLENGTH + 2,
                   y + CHEIGHT - 1);

            printf(TL HZ HZ TR);

            gotoxy(x + CLENGTH + 2,
                   y + CHEIGHT);

            printf(VL "  " VL);

            gotoxy(x + CLENGTH + 2,
                   y + CHEIGHT + 1);

            printf(BL HZ HZ BR);

            draw_text(
                x + CLENGTH + 3,
                y + CHEIGHT,
                GREEN,
                "%2d",
                card->hp);
        }
    }

    /*
        Artwork
    */

    draw_image(x, y, card);
    fflush(stdout);
}

void delete_card(int x, int y)
{
    int i, j;

    for (i = 0; i < CHEIGHT + 2; i++)
    {
        gotoxy(x, y + i);
        for (j = 0; j < CLENGTH + 6; j++)
            printf(" ");
    }
    fflush(stdout);
}

/*=========================================================
    Empty
=========================================================*/

void draw_empty(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 1, y + 3, p[0], "                    ");
    draw_line(x + 1, y + 4, p[0], "                    ");
    draw_line(x + 1, y + 5, p[0], "                    ");
    draw_line(x + 1, y + 6, p[0], "                    ");
    draw_line(x + 1, y + 7, p[0], "                    ");
    draw_line(x + 1, y + 8, p[0], "                    ");
    draw_line(x + 1, y + 9, p[0], "                    ");
    draw_line(x + 1, y + 10, p[1], "                    ");
    draw_line(x + 1, y + 11, p[1], "                    ");
    draw_line(x + 1, y + 12, p[1], "                    ");
}

/*=========================================================
    Default Artwork
=========================================================*/

void draw_unknown(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(
        x + 5,
        y + 5,
        p[0],
        "Unknown");

    draw_line(
        x + 7,
        y + 6,
        p[1],
        "Art");
}

/*=========================================================
    Green Dragon
=========================================================*/

void draw_dragon(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 2, y + 4, p[0], "     ((     ))");
    draw_line(x + 2, y + 5, p[0], " ===  \\\\_v_//  ===");
    draw_line(x + 2, y + 6, p[0], "   ====)_^_(====");
    draw3(x + 2, y + 7, p[0], " =====/ ", p[1], "O O", p[0], " \\=====");
    draw_line(x + 2, y + 8, p[0], "   = | /_ _\\ | =");
    draw_line(x + 2, y + 9, p[0], "  =   \\/_ _\\/   =");
    draw_line(x + 2, y + 10, p[0], "       \\_ _/");
    draw_line(x + 2, y + 11, p[0], "       (o_o)");
    draw_line(x + 2, y + 12, p[0], "        VwV");
}

/*=========================================================
    Warrior
=========================================================*/

void draw_warrior(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 2, y + 4, p[0], "       ,");
    draw_line(x + 2, y + 5, p[0], "   ,   |\\ ,__");
    draw_line(x + 2, y + 6, p[0], "   |\\   \\/   `.");
    draw_line(x + 2, y + 7, p[0], "   \\ `-.:.     `\\");
    draw_line(x + 2, y + 8, p[0], "    `-.__ `\\=====|");
    draw(x + 2, y + 9, p[0], "       /=`'", p[1], "/   ^_\\");
    draw_line(x + 2, y + 10, p[1], "     .'   /\\   .=)");
    draw_line(x + 2, y + 11, p[1], "  .-'  .'|  '-(/_|");
    draw_line(x + 2, y + 12, p[1], ".'  __(  \\  .'`");
}

/*=========================================================
    Mage
=========================================================*/

void draw_mage(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    bool skeleton_mage = (p[0] == PURPLE && p[1] == MAGENTA && p[2] == GRAY);

    draw_line(x + 2, y + 4, p[0], "              _,-'|");
    draw_line(x + 2, y + 5, p[0], "           ,-'._  |");
    if (skeleton_mage)
    {
        draw4(x + 2, y + 6, p[1], " .||,      ", p[0], "|", p[2], "()()", p[0], "\\ |");
        draw4(x + 2, y + 7, p[1], "\\.`',/     ", p[0], "\\", p[2], " 4A ", p[0], "| |");
        draw4(x + 2, y + 8, p[1], "= ,. =      ", p[0], "|", p[2], "nnm", p[0], "| |");
        draw4(x + 2, y + 9, p[1], "/ || \\    ", p[0], ",-'\\", p[2], "v", p[0], "/,'`");
    }
    else
    {
        draw4(x + 2, y + 6, p[1], " .||,      ", p[0], "|", p[2], "####", p[0], "\\ |");
        draw4(x + 2, y + 7, p[1], "\\.`',/     ", p[0], "\\", p[2], "####", p[0], "| |");
        draw4(x + 2, y + 8, p[1], "= ,. =      ", p[0], "|", p[2], "###", p[0], "| |");
        draw4(x + 2, y + 9, p[1], "/ || \\    ", p[0], ",-'\\", p[2], "#", p[0], "/,'`");
    }
    draw_line(x + 2, y + 10, p[1], "  ||     ");
    draw_line(x + 11, y + 10, p[0], ",'   `,,. ");
    draw_line(x + 2, y + 11, p[1], "  ,|");
    draw_line(x + 6, y + 11, p[0], "____,' , ,;' \\|");
    draw3(x + 2, y + 12, p[0], " (3", p[1], "|", p[0], "\\    _/|/'   _|");
}

/*=========================================================
    Goblin
=========================================================*/

void draw_goblin(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    bool hobgoblin = (p[0] == ORANGE && p[1] == YELLOW && p[2] == WHITE);
    bool big_goblin = (p[0] == OLIVE && p[1] == YELLOW && p[2] == WHITE);

    if (hobgoblin)
    {
        draw_line(x + 1, y + 4, p[0], "     /(.----.)\\");
        draw_line(x + 1, y + 5, p[0], " |\\  \\/      \\/  _");
    }
    else
    {
        draw_line(x + 1, y + 4, p[0], "       .----.");
        draw_line(x + 1, y + 5, p[0], " |\\   /      \\   /|");
    }
    if (big_goblin)
    {
        draw_line(x + 1, y + 6, p[0], " | \\ / ^~vv~^ \\ / |");
    }
    else
    {
        draw_line(x + 1, y + 6, p[0], " | \\ / =.  .= \\ / |");
    }
    draw_line(x + 1, y + 7, p[0], " \\( \\   ");
    draw3(x + 9, y + 7, p[1], "o", p[0], "\\/", p[1], "o");
    draw_line(x + 13, y + 7, p[0], "   / )/");
    draw_line(x + 1, y + 8, p[0], "  \\_, '-/  \\-' ,_/");
    draw_line(x + 1, y + 9, p[0], "    /   \\__/   \\");
    draw_line(x + 1, y + 10, p[0], "    \\ \\__/\\__/ /");
    draw3(x + 1, y + 11, p[0], "  ___\\ ", p[2], "\\|--|/", p[0], " /___");
    draw_line(x + 1, y + 12, p[0], "/`    \\      /    `\\");
}

/*=========================================================
    Spear Goblin
=========================================================*/

void draw_spear_goblin(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 1, y + 3, p[5], " .");
    draw(x + 1, y + 4, p[5], "/ \\      ", p[0], ".----.");
    draw4(x + 1, y + 5, p[5], "\\./", p[0], "|\\   /", p[3], "______", p[0], "\\   /");
    draw4(x + 1, y + 6, p[4], " | ", p[0], "| \\ ", p[3], "|________| ", p[0], "/ ");
    draw6(x + 1, y + 7, p[4], " | ", p[0], "\\( \\   ", p[1], "o", p[0], "\\/", p[1], "o   ", p[0], "/ )");
    draw(x + 1, y + 8, p[4], " |  ", p[0], "\\_, '-/  \\-' ,_/");
    draw(x + 1, y + 9, p[4], " |    ", p[0], "/   \\__/   \\");
    draw(x + 1, y + 10, p[4], " |    ", p[0], "\\ \\__/\\__/ /");
    draw4(x + 1, y + 11, p[4], " |  ", p[0], "___\\ ", p[2], "\\|--|/ ", p[0], "/__");
    draw(x + 1, y + 12, p[4], " | ", p[0], "/    \\      /    ");
}

/*=========================================================
    Goblin Chieftain
=========================================================*/

void draw_goblin_chief(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 1, y + 3, p[3], "       /\\/\\/\\");
    draw_line(x + 1, y + 4, p[3], "      /||||||\\");
    draw3(x + 1, y + 5, p[0], " |\\  ", p[3], "/________\\  ", p[0], "/|");
    draw3(x + 1, y + 6, p[0], " | \\ / ~~  .", p[4], ") ", p[0], "\\ / |");
    draw5(x + 1, y + 7, p[0], " \\( \\   ", p[1], "o", p[0], "\\/", p[4], "x   ", p[0], "/ )/");
    draw3(x + 1, y + 8, p[0], "  \\_, '-/ ", p[4], "(", p[0], "\\-' ,_/");
    draw_line(x + 1, y + 9, p[0], "    /   \\__/   \\");
    draw_line(x + 1, y + 10, p[0], "    \\ ___/\\___ /");
    draw3(x + 1, y + 11, p[0], "  ___\\ ", p[2], "\\|  vv ", p[0], "/___");
    draw_line(x + 1, y + 12, p[0], " /    \\      /    \\");
}

/*=========================================================
    Mana Hoarder
=========================================================*/

void draw_mana_hoarder(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 1, y + 3, p[4], "        *");
    draw_line(x + 1, y + 4, p[4], "        *x*");
    draw(x + 1, y + 5, p[4], "         **    ", p[5], "**");
    draw(x + 1, y + 6, p[2], "        _____ ", p[5], "*x*");
    draw4(x + 1, y + 7, p[2], "      / ", p[3], "v v v ", p[2], "\\ ", p[5], "*");
    draw3(x + 1, y + 8, p[0], "    )/", p[2], "\\_______/", p[0], "\\(_");
    draw_line(x + 1, y + 9, p[0], "  /    .-----.    \\");
    draw_line(x + 1, y + 10, p[0], " | |\\ /       \\ /| |");
    draw3(x + 1, y + 11, p[0], " | | \\\\ ", p[1], "o   o ", p[0], "// | |");
    draw_line(x + 1, y + 12, p[0], " |  \\( \\  ^  / )/  |");
}

/*=========================================================
    Goblin Shaman
=========================================================*/

void draw_goblin_shaman(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 1, y + 3, p[4], " .-.        /\\");
    draw3(x + 1, y + 4, p[4], "(", p[5], "o o", p[4], ")      /  \\");
    draw3(x + 1, y + 5, p[4], " \\_/", p[0], "|\\  ", p[4], "\\_/____\\_/  ");
    draw(x + 1, y + 6, p[3], "  | ", p[0], "| \\ _/=.  .=\\_ /");
    draw6(x + 1, y + 7, p[3], "  | ", p[0], "\\( \\   ", p[1], "o", p[0], "\\/", p[1], "o   ", p[0], "/ ");
    draw(x + 1, y + 8, p[3], "  |  ", p[0], "\\_, '-/  \\-' ,_");
    draw(x + 1, y + 9, p[3], "  |\\   ", p[0], "/   \\__/   \\");
    draw(x + 1, y + 10, p[3], "  | \\ ", p[0], " \\ \\__/\\__/ /");
    draw4(x + 1, y + 11, p[3], "  |  ", p[0], "___\\ ", p[2], "\\|--|/ ", p[0], "/__");
    draw(x + 1, y + 12, p[3], "  | ", p[0], "/    \\      /  ");
}

/*=========================================================
    Priest
=========================================================*/

void draw_priest(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 1, y + 5, p[0], "              _,._");
    draw(x + 1, y + 6, p[1], "  .||,", p[0], "       /_ _\\\\");
    draw(x + 1, y + 7, p[1], " \\.`',/ ", p[0], "     |'L'| |");
    draw(x + 1, y + 8, p[1], " = ,. =", p[0], "      | -,| L");
    draw(x + 1, y + 9, p[1], " / || \\", p[0], "    ,-'\\\"/,'`");
    draw(x + 1, y + 10, p[1], "   ||", p[0], "     ,'   `,,. ");
    draw(x + 1, y + 11, p[1], "   ,|", p[0], "____,' , ,;' \\|");
    draw3(x + 1, y + 12, p[0], "  (3", p[1], "|", p[0], "\\    _/|/'   _|");
}

/*=========================================================
    Draw Horn
=========================================================*/

void draw_horn(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 5, y + 5, p[0], " ___");
    draw3(x + 5, y + 6, p[0], "(", p[1], "___", p[0], "(");
    draw3(x + 5, y + 7, p[0], " \\", p[1], "___", p[0], "\\");
    draw_line(x + 5, y + 8, p[0], "  \\   \\");
    draw3(x + 5, y + 9, p[0], "   \\", p[1], "  ", p[0], "|");
    draw3(x + 5, y + 10, p[0], "    \\", p[1], "_", p[0], "|");
    draw_line(x + 5, y + 11, p[0], "     \\|");
}

/*=========================================================
    Thief
=========================================================*/

void draw_thief(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 1, y + 4, p[0], "          ______");
    draw_line(x + 1, y + 5, p[0], "        .'      `.");
    draw_line(x + 1, y + 6, p[0], "  /.   /          \\");
    draw_line(x + 1, y + 7, p[0], "  '.'.:            :");
    draw_line(x + 1, y + 8, p[0], "  _.:'|   ,--------|");
    draw3(x + 1, y + 9, p[0], "  '-.'|  | ", p[1], "v     v", p[0], " :");
    draw_line(x + 1, y + 10, p[0], "     :  \\_.---`**-.*");
    draw_line(x + 1, y + 11, p[0], "   __  \\           ;");
    draw_line(x + 1, y + 12, p[0], ".-'\\__  :         /");
}

/*=========================================================
    Skeleton
=========================================================*/

void draw_skeleton(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    /*
        Blighted Skeleton: palette 0 bones, 1 the glowing
        eye, 2 the blight cracks.
    */
    if (!strcmp(card->name, "Blighted Skeleton"))
    {
        draw_line(x + 1, y + 3, p[0], "       __ _");
        draw3(x + 1, y + 4, p[0], "     .' ", p[2], "/", p[0], "Y '>,");
        draw5(x + 1, y + 5, p[0], "    / _ ", p[2], "\\", p[0], " _ ", p[2], ",", p[0], " \\");
        draw3(x + 1, y + 6, p[0], "    )(_) (", p[1], "#", p[0], ")(|}");
        draw3(x + 1, y + 7, p[0], "    {  4A ", p[2], "`", p[0], " } /");
        draw_line(x + 1, y + 8, p[0], "     \\uLu_J/\\l");
        draw3(x + 1, y + 9, p[0], "     |3  ", p[2], ",", p[0], " p)/");
        draw_line(x + 1, y + 10, p[0], "     /nnm_n//");
        draw_line(x + 1, y + 11, p[0], "     \\_>-<_/");
        return;
    }

    draw_line(x + 1, y + 3, p[0], "       __ _");
    draw_line(x + 1, y + 4, p[0], "     .'  Y '>,");
    draw_line(x + 1, y + 5, p[0], "    / _   _   \\");
    draw_line(x + 1, y + 6, p[0], "    )(_) (_)(|}");
    draw_line(x + 1, y + 7, p[0], "    {  4A   } /");
    draw_line(x + 1, y + 8, p[0], "     \\uLuJJ/\\l");
    draw_line(x + 1, y + 9, p[0], "     |3    p)/");
    draw_line(x + 1, y + 10, p[0], "     /nnm_n//");
    draw_line(x + 1, y + 11, p[0], "     \\_>-<_/");
}

/*=========================================================
    Question Mark (e.g., Amnesia)
=========================================================*/

void draw_question(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 6, y + 4, p[0], "  ______");
    draw_line(x + 6, y + 5, p[0], " |######|");
    draw_line(x + 6, y + 6, p[0], " |#|  |#|");
    draw_line(x + 6, y + 7, p[0], "    __|#|");
    draw_line(x + 6, y + 8, p[0], "   |####|");
    draw_line(x + 6, y + 9, p[0], "   |#|");
    draw_line(x + 6, y + 10, p[0], "    _");
    draw_line(x + 6, y + 11, p[0], "   |#|");
}

/*=========================================================
    Mist
=========================================================*/

void draw_mist(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 1, y + 3, p[0], "   ###          ####");
    draw_line(x + 1, y + 4, p[0], "##########   #######");
    draw_line(x + 1, y + 5, p[0], "#########   ########");
    draw_line(x + 1, y + 6, p[0], " #######     ######");
    draw_line(x + 1, y + 7, p[0], "#########   ");
    draw_line(x + 1, y + 8, p[0], " ###########   ### ");
    draw_line(x + 1, y + 9, p[0], "   #######    ######");
    draw_line(x + 1, y + 10, p[0], "                ###");
    draw_line(x + 1, y + 11, p[0], "       #######");
}

/*=========================================================
    Soldier
=========================================================*/

void draw_soldier(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    bool dragonslayer_art = (p[0] == BLUE && p[1] == WHITE && p[2] == RED && p[3] == YELLOW);

    if (dragonslayer_art)
    {
        draw_line(x + 1, y + 4, p[0], "         ) ,^^. (");
        draw(x + 1, y + 5, p[2], "      .", p[0], " /(;\\  /:)\\");
        draw3(x + 1, y + 6, p[2], "     /.", p[1], "\\", p[0], "\\/  \\/  \\/");
        draw4(x + 1, y + 7, p[1], "     |.|", p[0], "<.<_\\/", p[3], "#", p[0], ">,>  ");
    }
    else
    {
        draw_line(x + 1, y + 4, p[0], "           ,'`.     ");
        draw(x + 1, y + 5, p[1], "      .", p[0], "   ;\\  /:    ");
        draw(x + 1, y + 6, p[1], "     /.\\", p[0], " /  \\/  \\   ");
        draw(x + 1, y + 7, p[1], "     |.|", p[0], "<.<_\\/_>,>  ");
    }
    draw(x + 1, y + 8, p[1], "     |.| ", p[0], "\\`.::,'/   ");
    draw(x + 1, y + 9, p[1], "     |.|", p[0], ",'.'||'/.  ");
    draw3(x + 1, y + 10, p[0], "  ,-'", p[1], "|.|", p[0], ".`.____,'`. ");
    draw3(x + 1, y + 11, p[0], ",' .`", p[1], "|.| ", p[0], "`.____,;/ \\");
    draw3(x + 1, y + 12, p[0], "'=-.`", p[1], "|.|", p[0], "\\ .   \\ |,':");
}

/*=========================================================
    Nature's Blessing
=========================================================*/

void draw_particles(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 1, y + 4, p[0], "                 *  ");
    draw_line(x + 1, y + 5, p[0], "                x*  ");
    draw_line(x + 1, y + 6, p[0], "                *   ");
    draw_line(x + 1, y + 7, p[1], "  *                 ");
    draw_line(x + 1, y + 8, p[1], "  *x*               ");
    draw(x + 1, y + 9, p[1], "   **", p[2], "     **        ");
    draw_line(x + 1, y + 10, p[2], "         *x*        ");
    draw_line(x + 1, y + 11, p[2], "          *        ");
}

/*=========================================================
    Embers
=========================================================*/

void draw_embers(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 1, y + 4, p[0], "                '   ");
    draw(x + 1, y + 5, p[1], "               ;", p[0], "(   ");
    draw3(x + 1, y + 6, p[0], "             (", p[2], " . ", p[1], ") ");
    draw_line(x + 1, y + 7, p[0], "   '                ");
    draw(x + 1, y + 8, p[1], "  ;", p[0], "(                ");
    draw3(x + 1, y + 9, p[1], "(", p[2], " . ", p[0], ")        ");
    draw_line(x + 1, y + 10, p[0], "        '           ");
    draw(x + 1, y + 11, p[1], "       ;", p[0], "(           ");
    draw_line(x + 1, y + 12, p[2], "       .            ");
}

/*=========================================================
    Knight
=========================================================*/

void draw_knight(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 1, y + 4, p[1], "         {}         ");
    draw_line(x + 1, y + 5, p[1], "         {}         ");
    draw_line(x + 1, y + 6, p[0], "        .--.        ");
    draw_line(x + 1, y + 7, p[0], "       /.--.\\       ");
    draw_line(x + 1, y + 8, p[0], "       |====|       ");
    draw_line(x + 1, y + 9, p[0], "       |`::`|       ");
    /* the shield (bottom right, with the torso edge it hangs on) has its own colour, p[2] */
    draw_line(x + 1, y + 10, p[0], "   .-;`\\..../`;");
    draw_line(x + 16, y + 10, p[2], "_.-^-");
    draw_line(x + 1, y + 11, p[0], "  /  |...::..");
    draw_line(x + 14, y + 11, p[2], "|`");
    draw_line(x + 16, y + 11, p[0], "   ");
    draw_line(x + 19, y + 11, p[2], ":");
    draw_line(x + 20, y + 11, p[0], " ");
    draw_line(x + 1, y + 12, p[0], " |   /'''::''");
    draw_line(x + 14, y + 12, p[2], "|");
    draw_line(x + 15, y + 12, p[0], "   ");
    draw_line(x + 18, y + 12, p[2], ".:.");
}

/*=========================================================
    Commander
=========================================================*/

void draw_commander(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 1, y + 3, p[0], "      ___");
    draw_line(x + 1, y + 4, p[0], "    ,` -.)          ");
    draw4(x + 1, y + 5, p[0], "   ( _/", p[1], "-", p[0], "\\\\", p[1], "-._       ");
    draw(x + 1, y + 6, p[0], "  /,", p[1], "|`--._,-^|      ");
    draw(x + 1, y + 7, p[0], "  \\_", p[1], "| |`-._/||      ");
    draw_line(x + 1, y + 8, p[1], "    |  `-, / |      ");
    draw_line(x + 1, y + 9, p[1], "    |     || |      ");
    draw_line(x + 1, y + 10, p[1], "     `r-._||/   __  ");
    draw_line(x + 1, y + 11, p[1], " __,-<_     )`-/  `.");
    draw_line(x + 1, y + 12, p[1], "'  \\   `---'   \\    ");
}

/*=========================================================
    Archer
=========================================================*/

void draw_archer(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 1, y + 3, p[1], "            /\\.");
    draw_line(x + 1, y + 4, p[1], "           /   :.");
    draw_line(x + 1, y + 5, p[1], "          /     \\\\");
    draw4(x + 1, y + 6, p[0], "       ,;", p[1], "/", p[0], ",", p[1], "      ::");
    draw4(x + 1, y + 7, p[0], "   ___:c", p[1], "/", p[0], ".(      ", p[1], "||");
    draw3(x + 1, y + 8, p[0], " ,'  _|:)>>>--,-'", p[1], "B)", p[0], ">");
    draw4(x + 1, y + 9, p[0], "(  '---'", p[1], "\\", p[0], "--'` ", p[1], "_,'||");
    draw(x + 1, y + 10, p[0], " `--.    ", p[1], "\\ ,-'   ;;");
    draw(x + 1, y + 11, p[0], "     |    ", p[1], "\\|    //");
    draw(x + 1, y + 12, p[0], "     |     ", p[1], "\\   ;'");
}

/*=========================================================
    King
=========================================================*/

void draw_king(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 2, y + 3, p[2], "       .+. ");
    draw5(x + 2, y + 4, p[2], "    (^", p[1], "\\/", p[2], "^", p[1], "\\/", p[2], "^)");
    draw7(x + 2, y + 5, p[2], "     \\", p[3], "@", p[1], "*", p[4], "@", p[1], "*", p[3], "@", p[2], "/");
    draw_line(x + 2, y + 6, p[2], "     {_____}");
    draw_line(x + 2, y + 7, p[0], "    ///\"\"\"\\\\\\");
    draw_line(x + 2, y + 8, p[0], "    (/6   6\\)");
    draw_line(x + 2, y + 9, p[0], "     ||=^=||");
    draw_line(x + 2, y + 10, p[0], "     \\\\\\\\///");
    draw_line(x + 2, y + 11, p[0], "      \\\\///");
}

/*=========================================================
    Vampire
=========================================================*/

void draw_vampire(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 1, y + 4, p[0], "| (   \\  /____\\__\\");
    draw4(x + 1, y + 5, p[0], " \\ \\      (_", p[1], "()", p[0], " (_", p[1], "()");
    draw_line(x + 1, y + 6, p[0], "  \\ \\            ._");
    draw_line(x + 1, y + 7, p[0], "   \\               \\");
    draw_line(x + 1, y + 8, p[0], "/\\ |`       (______/");
    draw_line(x + 1, y + 9, p[0], "  \\|     /\\___/");
    draw(x + 1, y + 10, p[0], "   \\     \\||", p[2], "VV");
    draw3(x + 1, y + 11, p[0], "    \\     \\|", p[2], "\"\"\"\"", p[0], ",");
    draw_line(x + 1, y + 12, p[0], "     \\     ______)");
}

/*=========================================================
    Vampiric Rite
=========================================================*/

void draw_mouth(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 1, y + 3, p[0], "       __   __");
    draw_line(x + 1, y + 4, p[0], "    .-'  \".\"  '-.");
    draw_line(x + 1, y + 5, p[0], "  .'   ___,___   '.");
    draw3(x + 1, y + 6, p[0], " ;__.-;", p[1], " | | | ", p[0], ";-.__;");
    draw3(x + 1, y + 7, p[0], " |", p[1], " \\  | | | | |  / ", p[0], "|");
    draw3(x + 1, y + 8, p[0], "  \\ ", p[1], "\\/`\"`\"`\"`\"`\\/ ", p[0], "/");
    draw3(x + 1, y + 9, p[0], "   \\", p[1], "_.-,-,-,-,-._", p[0], "/");
    draw3(x + 1, y + 10, p[0], "    \\", p[1], "`-:_|_|_:-'", p[0], "/");
    draw_line(x + 1, y + 11, p[0], "     '._______.'");
}

/*=========================================================
    Lightning Bolt
=========================================================*/

void draw_lightning(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 1, y + 3, p[0], "     (__         __)");
    draw_line(x + 1, y + 4, p[0], "       (_________)");
    draw_line(x + 1, y + 5, p[1], "         _/  /");
    draw_line(x + 1, y + 6, p[1], "        /  _/");
    draw_line(x + 1, y + 7, p[1], "      _/  /");
    draw_line(x + 1, y + 8, p[1], "     / __/");
    draw_line(x + 1, y + 9, p[1], "   _/ /");
    draw_line(x + 1, y + 10, p[1], "  /__/");
    draw_line(x + 1, y + 11, p[1], " //");
    draw_line(x + 1, y + 12, p[1], "/'");
}

/*=========================================================
    Grove
=========================================================*/

void draw_grove(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 1, y + 3, p[1], "__.___\\\\, \\\\/ -.\\||");
    draw_line(x + 1, y + 4, p[1], "  `7-,--.`._||  / /");
    draw_line(x + 1, y + 5, p[1], "  /'     `-. `./ / |");
    draw(x + 1, y + 6, p[2], "  oooooooooo", p[1], "|    |//");
    draw(x + 1, y + 7, p[2], " ooooooooooooo", p[1], "    /");
    draw(x + 1, y + 8, p[2], "   oooooooooo", p[1], "-   |");
    draw_line(x + 1, y + 9, p[1], "            |   =|");
    draw_line(x + 1, y + 10, p[1], "            |    |");
    draw3(x + 1, y + 11, p[3], "-----------", p[1], "/ ,  . ", p[3], "-");
}

/*=========================================================
    Snow Storm
=========================================================*/

void draw_snow(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw3(x + 1, y + 3, p[1], "*       ", p[2], ".        ", p[1], "*");
    draw3(x + 1, y + 4, p[2], "    .    ", p[3], "*    ", p[2], ".");
    draw(x + 1, y + 5, p[1], "        *       ", p[2], ".");
    draw3(x + 1, y + 6, p[3], "   *    ", p[2], ".      ", p[1], "*");
    draw(x + 1, y + 7, p[2], "       .     ", p[1], "*     *");
    draw3(x + 1, y + 8, p[2], "  .       ", p[3], "*       ", p[2], ".");
    draw(x + 1, y + 9, p[1], "       *       ", p[2], ".  ");
    draw3(x + 1, y + 10, p[1], "*       ", p[2], ".      ", p[3], "*   ");
    draw3(x + 1, y + 11, p[2], "   .   ", p[3], "*       ", p[2], ".");
    draw(x + 1, y + 12, p[2], "       .      ", p[1], "* ");
}

/*=========================================================
    Graveyard
=========================================================*/

void draw_graveyard(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 1, y + 5, p[0], "      .-'~~~`-.");
    draw_line(x + 1, y + 6, p[0], "    .'         `.");
    draw3(x + 1, y + 7, p[0], "    |  ", p[1], "R  I  P  ", p[0], "|");
    draw_line(x + 1, y + 8, p[0], "    |           |");
    draw_line(x + 1, y + 9, p[0], "    |           |");
    draw3(x + 1, y + 10, p[2], "  \\\\", p[0], "|           |", p[2], "//");
    draw_line(x + 1, y + 11, p[2], "^^^^^^^^^^^^^^^^^^^^");
}


/*
    Swamp King: the Goblin Chieftain among swamp bubbles.
*/
void draw_swamp_king(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_goblin_chief(x, y, card);

    /* the hat makes way for the King's crown (without its top ".+.", one wider) */
    draw_line(x + 6, y + 3, p[0], "          ");
    draw_line(x + 6, y + 4, p[0], "          ");
    draw_line(x + 6, y + 5, p[0], "          ");
    draw_line(x + 6, y + 3, p[3], "(^");
    draw_line(x + 8, y + 3, p[6], "\\/");
    draw_line(x + 10, y + 3, p[3], "^^");
    draw_line(x + 12, y + 3, p[6], "\\/");
    draw_line(x + 14, y + 3, p[3], "^)");
    draw_line(x + 7, y + 4, p[3], "\\");
    draw_line(x + 8, y + 4, p[7], "@");
    draw_line(x + 9, y + 4, p[6], "*");
    draw_line(x + 10, y + 4, p[8], "@@");
    draw_line(x + 12, y + 4, p[6], "*");
    draw_line(x + 13, y + 4, p[7], "@");
    draw_line(x + 14, y + 4, p[3], "/");
    draw_line(x + 7, y + 5, p[3], "{______}");
    draw_line(x + 2, y + 3, p[5], "O");
    draw_line(x + 17, y + 3, p[5], "o");
    draw_line(x + 1, y + 4, p[5], ".");
    draw_line(x + 4, y + 4, p[5], "o");
    draw_line(x + 16, y + 4, p[5], ".");
    draw_line(x + 19, y + 4, p[5], "O");
    draw_line(x + 20, y + 5, p[5], ".");
    draw_line(x + 20, y + 6, p[5], "o");
    draw_line(x + 2, y + 9, p[5], "o");
    draw_line(x + 19, y + 9, p[5], "o");
    draw_line(x + 1, y + 10, p[5], "O");
    draw_line(x + 18, y + 10, p[5], ".");
    draw_line(x + 20, y + 11, p[5], "O");
}


/*=========================================================
    Dispatcher
=========================================================*/

void draw_image(
    int x,
    int y,
    const Card *card)
{
    draw_empty(x, y, card);
    switch (card->image_id)
    {
    case 0:
        draw_warrior(x, y, card);
        break;

    case 1:
        draw_mage(x, y, card);
        break;

    case 2:
        draw_priest(x, y, card);
        break;

    // Armored Dragon, Flaming Dragon, Wise Dragon, Ancient Dragon, Bone Dragon
    case 3:
        draw_dragon(x, y, card);
        break;

    // Goblin, Hobgoblin
    case 4:
        draw_goblin(x, y, card);
        break;

    // Soldier
    case 5:
        draw_soldier(x, y, card);
        break;

    // Thief
    case 6:
        draw_thief(x, y, card);
        break;

    // Particles (Nature's Blessing)
    case 7:
        draw_particles(x, y, card);
        break;

    case 8:
        draw_commander(x, y, card);
        break;

    // Knight, Royal Guard, Shield Bearer
    case 9:
        draw_knight(x, y, card);
        break;

    // Embers
    case 10:
        draw_embers(x, y, card);
        break;

    // Archer
    case 11:
        draw_archer(x, y, card);
        break;

    // King
    case 12:
        draw_king(x, y, card);
        break;

    // Spear Goblin
    case 13:
        draw_spear_goblin(x, y, card);
        break;

    // Goblin Shaman
    case 14:
        draw_goblin_shaman(x, y, card);
        break;

    // Horn
    case 15:
        draw_horn(x, y, card);
        break;

    // Goblin Chieftain
    case 16:
        draw_goblin_chief(x, y, card);
        break;

    case 17:
        draw_mana_hoarder(x, y, card);
        break;

    case 18:
        draw_grove(x, y, card);
        break;

    case 19:
        draw_snow(x, y, card);
        break;

    // Skeleton, Blighted Skeleton
    case 20:
        draw_skeleton(x, y, card);
        break;

    case 21:
        draw_graveyard(x, y, card);
        break;

    case 22:
        draw_question(x, y, card);
        break;

    case 23:
        draw_mist(x, y, card);
        break;

    // Vampire, Bloodmoon Vampire
    case 24:
        draw_vampire(x, y, card);
        break;

    case 25:
        draw_lightning(x, y, card);
        break;

    case 26:
        draw_mouth(x, y, card);
        break;

    /*
        Ported from the original game (card_art_ported.c).
    */
    // Paladin's Shield, Reflecting Shield
    case 27:
        draw_paladins_shield(x, y, card);
        break;

    // Grand Wizard
    case 28:
        draw_grand_wizard(x, y, card);
        break;

    // Lich
    case 29:
        draw_lich(x, y, card);
        break;

    // Magic Spirit, Healing Spirit
    case 30:
        draw_magic_spirit(x, y, card);
        break;

    // Fire Elemental
    case 31:
        draw_fire_elemental(x, y, card);
        break;

    // Ice Elemental
    case 32:
        draw_ice_elemental(x, y, card);
        break;

    // Magic Pumpkin
    case 33:
        draw_magic_pumpkin(x, y, card);
        break;

    // Book of Wisdom
    case 34:
        draw_book_of_wisdom(x, y, card);
        break;

    // Batgoyle
    case 35:
        draw_batgoyle(x, y, card);
        break;

    // Cursed Statue
    case 36:
        draw_cursed_statue(x, y, card);
        break;

    // Darkling, Blight Imp
    case 37:
        draw_darkling(x, y, card);
        break;

    // Toxic Vex, Demonic Vex
    case 38:
        draw_toxic_vex(x, y, card);
        break;

    // Hoomus
    case 39:
        draw_hoomus(x, y, card);
        break;

    // Elf Mage
    case 40:
        draw_elf_mage(x, y, card);
        break;

    // Elf Monk
    case 41:
        draw_elf_monk(x, y, card);
        break;

    // Wyvern
    case 42:
        draw_wyvern(x, y, card);
        break;

    // Heal Force
    case 43:
        draw_heal_force(x, y, card);
        break;

    // Kraken's Tentacle
    case 44:
        draw_krakens_tentacle(x, y, card);
        break;

    // Kraken
    case 45:
        draw_kraken(x, y, card);
        break;

    // Paladin's Sword, Dragonsbane
    case 46:
        draw_sword(x, y, card);
        break;

    // Minotaur
    case 47:
        draw_minotaur(x, y, card);
        break;

    // Dragon King
    case 48:
        draw_dragon_king(x, y, card);
        break;

    // Mana Coiler
    case 49:
        draw_mana_coiler(x, y, card);
        break;

    // Arachna
    case 50:
        draw_arachna(x, y, card);
        break;

    // Harvester Crab, Collector Crab
    case 51:
        draw_crab(x, y, card);
        break;

    // Plague
    case 52:
        draw_plague(x, y, card);
        break;

    // Electromancer, Pyromancer, Cryomancer
    case 53:
        draw_mancer(x, y, card);
        break;

    /*
        Chosen and designed by the author (card_art_extra.c).
    */
    // Blood Moon
    case 54:
        draw_blood_moon(x, y, card);
        break;

    // Fireball
    case 55:
        draw_fireball(x, y, card);
        break;

    // Sea King's Trident
    case 56:
        draw_trident(x, y, card);
        break;

    // Frostbite
    case 57:
        draw_frostbite(x, y, card);
        break;

    // Shoal Fish
    case 58:
        draw_shoal_fish(x, y, card);
        break;

    // Dragon Egg, Leviathan Egg
    case 59:
        draw_egg(x, y, card);
        break;

    // Antidote, Purify
    case 60:
        draw_vial(x, y, card);
        break;

    // Underworld Wasteland
    case 61:
        draw_wasteland(x, y, card);
        break;

    // Scorched Lands
    case 62:
        draw_scorched_lands(x, y, card);
        break;

    // Azroth
    case 63:
        draw_azroth(x, y, card);
        break;

    // Mermaid
    case 64:
        draw_mermaid(x, y, card);
        break;

    // Remora
    case 65:
        draw_remora(x, y, card);
        break;

    // Scare
    case 66:
        draw_gargoyle(x, y, card);
        break;

    // Necromance
    case 67:
        draw_reaper(x, y, card);
        break;

    // Necromancer's Scythe
    case 68:
        draw_scythe(x, y, card);
        break;

    // Deep Sea Rock
    case 69:
        draw_sea_rock(x, y, card);
        break;

    // Brainstorm
    case 70:
        draw_bulb(x, y, card);
        break;

    // Thought Reaper
    case 71:
        draw_thought_reaper(x, y, card);
        break;

    // Orym, the Keen Eye
    case 72:
        draw_orym(x, y, card);
        break;

    // Swamp King
    case 73:
        draw_swamp_king(x, y, card);
        break;

    // Slime
    case 75:
        draw_slime(x, y, card);
        break;

    // Tidal Wave
    case 76:
        draw_tidal_wave(x, y, card);
        break;

    // Minimize
    case 77:
        draw_minimize(x, y, card);
        break;

    // Draining Song
    case 78:
        draw_draining_song(x, y, card);
        break;

    // Void Zone
    case 79:
        draw_void_zone(x, y, card);
        break;

    // Realm of Oblivion
    case 80:
        draw_oblivion_eye(x, y, card);
        break;

    // Nullify
    case 81:
        draw_broken_rune(x, y, card);
        break;

    // Counter
    case 82:
        draw_counter_sign(x, y, card);
        break;

    // Swamp
    case 83:
        draw_swamp(x, y, card);
        break;

    // Dragon's Den
    case 84:
        draw_dragons_den(x, y, card);
        break;

    // Spirit Haven
    case 85:
        draw_spirit_haven(x, y, card);
        break;

    // Void Staff
    case 86:
        draw_void_staff(x, y, card);
        break;

    // Ballista
    case 87:
        draw_ballista(x, y, card);
        break;

    // Mana Furnace
    case 88:
        draw_mana_furnace(x, y, card);
        break;

    // Fated Meteor
    case 89:
        draw_fated_meteor(x, y, card);
        break;

    case 90:
        draw_soul_collector(x, y, card);
        break;

    case 91:
        draw_guardian_angel(x, y, card);
        break;

    case 92:
        draw_blood_pact(x, y, card);
        break;

    case 93:
        draw_life_shield(x, y, card);
        break;

    case 94:
        draw_minion(x, y, card);
        break;

    // Plague Bearer
    case 95:
        draw_plague_bearer(x, y, card);
        break;

    // Soul Offering
    case 96:
        draw_soul_offering(x, y, card);
        break;

    // Soul Burst
    case 97:
        draw_soul_burst(x, y, card);
        break;

    // Flame Bearer
    case 98:
        draw_flame_bearer(x, y, card);
        break;

    // Zombie
    case 99:
        draw_zombie(x, y, card);
        break;

    // Ancient Treant
    case 100:
        draw_ancient_treant(x, y, card);
        break;

    // Blacksmith
    case 101:
        draw_blacksmith(x, y, card);
        break;

    // Amalgamation
    case 102:
        draw_amalgamation(x, y, card);
        break;

    // Deep Sea Kingdom
    case 110:
        draw_deep_sea_kingdom(x, y, card);
        break;

    // Undertow
    case 111:
        draw_undertow(x, y, card);
        break;

    // Rebirth
    case 112:
        draw_rebirth(x, y, card);
        break;

    // Curse Transfer
    case 113:
        draw_curse_transfer(x, y, card);
        break;

    // Disenchant
    case 114:
        draw_disenchant(x, y, card);
        break;

    // Tidecaller
    case 107:
        draw_tidecaller(x, y, card);
        break;

    // Ancient Hydra
    case 109:
        draw_ancient_hydra(x, y, card);
        break;

    // Elf General
    case 105:
        draw_elf_general(x, y, card);
        break;

    default:
        draw_unknown(x, y, card);
        break;
    }

    /*
        The picture area (20 x 10 cells): in the window, a
        PNG is drawn over it if one exists (platform.h).
    */
    mark_art(x + 1, y + 3, ART_COLUMNS, ART_ROWS, card->image_id, card->name);
}

/*=========================================================
    Layout
=========================================================*/

void draw_all_cards(
    const CardDatabase *db)
{
    int per_row;
    int row;
    int col;
    int i;

    int x;
    int y;

    get_terminal_size();

    per_row = cards_per_row();

    /*
        Current Y position within the visible terminal.
    */

    y = 1;

    for (row = 0;
         row * per_row < db->card_count;
         row++)
    {
        /*
            If this entire row would extend below the
            terminal, naturally scroll the terminal.

            A card occupies through:

                y + CHEIGHT + 1
        */

        if (y + CHEIGHT + 1 > terminal_height)
        {
            int lines =
                (y + CHEIGHT + 1) - terminal_height;

            /*
                Move the cursor to the bottom and print
                newlines. This causes the terminal itself
                to scroll.
            */

            gotoxy(
                1,
                terminal_height);

            for (int j = 0; j < lines; j++)
                putchar('\n');

            /*
                The newly visible area begins at the
                bottom minus the number of lines that
                were scrolled.

                Recalculate the Y coordinate.
            */

            y -= lines;

            if (y < 1)
                y = 1;
        }

        /*
            Draw cards in this row.
        */

        for (col = 0;
             col < per_row;
             col++)
        {
            i = row * per_row + col;

            if (i >= db->card_count)
                break;

            x =
                3 +
                col * (CLENGTH + CARD_SPACING);

            draw_card(
                x,
                y,
                &db->cards[i]);
        }

        /*
            Move to the next row.
        */

        y += CHEIGHT + 3;
    }

    /*
        Leave cursor below the cards.
    */

    if (y > terminal_height)
        y = terminal_height;

    gotoxy(
        1,
        y);

    reset_color();
    show_cursor();
}