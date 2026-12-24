#include "card_art_extra.h"
#include <string.h>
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

    draw_line(x + 7, y + 6, p[1], "(");
    draw_line(x + 10, y + 6, p[2], ".");
    draw_line(x + 17, y + 6, p[1], ")");
    draw_line(x + 4, y + 7, p[1], ")           (");
    draw_line(x + 10, y + 8, p[2], ".  '   .");
    draw_line(x + 5, y + 9, p[1], "(");
    draw_line(x + 10, y + 9, p[2], ",");
    draw_line(x + 12, y + 9, p[1], ")");
    draw_line(x + 6, y + 10, p[2], ".'");
    draw_line(x + 9, y + 10, p[1], ") (");
    draw_line(x + 13, y + 10, p[2], ".");
    draw_line(x + 15, y + 10, p[1], ")");
    draw_line(x + 3, y + 11, p[1], ")");
    draw_line(x + 4, y + 11, p[2], ". ,");
    draw_line(x + 8, y + 11, p[1], "(");
    draw_line(x + 10, y + 11, p[2], ".");
    draw_line(x + 14, y + 11, p[1], "(  )");
    draw_line(x + 2, y + 12, p[1], "(");
    draw_line(x + 3, y + 12, p[0], "_");
    draw_line(x + 4, y + 12, p[2], ",");
    draw_line(x + 5, y + 12, p[1], ")");
    draw_line(x + 7, y + 12, p[2], ".");
    draw_line(x + 9, y + 12, p[1], ")");
    draw_line(x + 10, y + 12, p[2], ",");
    draw_line(x + 12, y + 12, p[1], ")");
    draw_line(x + 14, y + 12, p[0], "_");
    draw_line(x + 15, y + 12, p[1], ")");
    draw_line(x + 17, y + 12, p[2], "',");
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
    Azroth (jgs), one column narrower: demon (0), trident shaft (1), eyes (2),
    blades and teeth (3), shoulders (4), horn tips (5)
*/
void draw_azroth(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 2, y + 4, p[3], ",    ,");
    draw_line(x + 11, y + 4, p[5], "/\\   /\\");
    draw_line(x + 1, y + 5, p[3], "/( /\\ )\\");
    draw_line(x + 10, y + 5, p[0], "_\\ \\_/ /_");
    draw_line(x + 1, y + 6, p[3], "|\\_||_/|");
    draw_line(x + 9, y + 6, p[5], "<");
    draw_line(x + 11, y + 6, p[0], "\\_   _/");
    draw_line(x + 19, y + 6, p[5], ">");
    draw_line(x + 1, y + 7, p[3], "\\______/");
    draw_line(x + 10, y + 7, p[0], "\\|");
    draw_line(x + 12, y + 7, p[2], "0   0");
    draw_line(x + 17, y + 7, p[0], "|/");
    draw_line(x + 3, y + 8, p[1], "_\\/_");
    draw_line(x + 9, y + 8, p[0], "_(_  ^  _)_");
    draw_line(x + 2, y + 9, p[1], "( () )");
    draw_line(x + 8, y + 9, p[4], "/`\\");
    draw_line(x + 11, y + 9, p[0], "|");
    draw_line(x + 12, y + 9, p[3], "V\"\"\"V");
    draw_line(x + 17, y + 9, p[0], "|");
    draw_line(x + 18, y + 9, p[4], "/`\\");
    draw_line(x + 4, y + 10, p[1], "{}");
    draw_line(x + 8, y + 10, p[4], "\\");
    draw_line(x + 11, y + 10, p[0], "\\_____/");
    draw_line(x + 20, y + 10, p[4], "/");
    draw_line(x + 4, y + 11, p[1], "()");
    draw_line(x + 8, y + 11, p[4], "/\\");
    draw_line(x + 13, y + 11, p[0], ")=(");
    draw_line(x + 19, y + 11, p[4], "/\\");
    draw_line(x + 4, y + 12, p[1], "{}");
    draw_line(x + 6, y + 12, p[4], "/  \\_/");
    draw_line(x + 12, y + 12, p[0], "\\=/");
    draw_line(x + 15, y + 12, p[4], "\\_/  \\");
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



/*
    Scare (jgs gargoyle), trimmed to fit: stone (0), eyes (1), fangs (2)
*/
void draw_gargoyle(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 1, y + 3, p[0], "/ \\             / \\");
    draw_line(x + 1, y + 4, p[0], "/\\ \\    _,_    / /\\");
    draw_line(x + 1, y + 5, p[0], "| \\ |.-\"   \"-.| / |");
    draw_line(x + 1, y + 6, p[0], "|  / -.\\\\ //.- \\  |");
    draw_line(x + 1, y + 7, p[0], "\\_ |  /");
    draw_line(x + 8, y + 7, p[1], "o");
    draw_line(x + 9, y + 7, p[0], "`^'");
    draw_line(x + 12, y + 7, p[1], "o");
    draw_line(x + 13, y + 7, p[0], "\\  | _/");
    draw_line(x + 1, y + 8, p[0], "`--|  `\"/ \\\"`  |--`");
    draw_line(x + 4, y + 9, p[0], "; |\\__\"__/| ;");
    draw_line(x + 5, y + 10, p[0], "\\\\");
    draw_line(x + 8, y + 10, p[2], "\\/^\\/");
    draw_line(x + 14, y + 10, p[0], "//");
    draw_line(x + 7, y + 11, p[0], "\\\\-.-//");
    draw_line(x + 8, y + 12, p[0], "\\`\"`/");
}


/*
    Necromance (the author's pick): mantle (0), skull (1), eye (2)
*/
void draw_reaper(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 10, y + 3, p[0], ".'` `'.");
    draw_line(x + 9, y + 4, p[0], "/");
    draw_line(x + 12, y + 4, p[1], ".\"\"\".");
    draw_line(x + 17, y + 4, p[0], "\\");
    draw_line(x + 8, y + 5, p[0], "/");
    draw_line(x + 11, y + 5, p[1], "/_  _`\\");
    draw_line(x + 18, y + 5, p[0], "\\");
    draw_line(x + 8, y + 6, p[0], "| |");
    draw_line(x + 11, y + 6, p[1], "(_)(");
    draw_line(x + 15, y + 6, p[2], "#");
    draw_line(x + 16, y + 6, p[1], ")|");
    draw_line(x + 18, y + 6, p[0], "|");
    draw_line(x + 8, y + 7, p[0], "| |");
    draw_line(x + 13, y + 7, p[1], "/\\  )");
    draw_line(x + 18, y + 7, p[0], "|");
    draw_line(x + 8, y + 8, p[0], "| |");
    draw_line(x + 11, y + 8, p[1], "L====J");
    draw_line(x + 18, y + 8, p[0], "|");
    draw_line(x + 7, y + 9, p[0], "/  /");
    draw_line(x + 11, y + 9, p[1], "'-..-'");
    draw_line(x + 18, y + 9, p[0], "/");
    draw_line(x + 6, y + 10, p[0], "/   |");
    draw_line(x + 13, y + 10, p[1], "::");
    draw_line(x + 16, y + 10, p[0], "| |");
    draw_line(x + 5, y + 11, p[0], "/|   `");
    draw_line(x + 11, y + 11, p[1], "\\-::.");
    draw_line(x + 16, y + 11, p[0], "| |");
    draw_line(x + 3, y + 12, p[0], "/` `|   /    | |");
}


/*
    Necromancer's Scythe (the author's pick, shortened): blade (0), shaft (1), collars (2)
*/
void draw_scythe(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 1, y + 3, p[0], ".\"\"--.._");
    draw_line(x + 1, y + 4, p[2], "[]");
    draw_line(x + 9, y + 4, p[0], "`'--.._");
    draw_line(x + 1, y + 5, p[1], "||");
    draw_line(x + 3, y + 5, p[0], "__          `'-,");
    draw_line(x + 1, y + 6, p[1], "||");
    draw_line(x + 3, y + 6, p[0], "_ ```'--..      \\");
    draw_line(x + 1, y + 7, p[1], "||");
    draw_line(x + 13, y + 7, p[0], "``--._ |");
    draw_line(x + 1, y + 8, p[1], "||");
    draw_line(x + 18, y + 8, p[0], "`\\/");
    draw_line(x + 1, y + 9, p[1], "||");
    draw_line(x + 1, y + 10, p[1], "||");
    draw_line(x + 1, y + 11, p[1], "||");
    draw_line(x + 1, y + 12, p[2], "[]");
}


