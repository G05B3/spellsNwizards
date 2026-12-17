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
