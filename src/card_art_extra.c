#include "card_art_extra.h"
#include "access.h"


/*
    Blood Moon (jgs)
*/
void draw_blood_moon(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 8, y + 5, p[4], "_..._");
    draw_line(x + 6, y + 6, p[4], ".");
    draw_line(x + 7, y + 6, p[2], "###");
    draw_line(x + 10, y + 6, p[3], "::::");
    draw_line(x + 14, y + 6, p[4], ".");
    draw_line(x + 5, y + 7, p[3], ":");
    draw_line(x + 6, y + 7, p[2], "###");
    draw_line(x + 9, y + 7, p[3], ":::::::");
    draw_line(x + 5, y + 8, p[3], ":");
    draw_line(x + 6, y + 8, p[2], "###");
    draw_line(x + 9, y + 8, p[3], ":::::::");
    draw_line(x + 5, y + 9, p[4], "`.");
    draw_line(x + 7, y + 9, p[2], "###");
    draw_line(x + 10, y + 9, p[3], ":::::");
    draw_line(x + 15, y + 9, p[4], "'");
    draw_line(x + 7, y + 10, p[4], "`-.");
    draw_line(x + 10, y + 10, p[3], "::");
    draw_line(x + 12, y + 10, p[4], "''");
}


/*
    Fireball
*/
void draw_fireball(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 7, y + 5, p[1], "(");
    draw_line(x + 10, y + 5, p[2], ".");
    draw_line(x + 17, y + 5, p[1], ")");
    draw_line(x + 4, y + 6, p[1], ")           (");
    draw_line(x + 10, y + 7, p[2], ".  '   .");
    draw_line(x + 5, y + 8, p[1], "(");
    draw_line(x + 10, y + 8, p[2], ",");
    draw_line(x + 12, y + 8, p[1], ")");
    draw_line(x + 6, y + 9, p[2], ".'");
    draw_line(x + 9, y + 9, p[1], ") (");
    draw_line(x + 13, y + 9, p[2], ".");
    draw_line(x + 15, y + 9, p[1], ")");
    draw_line(x + 3, y + 10, p[1], ")");
    draw_line(x + 4, y + 10, p[2], ". ,");
    draw_line(x + 8, y + 10, p[1], "(");
    draw_line(x + 10, y + 10, p[2], ".");
    draw_line(x + 14, y + 10, p[1], "(  )");
    draw_line(x + 2, y + 11, p[1], "(");
    draw_line(x + 3, y + 11, p[0], "_");
    draw_line(x + 4, y + 11, p[2], ",");
    draw_line(x + 5, y + 11, p[1], ")");
    draw_line(x + 7, y + 11, p[2], ".");
    draw_line(x + 9, y + 11, p[1], ")");
    draw_line(x + 10, y + 11, p[2], ",");
    draw_line(x + 12, y + 11, p[1], ")");
    draw_line(x + 14, y + 11, p[0], "_");
    draw_line(x + 15, y + 11, p[1], ")");
    draw_line(x + 17, y + 11, p[2], "',");
}


/*
    Sea King's Trident
*/
void draw_trident(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 10, y + 3, p[0], "/\\");
    draw_line(x + 7, y + 4, p[0], "/\\ || /\\");
    draw_line(x + 7, y + 5, p[0], "||_||_||");
    draw_line(x + 7, y + 6, p[0], "\\______/");
    draw_line(x + 8, y + 7, p[0], "._\\/_.");
    draw_line(x + 8, y + 8, p[0], "(");
    draw_line(x + 10, y + 8, p[1], "{}");
    draw_line(x + 13, y + 8, p[0], ")");
    draw_line(x + 8, y + 9, p[0], "|");
    draw_line(x + 10, y + 9, p[1], "{}");
    draw_line(x + 13, y + 9, p[0], "|");
    draw_line(x + 10, y + 10, p[1], "{}");
    draw_line(x + 10, y + 11, p[1], "{}");
}


/*
    Frostbite (jgs)
*/
void draw_frostbite(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 7, y + 5, p[1], "'.");
    draw_line(x + 9, y + 5, p[0], "|  |");
    draw_line(x + 13, y + 5, p[1], ".'");
    draw_line(x + 5, y + 6, p[1], ". ~~");
    draw_line(x + 9, y + 6, p[0], "\\  /");
    draw_line(x + 13, y + 6, p[1], "~~ .");
    draw_line(x + 5, y + 7, p[0], "_\\_");
    draw_line(x + 8, y + 7, p[1], ".");
    draw_line(x + 9, y + 7, p[0], "_\\/_");
    draw_line(x + 13, y + 7, p[1], ".");
    draw_line(x + 14, y + 7, p[0], "_/_");
    draw_line(x + 6, y + 8, p[0], "/");
    draw_line(x + 8, y + 8, p[1], "'");
    draw_line(x + 10, y + 8, p[0], "/\\");
    draw_line(x + 13, y + 8, p[1], "'");
    draw_line(x + 15, y + 8, p[0], "\\");
    draw_line(x + 5, y + 9, p[1], "'");
    draw_line(x + 7, y + 9, p[0], "__/  \\__");
    draw_line(x + 16, y + 9, p[1], "'");
    draw_line(x + 7, y + 10, p[1], ".'");
    draw_line(x + 9, y + 10, p[0], "|  |");
    draw_line(x + 13, y + 10, p[1], "'.");
}