/*
    Deep Sea Rock (the author's shape, detailed): rock (1), seaweed (2),
    texture and barnacles (3), bubbles (4), sand (5)
*/
void draw_sea_rock(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 4, y + 3, p[4], "o      .     °");
    draw_line(x + 2, y + 4, p[4], ".     °      o");
    draw_line(x + 7, y + 5, p[1], "________");
    draw_line(x + 5, y + 6, p[1], "_/");
    draw_line(x + 8, y + 6, p[3], ".    '");
    draw_line(x + 15, y + 6, p[1], "\\_");
    draw_line(x + 2, y + 7, p[2], ")");
    draw_line(x + 4, y + 7, p[1], "/");
    draw_line(x + 6, y + 7, p[3], "'");
    draw_line(x + 10, y + 7, p[1], "__");
    draw_line(x + 14, y + 7, p[3], ".");
    draw_line(x + 17, y + 7, p[1], "\\");
    draw_line(x + 19, y + 7, p[2], "(");
    draw_line(x + 1, y + 8, p[2], "(");
    draw_line(x + 4, y + 8, p[1], "|");
    draw_line(x + 6, y + 8, p[3], ".");
    draw_line(x + 9, y + 8, p[1], "/  \\");
    draw_line(x + 14, y + 8, p[3], "o");
    draw_line(x + 17, y + 8, p[1], "|");
    draw_line(x + 20, y + 8, p[2], ")");
    draw_line(x + 2, y + 9, p[2], ")");
    draw_line(x + 4, y + 9, p[1], "|");
    draw_line(x + 6, y + 9, p[3], ":");
    draw_line(x + 9, y + 9, p[1], "|");
    draw_line(x + 10, y + 9, p[4], "°");
    draw_line(x + 12, y + 9, p[1], "|");
    draw_line(x + 14, y + 9, p[3], ",");
    draw_line(x + 17, y + 9, p[1], "|");
    draw_line(x + 19, y + 9, p[2], "(");
    draw_line(x + 1, y + 10, p[2], "(");
    draw_line(x + 4, y + 10, p[1], "|");
    draw_line(x + 7, y + 10, p[3], "o");
    draw_line(x + 9, y + 10, p[1], "|  |");
    draw_line(x + 14, y + 10, p[3], ".");
    draw_line(x + 17, y + 10, p[1], "|");
    draw_line(x + 20, y + 10, p[2], ")");
    draw_line(x + 2, y + 11, p[2], ")");
    draw_line(x + 4, y + 11, p[1], "|_.__|  |_.__|");
    draw_line(x + 19, y + 11, p[2], "(");
    draw_line(x + 1, y + 12, p[5], ".,~'.,~.,'~.,~`.,~'.");
}


/*
    Brainstorm (jgs): bulb (0), filament (1), base (2)
*/
void draw_bulb(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 10, y + 3, p[0], "__");
    draw_line(x + 7, y + 4, p[0], ".\"`  `\".");
    draw_line(x + 6, y + 5, p[0], "/");
    draw_line(x + 10, y + 5, p[1], "/\\");
    draw_line(x + 15, y + 5, p[0], "\\");
    draw_line(x + 5, y + 6, p[0], "|");
    draw_line(x + 10, y + 6, p[1], "\\/");
    draw_line(x + 16, y + 6, p[0], "|");
    draw_line(x + 6, y + 7, p[0], "\\");
    draw_line(x + 10, y + 7, p[1], "()");
    draw_line(x + 15, y + 7, p[0], "/");
    draw_line(x + 7, y + 8, p[0], "'.____.'");
    draw_line(x + 8, y + 9, p[2], "{_.=\"}");
    draw_line(x + 8, y + 10, p[2], "{_.=\"}");
    draw_line(x + 8, y + 11, p[2], "`-..-`");
}


/*
    Thought Reaper: the Necromance reaper, eye in the other socket, cracked;
    mantle (0), skull (1), eye (2), particles (3, 4)
*/
void draw_thought_reaper(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 3, y + 3, p[3], ".   °");
    draw_line(x + 10, y + 3, p[0], ".'` `'.");
    draw_line(x + 18, y + 3, p[4], "*");
    draw_line(x + 5, y + 4, p[4], "°");
    draw_line(x + 9, y + 4, p[0], "/");
    draw_line(x + 12, y + 4, p[1], ".\"/\".");
    draw_line(x + 17, y + 4, p[0], "\\");
    draw_line(x + 19, y + 4, p[3], ".");
    draw_line(x + 2, y + 5, p[3], "*");
    draw_line(x + 8, y + 5, p[0], "/");
    draw_line(x + 11, y + 5, p[1], "/_\\ _`\\");
    draw_line(x + 18, y + 5, p[0], "\\");
    draw_line(x + 4, y + 6, p[3], "'");
    draw_line(x + 8, y + 6, p[0], "| |");
    draw_line(x + 11, y + 6, p[1], "(");
    draw_line(x + 12, y + 6, p[2], "#");
    draw_line(x + 13, y + 6, p[1], ")(_)|");
    draw_line(x + 18, y + 6, p[0], "|");
    draw_line(x + 20, y + 6, p[4], ".");
    draw_line(x + 3, y + 7, p[4], ".");
    draw_line(x + 8, y + 7, p[0], "| |");
    draw_line(x + 13, y + 7, p[1], "/\\ ,)");
    draw_line(x + 18, y + 7, p[0], "|");
    draw_line(x + 8, y + 8, p[0], "| |");
    draw_line(x + 11, y + 8, p[1], "L====J");
    draw_line(x + 18, y + 8, p[0], "|");
    draw_line(x + 19, y + 8, p[3], "°");
    draw_line(x + 1, y + 9, p[4], "*");
    draw_line(x + 7, y + 9, p[0], "/  /");
    draw_line(x + 11, y + 9, p[1], "'-..-'");
    draw_line(x + 18, y + 9, p[0], "/");
    draw_line(x + 6, y + 10, p[0], "/   |");
    draw_line(x + 13, y + 10, p[1], "::");
    draw_line(x + 16, y + 10, p[0], "| |");
    draw_line(x + 20, y + 10, p[3], ".");
    draw_line(x + 5, y + 11, p[0], "/|   `");
    draw_line(x + 11, y + 11, p[1], "\\-::.");
    draw_line(x + 16, y + 11, p[0], "| |");
    draw_line(x + 3, y + 12, p[0], "/` `|   /    | |");
}


/*
    Orym, the Keen Eye (SSt, asciiart.website/art/6672), cropped:
    hair (0), skin (1), headband (2), its gem (3), eyes (4)
*/
void draw_orym(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 7, y + 3, p[0], "..-.--..");
    draw_line(x + 5, y + 4, p[0], ",','.-`.-.`.");
    draw_line(x + 4, y + 5, p[0], ":.',;'     `.\\.");
    draw_line(x + 4, y + 6, p[0], "||");
    draw_line(x + 6, y + 6, p[2], "//----");
    draw_line(x + 12, y + 6, p[3], ",-.");
    draw_line(x + 15, y + 6, p[2], "--\\");
    draw_line(x + 18, y + 6, p[0], "|");
    draw_line(x + 2, y + 7, p[5], "\\`");
    draw_line(x + 4, y + 7, p[0], ":|");
    draw_line(x + 6, y + 7, p[2], "/-----");
    draw_line(x + 12, y + 7, p[3], "`-'");
    draw_line(x + 15, y + 7, p[2], "--");
    draw_line(x + 17, y + 7, p[0], "||");
    draw_line(x + 19, y + 7, p[5], "'/");
    draw_line(x + 3, y + 8, p[5], "\\\\");
    draw_line(x + 5, y + 8, p[0], "|:");
    draw_line(x + 9, y + 8, p[4], "<a>  <a>");
    draw_line(x + 17, y + 8, p[0], "|:");
    draw_line(x + 19, y + 8, p[5], "'");
    draw_line(x + 4, y + 9, p[0], "`||");
    draw_line(x + 13, y + 9, p[1], "\\");
    draw_line(x + 17, y + 9, p[0], "|!");
    draw_line(x + 4, y + 10, p[0], "!||");
    draw_line(x + 7, y + 10, p[1], ":.   --  /");
    draw_line(x + 17, y + 10, p[0], "|!");
    draw_line(x + 3, y + 11, p[0], "/||!||");
    draw_line(x + 9, y + 11, p[1], ":.___.");
    draw_line(x + 15, y + 11, p[0], "|!||\\");
    draw_line(x + 2, y + 12, p[0], "/|!|||!");
    draw_line(x + 9, y + 12, p[1], "|    |");
    draw_line(x + 15, y + 12, p[0], "!||!\\\\");
}


/*
    Slime
*/
void draw_slime(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 8, y + 6, p[0], "_.---._");
    draw_line(x + 6, y + 7, p[0], ".-'");
    draw_line(x + 9, y + 7, p[2], "'");
    draw_line(x + 11, y + 7, p[1], ".");
    draw_line(x + 14, y + 7, p[1], ":");
    draw_line(x + 15, y + 7, p[0], "`-.");
    draw_line(x + 4, y + 8, p[0], "/");
    draw_line(x + 6, y + 8, p[1], ".");
    draw_line(x + 9, y + 8, p[3], "@");
    draw_line(x + 13, y + 8, p[3], "@");
    draw_line(x + 16, y + 8, p[1], ".");
    draw_line(x + 18, y + 8, p[0], "\\");
    draw_line(x + 3, y + 9, p[0], "/");
    draw_line(x + 5, y + 9, p[1], ":");
    draw_line(x + 8, y + 9, p[1], ".");
    draw_line(x + 11, y + 9, p[3], "w");
    draw_line(x + 14, y + 9, p[1], ":");
    draw_line(x + 17, y + 9, p[1], ".");
    draw_line(x + 19, y + 9, p[0], "\\");
    draw_line(x + 2, y + 10, p[0], "|");
    draw_line(x + 4, y + 10, p[1], ".");
    draw_line(x + 7, y + 10, p[1], ":");
    draw_line(x + 10, y + 10, p[1], ".");
    draw_line(x + 13, y + 10, p[1], ".");
    draw_line(x + 16, y + 10, p[1], ":");
    draw_line(x + 20, y + 10, p[0], "|");
    draw_line(x + 3, y + 11, p[0], "\\");
    draw_line(x + 4, y + 11, p[1], "_.,");
    draw_line(x + 7, y + 11, p[0], "_.--._");
    draw_line(x + 13, y + 11, p[1], ".,");
    draw_line(x + 15, y + 11, p[0], "_._./");
    draw_line(x + 6, y + 12, p[0], "\\v/");
    draw_line(x + 13, y + 12, p[0], "U");
}

/*
    Tidal Wave
*/
void draw_tidal_wave(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 10, y + 3, p[0], ".-~~~-.");
    draw_line(x + 18, y + 3, p[1], ".");
    draw_line(x + 20, y + 3, p[1], "'");
    draw_line(x + 7, y + 4, p[0], ".-'");
    draw_line(x + 12, y + 4, p[1], ".");
    draw_line(x + 17, y + 4, p[0], "`.");
    draw_line(x + 19, y + 4, p[1], "'");
    draw_line(x + 5, y + 5, p[0], ".'");
    draw_line(x + 9, y + 5, p[1], "~");
    draw_line(x + 12, y + 5, p[0], "_.-.");
    draw_line(x + 19, y + 5, p[0], "\\");
    draw_line(x + 4, y + 6, p[0], "/");
    draw_line(x + 7, y + 6, p[1], "~");
    draw_line(x + 10, y + 6, p[0], ".'");
    draw_line(x + 16, y + 6, p[0], "`.");
    draw_line(x + 20, y + 6, p[0], ")");
    draw_line(x + 3, y + 7, p[0], "/");
    draw_line(x + 10, y + 7, p[0], "/");
    draw_line(x + 18, y + 7, p[0], "(");
    draw_line(x + 20, y + 7, p[0], "/");
    draw_line(x + 2, y + 8, p[0], "/");
    draw_line(x + 5, y + 8, p[1], "~");
    draw_line(x + 9, y + 8, p[0], "|");
    draw_line(x + 19, y + 8, p[0], "'");
    draw_line(x + 1, y + 9, p[0], "/");
    draw_line(x + 9, y + 9, p[0], "|");
    draw_line(x + 17, y + 9, p[1], "'");
    draw_line(x + 19, y + 9, p[1], ",");
    draw_line(x + 4, y + 10, p[1], "~");
    draw_line(x + 9, y + 10, p[0], "|");
    draw_line(x + 16, y + 10, p[1], ".");
    draw_line(x + 20, y + 10, p[1], ".");
    draw_line(x + 1, y + 11, p[0], "~~~~~~~~~~~~~~~~~~~~");
    draw_line(x + 1, y + 12, p[0], "~");
    draw_line(x + 3, y + 12, p[0], "~~");
    draw_line(x + 6, y + 12, p[0], "~");
    draw_line(x + 8, y + 12, p[0], "~~~");
    draw_line(x + 12, y + 12, p[0], "~~");
    draw_line(x + 15, y + 12, p[0], "~");
    draw_line(x + 17, y + 12, p[0], "~~");
    draw_line(x + 20, y + 12, p[0], "~");
}

/*
    Minimize
*/
void draw_minimize(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 11, y + 3, p[0], "|");
    draw_line(x + 11, y + 4, p[0], "|");
    draw_line(x + 11, y + 5, p[0], "V");
    draw_line(x + 4, y + 7, p[0], "---->");
    draw_line(x + 11, y + 7, p[1], "o");
    draw_line(x + 14, y + 7, p[0], "<----");
    draw_line(x + 10, y + 8, p[1], "/|\\");
    draw_line(x + 10, y + 9, p[1], "/");
    draw_line(x + 12, y + 9, p[1], "\\");
    draw_line(x + 11, y + 11, p[0], "^");
    draw_line(x + 11, y + 12, p[0], "|");
}

/*
    Draining Song
*/
void draw_draining_song(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 11, y + 3, p[0], "______");
    draw_line(x + 10, y + 4, p[0], "|______|");
    draw_line(x + 10, y + 5, p[0], "|");
    draw_line(x + 17, y + 5, p[0], "|");
    draw_line(x + 10, y + 6, p[0], "|");
    draw_line(x + 17, y + 6, p[0], "|");
    draw_line(x + 7, y + 7, p[0], "___|");
    draw_line(x + 14, y + 7, p[0], "___|");
    draw_line(x + 6, y + 8, p[0], "(___)");
    draw_line(x + 13, y + 8, p[0], "(___)");
    draw_line(x + 8, y + 9, p[0], "'");
    draw_line(x + 15, y + 9, p[0], ":");
    draw_line(x + 5, y + 10, p[0], ".");
    draw_line(x + 8, y + 10, p[0], ":");
    draw_line(x + 12, y + 10, p[0], "'");
    draw_line(x + 15, y + 10, p[0], ".");
    draw_line(x + 18, y + 10, p[0], "'");
    draw_line(x + 8, y + 11, p[0], ".");
    draw_line(x + 12, y + 11, p[0], ":");
    draw_line(x + 19, y + 11, p[0], ",");
    draw_line(x + 6, y + 12, p[0], "'");
    draw_line(x + 10, y + 12, p[0], ".");
    draw_line(x + 15, y + 12, p[0], "'");
}

/*
    Void Zone
*/
void draw_void_zone(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 4, y + 3, p[0], "__.--~~~~~--.__");
    draw_line(x + 2, y + 4, p[3], ".");
    draw_line(x + 13, y + 4, p[3], "'");
    draw_line(x + 19, y + 4, p[0], "`\\");
    draw_line(x + 4, y + 5, p[1], "_.--~~~~--._");
    draw_line(x + 20, y + 5, p[0], "|");
    draw_line(x + 2, y + 6, p[0], "/'");
    draw_line(x + 7, y + 6, p[2], "_.-~~-._");
    draw_line(x + 16, y + 6, p[1], "`\\");
    draw_line(x + 20, y + 6, p[0], "|");
    draw_line(x + 1, y + 7, p[0], "|");
    draw_line(x + 5, y + 7, p[1], "/'");
    draw_line(x + 11, y + 7, p[3], "@");
    draw_line(x + 15, y + 7, p[2], "\\");
    draw_line(x + 18, y + 7, p[1], "|");
    draw_line(x + 20, y + 7, p[0], "|");
    draw_line(x + 1, y + 8, p[0], "|");
    draw_line(x + 4, y + 8, p[1], "|");
    draw_line(x + 8, y + 8, p[2], "`-.___.'");
    draw_line(x + 18, y + 8, p[1], "|");
    draw_line(x + 20, y + 8, p[0], "|");
    draw_line(x + 1, y + 9, p[0], "|");
    draw_line(x + 4, y + 9, p[1], "\\");
    draw_line(x + 17, y + 9, p[1], "/");
    draw_line(x + 20, y + 9, p[0], "|");
    draw_line(x + 1, y + 10, p[0], "|");
    draw_line(x + 5, y + 10, p[1], "`-.______.-'");
    draw_line(x + 19, y + 10, p[0], "/");
    draw_line(x + 2, y + 11, p[0], "\\");
    draw_line(x + 10, y + 11, p[3], ".");
    draw_line(x + 16, y + 11, p[0], "_.-'");
    draw_line(x + 3, y + 12, p[0], "`~~---------'");
}

/*
    Realm of Oblivion
*/
void draw_oblivion_eye(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 3, y + 3, p[4], ".");
    draw_line(x + 11, y + 3, p[4], "'");
    draw_line(x + 18, y + 3, p[4], ".");
    draw_line(x + 7, y + 4, p[0], ".");
    draw_line(x + 15, y + 4, p[0], ".");
    draw_line(x + 6, y + 5, p[1], "_.--------._");
    draw_line(x + 3, y + 6, p[0], ".-'");
    draw_line(x + 9, y + 6, p[2], ".----.");
    draw_line(x + 18, y + 6, p[1], "`-.");
    draw_line(x + 2, y + 7, p[0], "<");
    draw_line(x + 6, y + 7, p[2], "(");
    draw_line(x + 8, y + 7, p[2], "(");
    draw_line(x + 11, y + 7, p[3], "(@)");
    draw_line(x + 15, y + 7, p[2], ")");
    draw_line(x + 17, y + 7, p[2], ")");
    draw_line(x + 3, y + 8, p[0], "`-._");
    draw_line(x + 9, y + 8, p[2], "`----'");
    draw_line(x + 17, y + 8, p[1], "_.-'");
    draw_line(x + 7, y + 9, p[0], "`--------'");
    draw_line(x + 4, y + 10, p[4], ".");
    draw_line(x + 10, y + 10, p[4], "'");
    draw_line(x + 15, y + 10, p[4], ".");
    draw_line(x + 20, y + 10, p[4], ".");
    draw_line(x + 2, y + 11, p[0], "'");
    draw_line(x + 7, y + 11, p[0], ".");
    draw_line(x + 13, y + 11, p[0], ".");
    draw_line(x + 18, y + 11, p[0], "'");
}