/*
    Shoal Fish (jgs)
*/
void draw_shoal_fish(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 11, y + 4, p[0], "\\");
    draw_line(x + 11, y + 5, p[0], "}\\");
    draw_line(x + 5, y + 6, p[0], "`\\  .'  \\");
    draw_line(x + 6, y + 7, p[0], "}\\/ ~~");
    draw_line(x + 13, y + 7, p[1], "o");
    draw_line(x + 14, y + 7, p[0], "\\");
    draw_line(x + 6, y + 8, p[0], "}/\\  )) _}");
    draw_line(x + 5, y + 9, p[0], ",/ /`.  /`");
    draw_line(x + 11, y + 10, p[0], "}/");
    draw_line(x + 11, y + 11, p[0], "/");
}


/*
    Dragon Egg / Leviathan Egg (hjw), with cracks in p[1]
*/
void draw_egg(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 8, y + 7, p[0], ",'\"`.");
    draw_line(x + 7, y + 8, p[0], "/");
    draw_line(x + 10, y + 8, p[1], ",");
    draw_line(x + 13, y + 8, p[0], "\\");
    draw_line(x + 6, y + 9, p[0], ":");
    draw_line(x + 9, y + 9, p[1], "/\\");
    draw_line(x + 14, y + 9, p[0], ":");
    draw_line(x + 6, y + 10, p[0], ":");
    draw_line(x + 11, y + 10, p[1], "/");
    draw_line(x + 14, y + 10, p[0], ":");
    draw_line(x + 7, y + 11, p[0], "`.___,'");
}


/*
    Antidote / Purify: the liquid (#) is p[0], the glass p[1]
*/
void draw_vial(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 9, y + 7, p[1], "-=-");
    draw_line(x + 9, y + 8, p[1], "|");
    draw_line(x + 10, y + 8, p[0], "#");
    draw_line(x + 11, y + 8, p[1], "|");
    draw_line(x + 9, y + 9, p[1], "|");
    draw_line(x + 10, y + 9, p[0], "#");
    draw_line(x + 11, y + 9, p[1], "|");
    draw_line(x + 9, y + 10, p[1], "|");
    draw_line(x + 10, y + 10, p[0], "#");
    draw_line(x + 11, y + 10, p[1], "|");
    draw_line(x + 9, y + 11, p[1], "'-'");
}


/*
    Underworld Wasteland: stars, mist, sand, weeds, ground
*/
void draw_wasteland(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 9, y + 3, p[2], "*");
    draw_line(x + 6, y + 4, p[3], "'");
    draw_line(x + 17, y + 4, p[2], "*");
    draw_line(x + 2, y + 5, p[2], "*       *");
    draw_line(x + 14, y + 6, p[3], ",");
    draw_line(x + 18, y + 7, p[3], "'");
    draw_line(x + 6, y + 8, p[2], "*");
    draw_line(x + 12, y + 8, p[3], "'");
    draw_line(x + 1, y + 9, p[4], "~~~~~~~~~~~~~~~~~~~~");
    draw_line(x + 5, y + 10, p[6], "..__.");
    draw_line(x + 13, y + 10, p[5], "/");
    draw_line(x + 14, y + 10, p[6], "'  . .");
    draw_line(x + 3, y + 11, p[5], "\\/     \\");
    draw_line(x + 13, y + 11, p[6], "|");
    draw_line(x + 1, y + 12, p[6], ".");
    draw_line(x + 6, y + 12, p[5], "/");
    draw_line(x + 10, y + 12, p[6], ".");
    draw_line(x + 17, y + 12, p[5], "\\/");
}


/*
    Scorched Lands (jgs), trimmed to fit: sun, sand, cacti
*/
void draw_scorched_lands(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 11, y + 3, p[2], "\\  :  /");
    draw_line(x + 12, y + 4, p[2], "' _ '");
    draw_line(x + 8, y + 5, p[2], "-= (");
    draw_line(x + 13, y + 5, p[1], "(_)");
    draw_line(x + 17, y + 5, p[2], ") =-");
    draw_line(x + 7, y + 6, p[3], ".-.");
    draw_line(x + 11, y + 6, p[2], "/  :  \\");
    draw_line(x + 7, y + 7, p[3], "|.|");
    draw_line(x + 11, y + 7, p[2], "_  .");
    draw_line(x + 4, y + 8, p[3], ".-.|`|( \\");
    draw_line(x + 4, y + 9, p[3], "|.||'|/`)");
    draw_line(x + 5, y + 10, p[3], "\\_`'./'");
    draw_line(x + 7, y + 11, p[3], "|.|");
    draw_line(x + 1, y + 12, p[1], "~~~~~~");
    draw_line(x + 7, y + 12, p[3], "|`|");
    draw_line(x + 10, y + 12, p[1], "~~~~~~~~~~~");
}