/*
    Nullify
*/
void draw_broken_rune(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 4, y + 3, p[1], ".");
    draw_line(x + 7, y + 3, p[0], "_.---");
    draw_line(x + 12, y + 3, p[2], "\\");
    draw_line(x + 13, y + 3, p[0], "-._");
    draw_line(x + 19, y + 3, p[1], "'");
    draw_line(x + 6, y + 4, p[0], ".'");
    draw_line(x + 13, y + 4, p[2], "/");
    draw_line(x + 17, y + 4, p[0], "`.");
    draw_line(x + 5, y + 5, p[0], "/");
    draw_line(x + 10, y + 5, p[0], "/\\");
    draw_line(x + 13, y + 5, p[2], "\\");
    draw_line(x + 19, y + 5, p[0], "\\");
    draw_line(x + 4, y + 6, p[0], "|");
    draw_line(x + 9, y + 6, p[0], "/");
    draw_line(x + 12, y + 6, p[0], "\\");
    draw_line(x + 13, y + 6, p[2], "/");
    draw_line(x + 20, y + 6, p[0], "|");
    draw_line(x + 4, y + 7, p[0], "|");
    draw_line(x + 9, y + 7, p[0], "\\");
    draw_line(x + 12, y + 7, p[0], "/");
    draw_line(x + 13, y + 7, p[2], "\\");
    draw_line(x + 20, y + 7, p[0], "|");
    draw_line(x + 4, y + 8, p[0], "|");
    draw_line(x + 10, y + 8, p[0], "><");
    draw_line(x + 13, y + 8, p[2], "/");
    draw_line(x + 20, y + 8, p[0], "|");
    draw_line(x + 5, y + 9, p[0], "\\");
    draw_line(x + 9, y + 9, p[0], "/");
    draw_line(x + 12, y + 9, p[0], "\\");
    draw_line(x + 13, y + 9, p[2], "\\");
    draw_line(x + 19, y + 9, p[0], "/");
    draw_line(x + 6, y + 10, p[0], "`._");
    draw_line(x + 13, y + 10, p[2], "/");
    draw_line(x + 16, y + 10, p[0], "_.'");
    draw_line(x + 4, y + 11, p[1], "'");
    draw_line(x + 8, y + 11, p[0], "`---");
    draw_line(x + 12, y + 11, p[2], "\\");
    draw_line(x + 13, y + 11, p[0], "-'");
    draw_line(x + 17, y + 11, p[1], ".");
    draw_line(x + 11, y + 12, p[1], ".");
    draw_line(x + 14, y + 12, p[1], "'");
}

/*
    Counter
*/
void draw_counter_sign(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 3, y + 4, p[0], "##");
    draw_line(x + 17, y + 4, p[0], "##");
    draw_line(x + 5, y + 5, p[0], "##");
    draw_line(x + 15, y + 5, p[0], "##");
    draw_line(x + 7, y + 6, p[0], "##");
    draw_line(x + 13, y + 6, p[0], "##");
    draw_line(x + 9, y + 7, p[0], "####");
    draw_line(x + 9, y + 8, p[0], "####");
    draw_line(x + 7, y + 9, p[0], "##");
    draw_line(x + 13, y + 9, p[0], "##");
    draw_line(x + 5, y + 10, p[0], "##");
    draw_line(x + 15, y + 10, p[0], "##");
    draw_line(x + 3, y + 11, p[0], "##");
    draw_line(x + 17, y + 11, p[0], "##");
}

/*
    Swamp
*/
void draw_swamp(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 3, y + 3, p[2], "#");
    draw_line(x + 18, y + 3, p[2], "#");
    draw_line(x + 3, y + 4, p[1], "|");
    draw_line(x + 6, y + 4, p[2], "#");
    draw_line(x + 14, y + 4, p[1], "\\");
    draw_line(x + 16, y + 4, p[1], "|/|");
    draw_line(x + 3, y + 5, p[1], "|");
    draw_line(x + 6, y + 5, p[1], "|");
    draw_line(x + 9, y + 5, p[1], "\\|/");
    draw_line(x + 18, y + 5, p[1], "|");
    draw_line(x + 2, y + 6, p[1], "\\|/");
    draw_line(x + 6, y + 6, p[1], "|");
    draw_line(x + 10, y + 6, p[1], "|");
    draw_line(x + 14, y + 6, p[4], "o");
    draw_line(x + 18, y + 6, p[1], "\\|/");
    draw_line(x + 3, y + 7, p[1], "|");
    draw_line(x + 6, y + 7, p[1], "|");
    draw_line(x + 9, y + 7, p[1], "\\|/");
    draw_line(x + 14, y + 7, p[4], ".");
    draw_line(x + 19, y + 7, p[1], "|");
    draw_line(x + 1, y + 8, p[3], "~~~~~~");
    draw_line(x + 7, y + 8, p[1], "_,-~-._");
    draw_line(x + 14, y + 8, p[3], "~~~~~~");
    draw_line(x + 2, y + 9, p[3], "~");
    draw_line(x + 4, y + 9, p[3], "~~");
    draw_line(x + 7, y + 9, p[4], "O");
    draw_line(x + 9, y + 9, p[3], "~~~");
    draw_line(x + 13, y + 9, p[3], "~");
    draw_line(x + 15, y + 9, p[3], "~~");
    draw_line(x + 18, y + 9, p[4], "o");
    draw_line(x + 20, y + 9, p[3], "~");
    draw_line(x + 1, y + 10, p[3], "~~");
    draw_line(x + 4, y + 10, p[3], "~");
    draw_line(x + 6, y + 10, p[3], "~~");
    draw_line(x + 9, y + 10, p[3], "~");
    draw_line(x + 11, y + 10, p[4], "o");
    draw_line(x + 13, y + 10, p[3], "~~~");
    draw_line(x + 17, y + 10, p[3], "~");
    draw_line(x + 19, y + 10, p[3], "~~");
    draw_line(x + 2, y + 11, p[0], "~~~");
    draw_line(x + 6, y + 11, p[0], "~~");
    draw_line(x + 9, y + 11, p[0], "~~");
    draw_line(x + 12, y + 11, p[0], "~");
    draw_line(x + 14, y + 11, p[0], "~~");
    draw_line(x + 17, y + 11, p[0], "~~~");
    draw_line(x + 4, y + 12, p[0], "~");
    draw_line(x + 6, y + 12, p[0], "~~~");
    draw_line(x + 10, y + 12, p[0], "~~");
    draw_line(x + 13, y + 12, p[0], "~");
    draw_line(x + 15, y + 12, p[0], "~~");
}

/*
    Dragon's Den
*/
void draw_dragons_den(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 5, y + 3, p[0], "_.-'^^^^`-._");
    draw_line(x + 3, y + 4, p[1], ".'");
    draw_line(x + 17, y + 4, p[1], "`.");
    draw_line(x + 2, y + 5, p[1], "/");
    draw_line(x + 6, y + 5, p[4], ".------.");
    draw_line(x + 19, y + 5, p[1], "\\");
    draw_line(x + 1, y + 6, p[1], "/");
    draw_line(x + 5, y + 6, p[4], ".'");
    draw_line(x + 15, y + 6, p[4], "`.");
    draw_line(x + 20, y + 6, p[1], "\\");
    draw_line(x + 1, y + 7, p[1], "|");
    draw_line(x + 4, y + 7, p[4], "/");
    draw_line(x + 8, y + 7, p[3], "<>");
    draw_line(x + 12, y + 7, p[3], "<>");
    draw_line(x + 17, y + 7, p[4], "\\");
    draw_line(x + 20, y + 7, p[1], "|");
    draw_line(x + 1, y + 8, p[1], "|");
    draw_line(x + 4, y + 8, p[4], "|");
    draw_line(x + 17, y + 8, p[4], "|");
    draw_line(x + 20, y + 8, p[1], "|");
    draw_line(x + 1, y + 9, p[1], "|");
    draw_line(x + 4, y + 9, p[4], "|");
    draw_line(x + 8, y + 9, p[2], "_.o");
    draw_line(x + 11, y + 9, p[0], "$");
    draw_line(x + 12, y + 9, p[2], "o._");
    draw_line(x + 17, y + 9, p[4], "|");
    draw_line(x + 20, y + 9, p[1], "|");
    draw_line(x + 1, y + 10, p[1], "|__|");
    draw_line(x + 5, y + 10, p[2], "_.-o");
    draw_line(x + 9, y + 10, p[0], "$");
    draw_line(x + 10, y + 10, p[2], "o");
    draw_line(x + 11, y + 10, p[0], "$");
    draw_line(x + 12, y + 10, p[2], "o");
    draw_line(x + 13, y + 10, p[0], "$");
    draw_line(x + 14, y + 10, p[2], "o-.");
    draw_line(x + 17, y + 10, p[1], "|__|");
    draw_line(x + 1, y + 11, p[2], "o");
    draw_line(x + 2, y + 11, p[0], "$");
    draw_line(x + 3, y + 11, p[2], "o");
    draw_line(x + 4, y + 11, p[0], "$");
    draw_line(x + 5, y + 11, p[2], "o");
    draw_line(x + 6, y + 11, p[0], "$");
    draw_line(x + 7, y + 11, p[2], "o");
    draw_line(x + 8, y + 11, p[0], "$");
    draw_line(x + 9, y + 11, p[2], "o");
    draw_line(x + 10, y + 11, p[0], "$");
    draw_line(x + 11, y + 11, p[2], "o");
    draw_line(x + 12, y + 11, p[0], "$");
    draw_line(x + 13, y + 11, p[2], "o");
    draw_line(x + 14, y + 11, p[0], "$");
    draw_line(x + 15, y + 11, p[2], "o");
    draw_line(x + 16, y + 11, p[0], "$");
    draw_line(x + 17, y + 11, p[2], "o");
    draw_line(x + 18, y + 11, p[0], "$");
    draw_line(x + 19, y + 11, p[2], "o");
    draw_line(x + 20, y + 11, p[0], "$");
}

/*
    Spirit Haven
*/
void draw_spirit_haven(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 4, y + 3, p[0], ",");
    draw_line(x + 18, y + 3, p[0], ",");
    draw_line(x + 3, y + 4, p[0], "(_)");
    draw_line(x + 8, y + 4, p[1], ".");
    draw_line(x + 13, y + 4, p[0], ",");
    draw_line(x + 18, y + 4, p[0], "(_)");
    draw_line(x + 4, y + 5, p[0], "~");
    draw_line(x + 11, y + 5, p[0], "(_)");
    draw_line(x + 18, y + 5, p[0], "~");
    draw_line(x + 2, y + 6, p[0], "(_)");
    draw_line(x + 7, y + 6, p[1], "'");
    draw_line(x + 11, y + 6, p[0], "~");
    draw_line(x + 19, y + 6, p[1], ".");
    draw_line(x + 3, y + 7, p[2], "_______________");
    draw_line(x + 3, y + 8, p[2], "`--|-------|--'");
    draw_line(x + 20, y + 8, p[0], ",");
    draw_line(x + 2, y + 9, p[1], ".");
    draw_line(x + 6, y + 9, p[2], "|");
    draw_line(x + 9, y + 9, p[0], "(_)");
    draw_line(x + 14, y + 9, p[2], "|");
    draw_line(x + 18, y + 9, p[0], "(_)");
    draw_line(x + 6, y + 10, p[2], "|");
    draw_line(x + 10, y + 10, p[0], "~");
    draw_line(x + 14, y + 10, p[2], "|");
    draw_line(x + 19, y + 10, p[0], "~");
    draw_line(x + 1, y + 11, p[3], ",.;,.");
    draw_line(x + 6, y + 11, p[2], "|");
    draw_line(x + 7, y + 11, p[3], ",.;,.,.");
    draw_line(x + 14, y + 11, p[2], "|");
    draw_line(x + 15, y + 11, p[3], ",.;,.,");
}

/*
    Void Staff
*/
void draw_void_staff(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 1, y + 3, p[3], "'");
    draw_line(x + 4, y + 3, p[3], ".");
    draw_line(x + 9, y + 3, p[2], ".---.");
    draw_line(x + 18, y + 3, p[3], "'");
    draw_line(x + 20, y + 3, p[3], ".");
    draw_line(x + 3, y + 4, p[3], ".");
    draw_line(x + 6, y + 4, p[0], "\\");
    draw_line(x + 8, y + 4, p[2], "(");
    draw_line(x + 9, y + 4, p[1], "#####");
    draw_line(x + 14, y + 4, p[2], ")");
    draw_line(x + 16, y + 4, p[0], "/");
    draw_line(x + 18, y + 4, p[3], "'");
    draw_line(x + 4, y + 5, p[3], "'");
    draw_line(x + 7, y + 5, p[0], "\\");
    draw_line(x + 9, y + 5, p[2], "`---'");
    draw_line(x + 15, y + 5, p[0], "/");
    draw_line(x + 18, y + 5, p[3], ".");
    draw_line(x + 5, y + 6, p[3], "'");
    draw_line(x + 8, y + 6, p[0], "`.");
    draw_line(x + 10, y + 6, p[4], ")|(");
    draw_line(x + 13, y + 6, p[0], ".'");
    draw_line(x + 16, y + 6, p[3], ".");
    draw_line(x + 7, y + 7, p[3], ".");
    draw_line(x + 10, y + 7, p[4], "/|\\");
    draw_line(x + 14, y + 7, p[3], "'");
    draw_line(x + 5, y + 8, p[3], "'");
    draw_line(x + 11, y + 8, p[0], "|");
    draw_line(x + 15, y + 8, p[3], ".");
    draw_line(x + 8, y + 9, p[3], "'");
    draw_line(x + 11, y + 9, p[0], "|");
    draw_line(x + 11, y + 10, p[0], "|");
    draw_line(x + 13, y + 10, p[3], ".");
    draw_line(x + 7, y + 11, p[3], ".");
    draw_line(x + 11, y + 11, p[0], "|");
    draw_line(x + 11, y + 12, p[0], "|");
    draw_line(x + 14, y + 12, p[3], "'");
}

/*
    Ballista
*/
void draw_ballista(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 13, y + 4, p[1], "_.-.");
    draw_line(x + 11, y + 5, p[2], "/");
    draw_line(x + 16, y + 5, p[1], ")");
    draw_line(x + 9, y + 6, p[2], "/");
    draw_line(x + 16, y + 6, p[1], "|");
    draw_line(x + 1, y + 7, p[2], "<");
    draw_line(x + 2, y + 7, p[1], "==");
    draw_line(x + 4, y + 7, p[0], "[###");
    draw_line(x + 8, y + 7, p[2], "<");
    draw_line(x + 9, y + 7, p[0], "########");
    draw_line(x + 17, y + 7, p[1], "|");
    draw_line(x + 18, y + 7, p[2], "==>");
    draw_line(x + 9, y + 8, p[2], "\\");
    draw_line(x + 16, y + 8, p[1], "|");
    draw_line(x + 11, y + 9, p[2], "\\");
    draw_line(x + 16, y + 9, p[1], ")");
    draw_line(x + 8, y + 10, p[0], "/\\");
    draw_line(x + 13, y + 10, p[1], "`-.-'");
    draw_line(x + 7, y + 11, p[0], "/");
    draw_line(x + 10, y + 11, p[0], "\\");
    draw_line(x + 16, y + 11, p[0], "/\\");
    draw_line(x + 6, y + 12, p[0], "/");
    draw_line(x + 11, y + 12, p[0], "\\");
    draw_line(x + 15, y + 12, p[0], "/");
    draw_line(x + 18, y + 12, p[0], "\\");
}

/*
    Mana Furnace
*/
void draw_mana_furnace(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 14, y + 3, p[3], "||");
    draw_line(x + 17, y + 3, p[1], ".");
    draw_line(x + 5, y + 4, p[3], "_________||_____");
    draw_line(x + 4, y + 5, p[0], "|__|__|__|__|__|_");
    draw_line(x + 4, y + 6, p[0], "|_|");
    draw_line(x + 9, y + 6, p[1], "(");
    draw_line(x + 11, y + 6, p[1], ")");
    draw_line(x + 13, y + 6, p[1], ")");
    draw_line(x + 16, y + 6, p[0], "|_|__");
    draw_line(x + 4, y + 7, p[0], "|__|");
    draw_line(x + 9, y + 7, p[1], "(");
    draw_line(x + 12, y + 7, p[1], ")");
    draw_line(x + 13, y + 7, p[2], ")(");
    draw_line(x + 16, y + 7, p[0], "|__|_");
    draw_line(x + 4, y + 8, p[0], "|_|_");
    draw_line(x + 8, y + 8, p[1], "(");
    draw_line(x + 10, y + 8, p[2], "())");
    draw_line(x + 13, y + 8, p[1], "(");
    draw_line(x + 15, y + 8, p[0], "_|_|__");
    draw_line(x + 4, y + 9, p[0], "|__|");
    draw_line(x + 8, y + 9, p[3], "========");
    draw_line(x + 16, y + 9, p[0], "|__|_");
    draw_line(x + 4, y + 10, p[0], "|_|__|__|__|__|__");
    draw_line(x + 3, y + 11, p[3], "/================\\");
}