/*
    Azroth (jgs), one column narrower: demon, brazier, eyes
*/
void draw_azroth(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 2, y + 3, p[1], ",    ,");
    draw_line(x + 11, y + 3, p[0], "/\\   /\\");
    draw_line(x + 1, y + 4, p[1], "/( /\\ )\\");
    draw_line(x + 10, y + 4, p[0], "_\\ \\_/ /_");
    draw_line(x + 1, y + 5, p[1], "|\\_||_/|");
    draw_line(x + 9, y + 5, p[0], "< \\_   _/ >");
    draw_line(x + 1, y + 6, p[1], "\\______/");
    draw_line(x + 10, y + 6, p[0], "\\|");
    draw_line(x + 12, y + 6, p[2], "0   0");
    draw_line(x + 17, y + 6, p[0], "|/");
    draw_line(x + 3, y + 7, p[1], "_\\/_");
    draw_line(x + 9, y + 7, p[0], "_(_  ^  _)_");
    draw_line(x + 2, y + 8, p[1], "( () )");
    draw_line(x + 8, y + 8, p[0], "/`\\|V\"\"\"V|/`\\");
    draw_line(x + 4, y + 9, p[1], "{}");
    draw_line(x + 8, y + 9, p[0], "\\  \\_____/  /");
    draw_line(x + 4, y + 10, p[1], "()");
    draw_line(x + 8, y + 10, p[0], "/\\   )=(   /\\");
    draw_line(x + 4, y + 11, p[1], "{}");
    draw_line(x + 6, y + 11, p[0], "/  \\_/\\=/\\_/  \\");
}



/*
    Mermaid (jgs), cropped: her (0), hair (1), tail (2), rock (3), waves (4)
*/
void draw_mermaid(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 8, y + 3, p[1], ".--.");
    draw_line(x + 7, y + 4, p[1], "{=.  `}");
    draw_line(x + 7, y + 5, p[1], "{");
    draw_line(x + 8, y + 5, p[0], "\\_");
    draw_line(x + 10, y + 5, p[1], "{   }");
    draw_line(x + 6, y + 6, p[1], "{");
    draw_line(x + 9, y + 6, p[0], ")\\_");
    draw_line(x + 14, y + 6, p[1], "}");
    draw_line(x + 6, y + 7, p[1], "{");
    draw_line(x + 8, y + 7, p[0], "(( \\\\");
    draw_line(x + 15, y + 7, p[1], "}");
    draw_line(x + 5, y + 8, p[1], "{");
    draw_line(x + 7, y + 8, p[0], "//)");
    draw_line(x + 10, y + 8, p[2], "_");
    draw_line(x + 11, y + 8, p[0], "(\\\\");
    draw_line(x + 15, y + 8, p[1], "}");
    draw_line(x + 4, y + 9, p[3], ".=");
    draw_line(x + 6, y + 9, p[0], "//");
    draw_line(x + 8, y + 9, p[2], "/   \\");
    draw_line(x + 13, y + 9, p[0], "/");
    draw_line(x + 14, y + 9, p[3], "=~=,");
    draw_line(x + 2, y + 10, p[3], "/` -`");
    draw_line(x + 7, y + 10, p[2], "/   /'");
    draw_line(x + 18, y + 10, p[3], "`\\-");
    draw_line(x + 1, y + 11, p[3], "/");
    draw_line(x + 6, y + 11, p[2], "/  /`");
    draw_line(x + 20, y + 11, p[3], "\\");
    draw_line(x + 1, y + 12, p[4], "~- ~");
    draw_line(x + 5, y + 12, p[2], "| (`");
    draw_line(x + 10, y + 12, p[4], "-_ ~ -~ -`-");
}


/*
    Remora (jgs), without its tail, with bubbles: body (0), eye (1), bubbles (2)
*/
void draw_remora(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 13, y + 3, p[2], "o     .");
    draw_line(x + 6, y + 4, p[2], ".         °");
    draw_line(x + 3, y + 5, p[2], "°      o         o");
    draw_line(x + 16, y + 6, p[2], ".");
    draw_line(x + 3, y + 7, p[0], ")_`'._");
    draw_line(x + 18, y + 7, p[2], "o");
    draw_line(x + 1, y + 8, p[0], "``      ``'--._");
    draw_line(x + 16, y + 9, p[0], "`'-.");
    draw_line(x + 11, y + 10, p[0], "((");
    draw_line(x + 16, y + 10, p[1], "o");
    draw_line(x + 20, y + 10, p[0], ")");
    draw_line(x + 1, y + 11, p[0], "'--....(`- ,__..--'");
    draw_line(x + 9, y + 12, p[0], "'-'`");
}