/*
    Fated Meteor
*/
void draw_fated_meteor(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 16, y + 4, p[1], ")");
    draw_line(x + 19, y + 4, p[2], ".");
    draw_line(x + 11, y + 5, p[2], ".");
    draw_line(x + 14, y + 5, p[1], "(");
    draw_line(x + 18, y + 5, p[1], ")");
    draw_line(x + 13, y + 6, p[2], "'");
    draw_line(x + 16, y + 6, p[1], ")");
    draw_line(x + 18, y + 6, p[2], ",");
    draw_line(x + 20, y + 6, p[1], "(");
    draw_line(x + 4, y + 7, p[3], "_..._");
    draw_line(x + 10, y + 7, p[1], "(");
    draw_line(x + 13, y + 7, p[2], ".");
    draw_line(x + 15, y + 7, p[1], "(");
    draw_line(x + 18, y + 7, p[2], "'");
    draw_line(x + 2, y + 8, p[3], ".");
    draw_line(x + 3, y + 8, p[0], "#######");
    draw_line(x + 10, y + 8, p[3], ".");
    draw_line(x + 13, y + 8, p[1], ")");
    draw_line(x + 16, y + 8, p[2], ".");
    draw_line(x + 1, y + 9, p[3], ":");
    draw_line(x + 2, y + 9, p[0], "#########");
    draw_line(x + 13, y + 9, p[1], "(");
    draw_line(x + 1, y + 10, p[3], ":");
    draw_line(x + 2, y + 10, p[0], "#########");
    draw_line(x + 11, y + 10, p[3], ":");
    draw_line(x + 13, y + 10, p[1], ")");
    draw_line(x + 2, y + 11, p[3], "`.");
    draw_line(x + 4, y + 11, p[0], "#####");
    draw_line(x + 9, y + 11, p[3], ".'");
    draw_line(x + 13, y + 11, p[2], ",");
    draw_line(x + 4, y + 12, p[3], "`--''");
}

/*
    Guardian Angel - Joan G. Stark's angel, cut at the waist:
    halo and hair p[1], the rest p[0]
*/
void draw_guardian_angel(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 3, y + 3, p[0], ".-. ");
    draw_line(x + 7, y + 3, p[1], "<*****> ");
    draw_line(x + 15, y + 3, p[0], ".-.");
    draw_line(x + 2, y + 4, p[0], "/ _ \\.-----./ _ \\");
    draw_line(x + 1, y + 5, p[0], "| / \\");
    draw_line(x + 6, y + 5, p[1], "((())))))");
    draw_line(x + 15, y + 5, p[0], "/ \\ |");
    draw_line(x + 1, y + 6, p[0], "||: :");
    draw_line(x + 6, y + 6, p[1], "(( ");
    draw_line(x + 9, y + 6, p[0], "^_^ ");
    draw_line(x + 13, y + 6, p[1], "))");
    draw_line(x + 15, y + 6, p[0], ": `||");
    draw_line(x + 1, y + 7, p[0], "|| : ");
    draw_line(x + 6, y + 7, p[1], ")))");
    draw_line(x + 9, y + 7, p[0], "---");
    draw_line(x + 12, y + 7, p[1], "((( ");
    draw_line(x + 16, y + 7, p[0], ": ||");
    draw_line(x + 1, y + 8, p[0], "||  ");
    draw_line(x + 5, y + 8, p[1], "(((  ");
    draw_line(x + 10, y + 8, p[0], "_  ");
    draw_line(x + 13, y + 8, p[1], "))) ");
    draw_line(x + 17, y + 8, p[0], ":||");
    draw_line(x + 1, y + 9, p[0], "||: :/  /|\\  \\:  ||");
    draw_line(x + 1, y + 10, p[0], "||  / ,/\\|/\\, \\ :||");
    draw_line(x + 1, y + 11, p[0], "||: \\___/ \\___/  ||");
    draw_line(x + 1, y + 12, p[0], "|| : ||     || : ||");
}


/*
    Blood Pact - after gnv's pentacle, two columns narrower
*/
void draw_blood_pact(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 8, y + 4, p[0], "______");
    draw_line(x + 4, y + 5, p[0], ".-'`  /\\  `'-.");
    draw_line(x + 2, y + 6, p[0], ".'_____/__\\_____`.");
    draw_line(x + 1, y + 7, p[0], "/ `._  /    \\  _.` \\");
    draw_line(x + 1, y + 8, p[0], "|    `/      \\'    |");
    draw_line(x + 1, y + 9, p[0], "|    / `-..-' \\    |");
    draw_line(x + 1, y + 10, p[0], "\\   /  .-'`-.  \\   /");
    draw_line(x + 2, y + 11, p[0], "`./.-'      `-.\\.'");
    draw_line(x + 4, y + 12, p[0], "`-..______..-'");
}


/*
    Soul Collector - Joan G. Stark's reaper, top half: robes
    p[0], face and hands p[1], scythe handle p[2], blade p[3]
*/
void draw_soul_collector(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 14, y + 3, p[2], ",");
    draw_line(x + 15, y + 3, p[3], "____");
    draw_line(x + 14, y + 4, p[2], "|");
    draw_line(x + 15, y + 4, p[3], "---.\\");
    draw_line(x + 6, y + 5, p[0], "___     ");
    draw_line(x + 14, y + 5, p[2], "|    ");
    draw_line(x + 19, y + 5, p[3], "`");
    draw_line(x + 5, y + 6, p[0], "/ .-\\  ");
    draw_line(x + 12, y + 6, p[1], "./=)");
    draw_line(x + 4, y + 7, p[0], "|  |");
    draw_line(x + 8, y + 7, p[1], "\"");
    draw_line(x + 9, y + 7, p[0], "|_/\\");
    draw_line(x + 13, y + 7, p[1], "/");
    draw_line(x + 14, y + 7, p[2], "|");
    draw_line(x + 4, y + 8, p[0], ";  |");
    draw_line(x + 8, y + 8, p[1], "-");
    draw_line(x + 9, y + 8, p[0], ";| /_");
    draw_line(x + 14, y + 8, p[2], "|");
    draw_line(x + 3, y + 9, p[0], "/ \\_| |/ \\ ");
    draw_line(x + 14, y + 9, p[2], "|");
    draw_line(x + 2, y + 10, p[0], "/      \\/\\( ");
    draw_line(x + 14, y + 10, p[2], "|");
    draw_line(x + 2, y + 11, p[0], "|   /  |` ) ");
    draw_line(x + 14, y + 11, p[2], "|");
    draw_line(x + 2, y + 12, p[0], "/   \\ _/    ");
    draw_line(x + 14, y + 12, p[2], "|");
}


/*
    Life Shield - Reflecting Shield's shape in silver (rim
    p[0], emblem p[1]) with Heal Force's sparkles in p[2]
*/
void draw_life_shield(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 5, y + 4, p[0], ".____/\\____.");
    draw3(x + 5, y + 5, p[0], "|    ", p[1], "||    ", p[0], "|");
    draw3(x + 5, y + 6, p[0], "|", p[1], "____()____", p[0], "|");
    draw3(x + 5, y + 7, p[0], "|", p[1], "__((  ))__", p[0], "|");
    draw3(x + 5, y + 8, p[0], "\\    ", p[1], "\\/    ", p[0], "/");
    draw3(x + 6, y + 9, p[0], "\\   ", p[1], "||   ", p[0], "/");
    draw3(x + 7, y + 10, p[0], "\\  ", p[1], "||  ", p[0], "/");
    draw3(x + 8, y + 11, p[0], "'.", p[1], "||", p[0], ".'");
    draw_line(x + 10, y + 12, p[0], "``");

    draw_line(x + 19, y + 3, p[2], "▄*");
    draw_line(x + 18, y + 4, p[2], "▀█▀");
    draw_line(x + 1, y + 4, p[2], "*▄");
    draw_line(x + 1, y + 5, p[2], "▀█▀*");
    draw_line(x + 19, y + 7, p[2], "*");
    draw_line(x + 1, y + 8, p[2], "*");
    draw_line(x + 18, y + 9, p[2], "*▄");
    draw_line(x + 18, y + 10, p[2], "▀█▀");
    draw_line(x + 3, y + 10, p[2], "▄");
    draw_line(x + 2, y + 11, p[2], "▀█▀");
    draw_line(x + 15, y + 12, p[2], "*");
}

/*
    Minion - Minimize's little figure on its own, in p[0]
*/
void draw_minion(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 11, y + 7, p[0], "o");
    draw_line(x + 10, y + 8, p[0], "/|\\");
    draw_line(x + 10, y + 9, p[0], "/");
    draw_line(x + 12, y + 9, p[0], "\\");
}


/*=========================================================
    Pictures drawn as rows of text (ids 95+)
===========================================================

    `rows`: the ART_ROWS (10) rows of the picture area
    (ART_COLUMNS (20) columns, card rows 3..12). `colors`: the same shape, one digit
    per character = the palette index to draw it in (a
    space or a missing digit: palette 0). Spaces in `rows`
    are left untouched.
=========================================================*/


static void draw_art_rows(
    int x,
    int y,
    const Card *card,
    const char *const rows[ART_ROWS],
    const char *const colors[ART_ROWS])
{
    const Color *p = card->palette;

    for (int r = 0; r < ART_ROWS; r++)
    {
        const char *row = rows[r];
        int length = (int)strlen(row);
        int c = 0;

        while (c < length && c < ART_COLUMNS)
        {
            char run[ART_COLUMNS + 1];
            int start;
            int index;
            int n = 0;

            if (row[c] == ' ')
            {
                c++;
                continue;
            }

            start = c;
            index = c < (int)strlen(colors[r]) && colors[r][c] >= '0' && colors[r][c] <= '9'
                  ? colors[r][c] - '0' : 0;

            while (c < length && c < ART_COLUMNS && row[c] != ' ' &&
                   (c < (int)strlen(colors[r]) && colors[r][c] >= '0' && colors[r][c] <= '9'
                    ? colors[r][c] - '0' : 0) == index)
            {
                run[n++] = row[c++];
            }

            run[n] = '\0';
            draw_line(x + 1 + start, y + 3 + r, p[index], run);
        }
    }
}


/*
    Plague Bearer (id 95): a plague doctor's mask (tall hat, hood, round lenses, beak) in miasma. Palette: 0 miasma / lenses, 1 hat, 2 hood, 3 beak
*/
void draw_plague_bearer(
    int x,
    int y,
    const Card *card)
{
    static const char *const rows[ART_ROWS] = {
        " o                o",
        "    .  ______  .",
        "      |      |",
        "  .   |      |   .",
        "   ___|______|___",
        "   \\ __________ /",
        "    |(@)    (@)|",
        "    |  \\    /  |",
        "     \\  \\  /  /",
        "  o   `. \\/ .'   o",
    };
    static const char *const colors[ART_ROWS] = {
        " 0                0",
        "    0  111111  0",
        "      1      1",
        "  0   1      1   0",
        "   11111111111111",
        "   2 2222222222 2",
        "    2000    0002",
        "    2  3    3  2",
        "     2  3  3  2",
        "  0   22 33 22   0",
    };

    draw_art_rows(x, y, card, rows, colors);
}


/*
    Soul Offering (id 96): spirits rising from an altar. Palette: 0 spirits, 1 sparks, 2 altar
*/
void draw_soul_offering(
    int x,
    int y,
    const Card *card)
{
    static const char *const rows[ART_ROWS] = {
        "   ,            ,",
        "  (_)  ,    ,  (_)",
        "   ~  (_)  (_)  ~",
        " .   , ~    ~ ,   .",
        "    (_)      (_)",
        "  ___~________~___",
        "  \\______________/",
        "      |      |",
        "    __|______|__",
        "   [____________]",
    };
    static const char *const colors[ART_ROWS] = {
        "   0            0",
        "  000  0    0  000",
        "   0  000  000  0",
        " 1   0 0    0 0   1",
        "    000      000",
        "  2220222002220222",
        "  2222222222222222",
        "      2      2",
        "    222222222222",
        "   22222222222222",
    };

    draw_art_rows(x, y, card, rows, colors);
}


/*
    Soul Burst (id 97): a soul breaking apart: a glowing core, rays, spirits flung outward. Palette: 0 spirits / core, 1 rays, 2 sparks
*/
void draw_soul_burst(
    int x,
    int y,
    const Card *card)
{
    static const char *const rows[ART_ROWS] = {
        "  ,      ||      ,",
        " (_)  \\  ||  /  (_)",
        "  ~    \\ .. /    ~",
        "    .   .--.   .",
        " ------(    )------",
        "    '   `--'   `",
        "  ,    /    \\    ,",
        " (_)  /  ||  \\  (_)",
        "  ~      ||      ~",
        "     .        .",
    };
    static const char *const colors[ART_ROWS] = {
        "  0      11      0",
        " 000  1  11  1  000",
        "  0    1 22 1    0",
        "    2   0000   2",
        " 1111110    0111111",
        "    2   0000   2",
        "  0    1    1    0",
        " 000  1  11  1  000",
        "  0      11      0",
        "     2        2",
    };

    draw_art_rows(x, y, card, rows, colors);
}


/*
    Flame Bearer (id 98): a hand holding a torch up. Palette: 0 flame, 1 embers, 2 flame core, 3 torch, 4 hand, 5 sleeve
*/
void draw_flame_bearer(
    int x,
    int y,
    const Card *card)
{
    static const char *const rows[ART_ROWS] = {
        "         ( ,",
        "   .    ) ( )   '",
        "       ( (()) )",
        "   '    \\_)(_/   .",
        "         |==|",
        "        (|  |)",
        "        /    /",
        "       /    /",
        "      /====/",
        "     /    /",
    };
    static const char *const colors[ART_ROWS] = {
        "         0 1",
        "   1    0 0 0   1",
        "       0 0220 0",
        "   1    000000   0",
        "         3333",
        "        40  04",
        "        4    4",
        "       4    4",
        "      555555",
        "     5    5",
    };

    draw_art_rows(x, y, card, rows, colors);
}


/*
    Zombie (id 99): a zombie's head: a dead eye and a glowing one, a stitched cheek, a gaping jaw. Palette: 0 skin, 1 glowing eye, 2 stitches / teeth, 3 dark
*/
void draw_zombie(
    int x,
    int y,
    const Card *card)
{
    static const char *const rows[ART_ROWS] = {
        "      ________",
        "    .'  , ,   '.",
        "   /  ,         \\",
        "   |  __    __  |",
        "   | (xx)  (()) |",
        "   |     /\\ -+- |",
        "   \\  .------.  /",
        "    | |VVVVVV| |",
        "    | |^^ ^^^| |",
        "     \\`------'/",
    };
    static const char *const colors[ART_ROWS] = {
        "      00000000",
        "    00  3 3   00",
        "   0  3         0",
        "   0  33    33  0",
        "   0 3333  0110 0",
        "   0     00 222 0",
        "   0  33333333  0",
        "    0 32222223 0",
        "    0 322 2223 0",
        "     0333333330",
    };

    draw_art_rows(x, y, card, rows, colors);
}


/*
    Ancient Treant (id 100): a gnarled trunk with a face in the bark, branches above, roots below. Palette: 0 bark, 1 branches / leaves, 2 eyes, 3 mouth / roots
*/
void draw_ancient_treant(
    int x,
    int y,
    const Card *card)
{
    static const char *const rows[ART_ROWS] = {
        "  \\ |   \\  /   | /",
        "   \\|  __\\/__  |/",
        " \\__\\ /      \\ /__/",
        "    \\|  _  _  |/",
        "     | (o)(o) |",
        "     |        |",
        "     |  \\__/  |",
        "     |        |",
        "    _/  .__.  \\_",
        " ~~'  /~~  ~~\\  `~~",
    };
    static const char *const colors[ART_ROWS] = {
        "  1 1   1  1   1 1",
        "   11  111111  11",
        " 1111 0      0 1111",
        "    10  0  0  01",
        "     0 020020 0",
        "     0        0",
        "     0  3333  0",
        "     0        0",
        "    00  0000  00",
        " 330  033  330  033",
    };

    draw_art_rows(x, y, card, rows, colors);
}


/*
    Blacksmith (id 101): a hammer above an anvil with glowing metal, sparks flying. Palette: 0 anvil, 1 hammer head, 2 handle, 3 sparks, 4 hot metal
*/
void draw_blacksmith(
    int x,
    int y,
    const Card *card)
{
    static const char *const rows[ART_ROWS] = {
        "   *    '     .   *",
        "       .----.",
        "  '    |    |=======",
        "       `----'   .",
        "   *   ' . '  *",
        "  ______====______",
        "  \\____          |",
        "       \\_      _/",
        "         |    |",
        "      ___|____|___",
    };
    static const char *const colors[ART_ROWS] = {
        "   3    3     3   3",
        "       111111",
        "  3    1    12222222",
        "       111111   3",
        "   3   3 3 3  3",
        "  0000004444000000",
        "  00000          0",
        "       00      00",
        "         0    0",
        "      000000000000",
    };

    draw_art_rows(x, y, card, rows, colors);
}


/*
    Amalgamation (id 102): a lumpy blob of mismatched eyes and mouths. Palette: 0 flesh, 1 eyes, 2 mouths, 3 drips
*/
void draw_amalgamation(
    int x,
    int y,
    const Card *card)
{
    static const char *const rows[ART_ROWS] = {
        "     .--.  .-.",
        "   .'(o) `( O )-.",
        "  /  .-.  `-'  o \\",
        " | o( @ )  ___  .-.",
        " |   `-'  /vvv\\(o) |",
        "  \\  o    \\^^^/`-' /",
        "  /`-. .-.  (O)  .'",
        " | ,  (oo) ,   .-'",
        "  `-.__`'___.-'",
        "     '  '    '",
    };
    static const char *const colors[ART_ROWS] = {
        "     0000  000",
        "   00010 00 1 000",
        "  0  000  000  1 0",
        " 0 10 1 0  222  000",
        " 0   000  02220100 0",
        "  0  1    02220000 0",
        "  0000 000  011  00",
        " 0 3  0110 3   000",
        "  0000000000000",
        "     3  3    3",
    };

    draw_art_rows(x, y, card, rows, colors);
}


/*
    Deep Sea Kingdom (id 110): a castle on the sea floor under the waves: towers, a gate, fish, bubbles, seaweed. Palette: 0 stone, 1 roofs, 2 bubbles, 3 seaweed, 4 waves, 5 fish, 6 sand
*/
void draw_deep_sea_kingdom(
    int x,
    int y,
    const Card *card)
{
    static const char *const rows[ART_ROWS] = {
        "~^~^~^~^~^~^~^~^~^~^",
        "  o  ><>       O",
        "    /\\        /\\  o",
        " O /__\\      /__\\",
        "   |[]|_n__n_|[]| o",
        "   |  | [][] |  |",
        "   |[]|  __  |[]|<><",
        " ) |  | |  | |  | (",
        "( )|__|_|__|_|__|) )",
        "::.:..:::.::.::.::.:",
    };
    static const char *const colors[ART_ROWS] = {
        "44444444444444444444",
        "  2  555       2",
        "    11        11  2",
        " 2 1111      1111",
        "   00000000000000 0",
        "   0  0 0000 0  0",
        "   0000  00  0000555",
        " 3 0  0 0  0 0  0 3",
        "3 3000000000000003 3",
        "66666666666666666666",
    };

    draw_art_rows(x, y, card, rows, colors);
}


/*
    Undertow (id 111): Void Zone's whirlpool in blue, with bubbles. Palette: 0 outer water, 1 middle, 2 inner, 3 bubbles
*/
void draw_undertow(
    int x,
    int y,
    const Card *card)
{
    static const char *const rows[ART_ROWS] = {
        "   __.--~~~~~--.__",
        " o     .    O     `\\",
        "   _.--~~~~--._ .  |",
        " /'   _.-~~-._ `\\  |",
        "|   /'    o   \\  | |",
        "|  |   `-.___.'  | |",
        "|  \\   .     o  /  |",
        "|   `-.______.-'  /",
        " \\       o     _.-'",
        "  `~~---------'o",
    };
    static const char *const colors[ART_ROWS] = {
        "   000000000000000",
        " 3     3    3     00",
        "   111111111111 3  0",
        " 00   22222222 11  0",
        "0   11    3   2  1 0",
        "0  1   22222222  1 0",
        "0  1   3     3  1  0",
        "0   111111111111  0",
        " 0       3     0000",
        "  00000000000003",
    };

    draw_art_rows(x, y, card, rows, colors);
}


/*
    Rebirth (id 112): a green sprout on top of soil, ash drifting around it. Palette: 0 soil, 1 leaves, 2 stem, 3 ash
*/
void draw_rebirth(
    int x,
    int y,
    const Card *card)
{
    static const char *const rows[ART_ROWS] = {
        "",
        "      .  __  .",
        "   '    (__)    `",
        "  .    _ \\/ _    .",
        "      (_\\  /_)",
        "  ,     \\||/     ,",
        "    .  ' || `  .",
        " ________||________",
        " ::.:,::.::.::,:.::",
        "  ' .. ':  :` .. `",
    };
    static const char *const colors[ART_ROWS] = {
        "",
        "      3  11  3",
        "   3    1111    3",
        "  3    1 22 1    3",
        "      112  211",
        "  3     2222     3",
        "    3  3 22 3  3",
        " 000000002200000000",
        " 000000000000000000",
        "  3 33 30  03 33 3",
    };

    draw_art_rows(x, y, card, rows, colors);
}


/*
    Curse Transfer (id 113): two skulls: the curse leaves one (its eyes go dark) and travels along the arrow into the other (glowing eyes). Palette: 0 skulls, 1 curse, 2 arrow, 3 cursed eyes
*/
void draw_curse_transfer(
    int x,
    int y,
    const Card *card)
{
    static const char *const rows[ART_ROWS] = {
        "",
        "  .---.      .---.",
        " / x x \\    / o o \\",
        " \\  ^  /    \\  ^  /",
        "  |_|_|      |_|_|",
        "  `---'   .  `---'",
        "    |   '   .  ^",
        "    `~~@~~~~@~~'",
        "  .   '   .   '   .",
        "",
    };
    static const char *const colors[ART_ROWS] = {
        "",
        "  00000      00000",
        " 0 0 0 0    0 3 3 0",
        " 0  0  0    0  0  0",
        "  00000      00000",
        "  00000   1  00000",
        "    2   1   1  2",
        "    222122221222",
        "  1   1   1   1   1",
        "",
    };

    draw_art_rows(x, y, card, rows, colors);
}


/*
    Disenchant (id 114): a wand snapped in two, splinters flying from the break, its star going out. Palette: 0 wand, 1 fading sparks, 2 star, 3 splinters
*/
void draw_disenchant(
    int x,
    int y,
    const Card *card)
{
    static const char *const rows[ART_ROWS] = {
        "              .  *",
        "    *       \\ . /",
        "           -  *  -",
        "      .     / ' \\",
        "            //",
        "      .  \\ //  /",
        "       -- /\\/ --",
        "      ' / >< \\ .",
        "   ____/\\/  \\",
        "  ()___/     \\  *",
    };
    static const char *const colors[ART_ROWS] = {
        "              1  1",
        "    1       1 1 1",
        "           1  2  1",
        "      1     1 1 1",
        "            00",
        "      1  3 00  3",
        "       33 000 33",
        "      3 3 33 3 1",
        "   0000000  3",
        "  000000     3  1",
    };

    draw_art_rows(x, y, card, rows, colors);
}


/*
    Tidecaller (id 107): a conch shell rising out of curling waves. Palette: 0 shell, 1 stripes, 2 waves, 3 foam, 4 the shell's mouth
*/
void draw_tidecaller(
    int x,
    int y,
    const Card *card)
{
    static const char *const rows[ART_ROWS] = {
        "         /\\",
        "        /_/\\",
        "       /_/_/\\",
        "  _   /_/_/_/\\   _",
        " ( `.(  .--.  ).' )",
        "  `. |  (  )  | .'",
        "~~~~) \\  `'  / (~~~~",
        " ~~~~~ \\    / ~~~~~",
        "~ ~~~~~~\\  /~~~~~~ ~",
        " ~ ~ ~ ~ \\/ ~ ~ ~ ~",
    };
    static const char *const colors[ART_ROWS] = {
        "         00",
        "        0100",
        "       010100",
        "  3   01010100   3",
        " 3 220  4444  022 3",
        "  22 0  4  4  0 22",
        "22222 0  44  0 22222",
        " 22222 0    0 22222",
        "3 2222220  0222222 3",
        " 2 2 2 2 00 2 2 2 2",
    };

    draw_art_rows(x, y, card, rows, colors);
}


/*
    Ancient Hydra (id 109): three heads on long necks rising from one body in a swamp. Palette: 0 scales, 1 eyes, 2 tongues / teeth, 3 swamp water, 4 reeds
*/
void draw_ancient_hydra(
    int x,
    int y,
    const Card *card)
{
    static const char *const rows[ART_ROWS] = {
        "  __    .--.    __",
        "<(o_)  ( oo )  (_o)>",
        "   \\ \\  \\vv/  / /",
        "    \\ \\ |  | / /",
        "     \\ \\|  |/ /",
        "      \\ \\  / /",
        "    ___\\ \\/ /___",
        "  .'    `--'    `.",
        "~~~~~~~~~~~~~~~~~~~~",
        " ~  ,,  ~~~~  ,,  ~",
    };
    static const char *const colors[ART_ROWS] = {
        "  00    0000    00",
        "20100  0 11 0  00102",
        "   0 0  0220  0 0",
        "    0 0 0  0 0 0",
        "     0 00  00 0",
        "      0 0  0 0",
        "    0000 00 0000",
        "  00    0000    00",
        "33333333333333333333",
        " 3  44  3333  44  3",
    };

    draw_art_rows(x, y, card, rows, colors);
}


/*
    Elf General (id 105): a war banner with a leaf emblem, arrows stuck in the ground below. Palette: 0 unused, 1 banner, 2 leaf, 3 vein, 4 pole, 5 arrows, 6 ground
*/
void draw_elf_general(
    int x,
    int y,
    const Card *card)
{
    static const char *const rows[ART_ROWS] = {
        "         ()",
        "  o==============o",
        "   |     ..     |",
        "   |     /\\     |",
        "   |    /||\\    |",
        "   |    \\||/    |",
        "   |     \\/     |",
        "    \\    /\\    /",
        "  \\|/    ||    \\|/",
        " __|_____||_____|__",
    };
    static const char *const colors[ART_ROWS] = {
        "         44",
        "  4444444444444444",
        "   1     22     1",
        "   1     22     1",
        "   1    2332    1",
        "   1    2332    1",
        "   1     22     1",
        "    1    11    1",
        "  555    44    555",
        " 665666664466666566",
    };

    draw_art_rows(x, y, card, rows, colors);
}
