#include "card_art_ported.h"
#include "access.h"

#include <string.h>

/*
    Generated from the original game's cards.c; see the
    header for the credits.
*/

/*
    Paladin's Shield (from the original game)
*/
void draw_paladins_shield(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    /*
        Reflecting Shield: the same shield without its stars.
    */
    if (!strcmp(card->name, "Reflecting Shield"))
    {
        draw_line(x + 5, y + 4, p[0], ".____/\\____.");
        draw3(x + 5, y + 5, p[0], "|    ", p[2], "||    ", p[0], "|");
        draw3(x + 5, y + 6, p[0], "|", p[2], "____()____", p[0], "|");
        draw3(x + 5, y + 7, p[0], "|", p[2], "__((  ))__", p[0], "|");
        draw3(x + 5, y + 8, p[0], "\\    ", p[2], "\\/    ", p[0], "/");
        draw3(x + 6, y + 9, p[0], "\\   ", p[2], "||   ", p[0], "/");
        draw3(x + 7, y + 10, p[0], "\\  ", p[2], "||  ", p[0], "/");
        draw3(x + 8, y + 11, p[0], "'.", p[2], "||", p[0], ".'");
        draw_line(x + 10, y + 12, p[0], "``");
        return;
    }

    draw_line(x + 5, y + 4, p[0], ".____/\\____.");
    draw5(x + 5, y + 5, p[0], "| ", p[1], "*  ", p[2], "||  ", p[1], "* ", p[0], "|");
    draw3(x + 5, y + 6, p[0], "|", p[2], "____()____", p[0], "|");
    draw3(x + 5, y + 7, p[0], "|", p[2], "__((  ))__", p[0], "|");
    draw3(x + 5, y + 8, p[0], "\\    ", p[2], "\\/    ", p[0], "/");
    draw3(x + 6, y + 9, p[0], "\\   ", p[2], "||   ", p[0], "/");
    draw3(x + 7, y + 10, p[0], "\\  ", p[2], "||  ", p[0], "/");
    draw3(x + 8, y + 11, p[0], "'.", p[2], "||", p[0], ".'");
    draw_line(x + 10, y + 12, p[0], "``");
}


/*
    Grand Wizard (from the original game)
*/
void draw_grand_wizard(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 11, y + 4, p[0], "____");
    draw_line(x + 9, y + 5, p[0], ".'* *.'");
    draw_line(x + 6, y + 6, p[0], "__/_*_*(_");
    draw_line(x + 5, y + 7, p[0], "/ _______ \\");
    draw3(x + 4, y + 8, p[0], "_\\_)", p[1], "/___\\", p[0], "(_/_");
    draw5(x + 3, y + 9, p[0], "/ _", p[2], "((", p[1], "\\- -/", p[2], "))", p[0], "_ \\");
    draw5(x + 3, y + 10, p[0], "\\ \\", p[2], "())", p[1], "(-)", p[2], "(()", p[0], "/ /");
    draw3(x + 4, y + 11, p[0], "' \\", p[2], "(((()))", p[0], "/ '");
    draw3(x + 3, y + 12, p[0], "/ ' \\", p[2], ")).))", p[0], "/ ' \\");
}


/*
    Lich (from the original game)
*/
void draw_lich(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw7(x + 5, y + 6, p[0], "(", p[1], "=", p[2], "|", p[1], "=", p[3], "|", p[4], "0", p[3], "|");
    draw4(x + 12, y + 6, p[1], "=", p[2], "|", p[1], "=", p[0], ")");
    draw_line(x + 5, y + 7, p[3], "|\\\\\\\\|////|");
    draw5(x + 3, y + 8, p[3], "|\\[ ", p[5], "o", p[3], "\\   /", p[5], "o ", p[3], "]/|");
    draw_line(x + 4, y + 9, p[3], "\\))  |||  ((/");
    draw_line(x + 6, y + 10, p[3], "||     ||");
    draw3(x + 7, y + 11, p[3], "\\\\", p[1], "+=+", p[3], "//");
    draw5(x + 6, y + 12, p[0], "\\ ", p[4], "\\/", p[1], "_", p[4], "\\/ ", p[0], "/");
}


/*
    Magic Spirit (from the original game)
*/
void draw_magic_spirit(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 7, y + 4, p[0], ".-.");
    draw_line(x + 5, y + 5, p[0], ".'   `.");
    /* Healing Spirit: the same spirit with Y eyes. */
    draw3(x + 5, y + 6, p[0], ":", p[1],
          !strcmp(card->name, "Healing Spirit") ? "Y Y   " : "g g   ", p[0], ":");
    draw_line(x + 5, y + 7, p[0], ":      `.");
    draw_line(x + 4, y + 8, p[0], ":         ``.");
    draw_line(x + 3, y + 9, p[0], ":             `.");
    draw_line(x + 2, y + 10, p[0], ":  :         .   `.");
    draw_line(x + 2, y + 11, p[0], ":   :          ` .");
    draw_line(x + 3, y + 12, p[0], "`.. :            `");
}


/*
    Fire Elemental (from the original game)
*/
void draw_fire_elemental(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 7, y + 4, p[0], ".-.       )");
    draw_line(x + 5, y + 5, p[0], ".'   `.     ,'");
    draw5(x + 5, y + 6, p[0], ":", p[1], "\\ /   ", p[0], ":    ;", p[2], "(", p[0], ",");
    draw5(x + 5, y + 7, p[0], ": ", p[1], "_     ", p[0], "`. ( ", p[2], ". ", p[0], ")");
    draw_line(x + 4, y + 8, p[0], ":         ``.");
    draw_line(x + 3, y + 9, p[0], ":             `.");
    draw_line(x + 2, y + 10, p[0], ":  :         .   `.");
    draw_line(x + 2, y + 11, p[0], ":   :          ` .");
    draw_line(x + 3, y + 12, p[0], "`.. :            `");
}


/*
    Ice Elemental (from the original game)
*/
void draw_ice_elemental(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 8, y + 5, p[0], ".------,");
    draw_line(x + 6, y + 6, p[0], ",'_____,'|");
    draw3(x + 6, y + 7, p[0], "| ", p[1], "O O", p[0], "//| |");
    draw3(x + 6, y + 8, p[0], "|  ", p[1], "--  ", p[0], "| |");
    draw_line(x + 6, y + 9, p[0], "| //   | ;");
    draw_line(x + 6, y + 10, p[0], "|______|'._");
    draw_line(x + 9, y + 11, p[0], "`._     `;");
    draw_line(x + 12, y + 12, p[0], "`-._.'");
}


/*
    Magic Pumpkin (from the original game)
*/
void draw_magic_pumpkin(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 10, y + 6, p[0], ")\\");
    draw_line(x + 7, y + 7, p[1], ".'`--`'.");
    draw_line(x + 6, y + 8, p[1], "/  ^  ^  \\");
    draw_line(x + 6, y + 9, p[1], "\\ \\/\\/\\/ /");
    draw_line(x + 7, y + 10, p[1], "'------'");
}


/*
    Book of Wisdom (from the original game)
*/
void draw_book_of_wisdom(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 5, y + 4, p[0], "|\\\\\\\\ ////|");
    draw_line(x + 5, y + 5, p[0], "| \\\\\\V/// |");
    draw_line(x + 5, y + 6, p[0], "|  |~~~|  |");
    draw3(x + 5, y + 7, p[0], "|  |", p[1], "===", p[0], "|  |");
    draw3(x + 5, y + 8, p[0], "|  | ", p[2], "D ", p[0], "|  |");
    draw3(x + 5, y + 9, p[0], "|  | ", p[2], "R ", p[0], "|  |");
    draw3(x + 6, y + 10, p[0], "\\ | ", p[2], "W ", p[0], "| /");
    draw3(x + 7, y + 11, p[0], "\\|", p[1], "===", p[0], "|/");
    draw_line(x + 8, y + 12, p[0], "'---'");
}


/*
    Batgoyle (from the original game)
*/
void draw_batgoyle(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 1, y + 5, p[0], "'-._  ,_    _,  _.-'");
    draw_line(x + 2, y + 6, p[0], "_.-'.|\\\\--//|.'-._");
    draw5(x + 1, y + 7, p[0], "'   .'\\/", p[1], "o", p[0], "\\/", p[1], "o", p[0], "\\/'.   `");
    draw3(x + 1, y + 8, p[0], ") .' . \\", p[2], "v^^v", p[0], "/ . '. (");
    draw_line(x + 2, y + 9, p[0], ")  / <<    >> \\  (");
    draw_line(x + 3, y + 10, p[0], "'-._/``  ``\\_.-'");
    draw_line(x + 5, y + 11, p[0], "__\\\\'--'//__");
    draw5(x + 4, y + 12, p[2], "(((", p[0], "\"\"", p[2], "`  `", p[0], "\"\"", p[2], ")))");
}


/*
    Cursed Statue (from the original game)
*/
void draw_cursed_statue(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 7, y + 5, p[0], "_______");
    draw_line(x + 6, y + 6, p[0], "| _____ |");
    draw5(x + 6, y + 7, p[0], "| ", p[1], "@", p[0], "###", p[1], "@ ", p[0], "|");
    draw_line(x + 6, y + 8, p[0], "|   |   |");
    draw_line(x + 6, y + 9, p[0], "|   L   |");
    draw_line(x + 6, y + 10, p[0], "|  ___  |");
    draw_line(x + 6, y + 11, p[0], "|_______|");
}


/*
    Darkling (from the original game)
*/
void draw_darkling(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 2, y + 4, p[0], ",     _.._     ,");
    draw_line(x + 1, y + 5, p[0], "(`._.\"`    `\"._.')");
    draw_line(x + 2, y + 6, p[0], "'._          _.'");
    draw_line(x + 3, y + 7, p[0], "| /`-.  .-'\\ |");
    draw5(x + 3, y + 8, p[0], "|(_", p[1], "()", p[0], "_\\/_", p[1], "()", p[0], "_)|");
    draw_line(x + 3, y + 9, p[0], ";   ,____,   ;");
    draw3(x + 4, y + 10, p[0], "\\  /", p[2], "VvvV", p[0], "\\  / \\");
    draw3(x + 3, y + 11, p[0], "/`'._`", p[2], "\"\"", p[0], "`_.'   \\");
    draw_line(x + 2, y + 12, p[0], "/  .  `--'       \\");
}


/*
    Toxic Vex (from the original game)
*/
void draw_toxic_vex(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw(x + 1, y + 4, p[0], ".- ", p[1], "|\\        /|");
    draw_line(x + 4, y + 5, p[1], "| \\.-\"\"-./ |");
    draw3(x + 1, y + 6, p[1], "_", p[0], "/ ", p[1], ";   _  _   ;");
    draw5(x + 1, y + 7, p[1], "(   \\ (", p[2], ".", p[1], "\\/", p[2], ".", p[1], ") /    .-");
    draw_line(x + 2, y + 8, p[1], "\\   \\ \\/\\/ /-._.'");
    draw_line(x + 1, y + 9, p[1], "\\ \\   \\ .. /_");
    draw_line(x + 2, y + 10, p[1], "\\ \\   |  |__)     |");
    draw3(x + 3, y + 11, p[1], "\\ `\"`|", p[3], "==", p[1], "|_       |");
    draw3(x + 4, y + 12, p[1], "\\,-'|", p[3], "==", p[1], "| \\      |");
}


/*
    Hoomus (from the original game)
*/
void draw_hoomus(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 6, y + 4, p[0], "(\\-\"```\"-/)");
    draw_line(x + 6, y + 5, p[0], "//^\\   /^\\\\");
    draw_line(x + 5, y + 6, p[0], ";/ ~_\\ /_~ \\;");
    draw_line(x + 5, y + 7, p[0], "|  / \\Y/ \\  |");
    draw5(x + 4, y + 8, p[0], "(,  \\", p[1], "0", p[0], "/ \\", p[1], "0", p[0], "/  ,)");
    draw_line(x + 5, y + 9, p[0], "|   /   \\   |");
    draw_line(x + 5, y + 10, p[0], "| (_\\._./_) |");
    draw3(x + 6, y + 11, p[0], "\\ \\", p[2], "v-.-v", p[0], "/ /");
    draw_line(x + 7, y + 12, p[0], "\\ `===' /");
}


/*
    Elf Mage (from the original game)
*/
void draw_elf_mage(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 11, y + 3, p[1], "/   _.'");
    draw(x + 1, y + 4, p[0], "\\ ' /   ", p[1], "_/    )/");
    draw(x + 2, y + 5, p[0], "( ) -", p[1], "('---''--)");
    draw4(x + 1, y + 6, p[0], "/ . \\", p[2], "((()", p[3], "\\^_^/", p[2], ")()");
    draw4(x + 2, y + 7, p[3], "\\\\_\\ ", p[2], "(()_", p[3], ")-(", p[2], "(()()");
    draw4(x + 3, y + 8, p[3], "'- \\ ", p[2], ")", p[4], "/\\._./", p[2], "(()");
    draw4(x + 5, y + 9, p[3], "'/\\", p[4], "/( ", p[5], "X   ", p[4], ") \\");
    draw_line(x + 5, y + 10, p[4], "(___)|___/ ) \\");
    draw(x + 10, y + 11, p[5], "|.#_|", p[4], "(___)");
    draw(x + 9, y + 12, p[5], "/\\    \\ ", p[3], "( (_");
}


/*
    Elf Monk (from the original game)
*/
void draw_elf_monk(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw3(x + 5, y + 4, p[0], "_", p[1], "/ __)        ", p[2], "_");
    draw4(x + 4, y + 5, p[0], "\\ )  ", p[2], "||", p[0], "_.''.  ", p[2], "{_}");
    draw_line(x + 6, y + 6, p[0], "| -/ \\   /' :");
    draw_line(x + 5, y + 7, p[0], "/\\_~/() \\__.'");
    draw3(x + 4, y + 8, p[0], "|_   \\   ", p[1], "//  ", p[0], "|'''");
    draw4(x + 2, y + 9, p[2], "_ ", p[0], ":  |_ '-", p[1], "[]", p[0], "___/");
    draw4(x + 1, y + 10, p[2], "{_}", p[0], "'' .'\\ ", p[1], "//  ", p[0], "|':```");
    draw_line(x + 2, y + 11, p[0], "'...'   /\\\\_/    `,");
    draw_line(x + 9, y + 12, p[0], "//|\\ '.._.'");
}


/*
    Wyvern (from the original game)
*/
void draw_wyvern(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 1, y + 3, p[0], "/ | \\\\        //|\\");
    draw_line(x + 1, y + 4, p[0], "\\_|  \\\\      // | \\_");
    draw_line(x + 3, y + 5, p[0], "\\|\\/|\\_   //  /\\/");
    draw3(x + 4, y + 6, p[0], "(", p[1], "oo", p[0], ")\\ \\_//  /");
    draw_line(x + 3, y + 7, p[0], "//_/\\_\\/ /  |");
    draw3(x + 2, y + 8, p[0], "@@/  |", p[2], "=", p[0], "\\  \\  |");
    draw3(x + 7, y + 9, p[0], "\\_", p[2], "=", p[0], "\\_ \\ |");
    draw3(x + 9, y + 10, p[0], "\\", p[2], "==", p[0], "\\ \\|\\_");
    draw3(x + 6, y + 11, p[0], "__(\\", p[2], "===", p[0], "\\(  )\\__");
}


/*
    Heal Force (from the original game)
*/
void draw_heal_force(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 4, y + 4, p[0], "*▄**");
    draw_line(x + 4, y + 5, p[0], "▀█▀*");
    draw_line(x + 16, y + 6, p[0], "*▄");
    draw_line(x + 16, y + 7, p[0], "▀█▀*");
    draw_line(x + 18, y + 8, p[0], "**");
    draw_line(x + 11, y + 9, p[0], "*");
    draw_line(x + 10, y + 10, p[0], "▄**");
    draw_line(x + 9, y + 11, p[0], "▀█▀*");
}


/*
    Kraken's Tentacle (from the original game)
*/
void draw_krakens_tentacle(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 6, y + 7, p[0], "|\\");
    draw3(x + 6, y + 8, p[0], ")", p[1], "o", p[0], ")");
    draw3(x + 5, y + 9, p[0], "/", p[1], "o", p[0], "/");
    draw_line(x + 4, y + 10, p[0], "/ /          /|");
    draw3(x + 4, y + 11, p[0], "| |         (", p[1], "o", p[0], "(");
    draw_line(x + 1, y + 12, p[2], "^~^~^~^~^~^~^~^~^~^~");
}


/*
    Kraken (from the original game)
*/
void draw_kraken(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 6, y + 4, p[0], "|         ;");
    draw_line(x + 6, y + 5, p[0], "|         |");
    draw5(x + 6, y + 6, p[0], "|", p[1], "0", p[0], ") ~ (", p[1], "0", p[0], ") |");
    draw_line(x + 1, y + 7, p[0], "'.__.\\    '--. \\_.-'");
    draw_line(x + 1, y + 8, p[0], ",__ /./;   ;, '.__.'");
    draw_line(x + 1, y + 9, p[0], "__.' / |   |\\   \\__.");
    draw_line(x + 1, y + 10, p[0], "_.-'`_./  /\\ '.  \\ _");
    draw_line(x + 2, y + 11, p[0], "_.-' |  |  \\  \\  '.");
    draw_line(x + 2, y + 12, p[0], ".'    \\  \\   '. '-");
}


/*
    Paladin's Sword (from the original game)
*/
void draw_sword(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 10, y + 4, p[0], "()");
    draw_line(x + 8, y + 5, p[0], "__)(__");
    draw3(x + 8, y + 6, p[0], "'-", p[1], "<>", p[0], "-'");
    draw_line(x + 10, y + 7, p[2], ")(");
    draw_line(x + 10, y + 8, p[2], "||");
    draw_line(x + 10, y + 9, p[2], "||");
    draw_line(x + 10, y + 10, p[2], "||");
    draw_line(x + 10, y + 11, p[2], "||");
    draw_line(x + 10, y + 12, p[2], "\\/");
}


/*
    Minotaur (from the original game)
*/
void draw_minotaur(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 7, y + 4, p[0], ".      .");
    draw_line(x + 7, y + 5, p[0], "|\\____/|");
    draw_line(x + 6, y + 6, p[0], "(\\|----|/)");
    draw3(x + 7, y + 7, p[0], "\\ ", p[1], "0  0 ", p[0], "/");
    draw_line(x + 8, y + 8, p[0], "|    |");
    draw_line(x + 5, y + 9, p[0], "___/\\../\\____");
    draw_line(x + 4, y + 10, p[0], "/     --       \\");
    draw_line(x + 3, y + 11, p[0], "/  \\         /   \\");
    draw_line(x + 2, y + 12, p[0], "|    \\___/___/(   |");
}


/*
    Dragon King (from the original game's "Dragon Lord")
*/
void draw_dragon_king(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 6, y + 4, p[0], "\\        /");
    draw_line(x + 6, y + 5, p[0], "|\\__  __/|");
    draw_line(x + 6, y + 6, p[0], "\\ _ \\/ _ /");
    draw5(x + 7, y + 7, p[1], "{", p[2], "*", p[1], "}\\/{", p[2], "*", p[1], "}");
    draw_line(x + 7, y + 8, p[1], "( (00) )");
    draw3(x + 7, y + 9, p[1], "/(", p[0], "V\"\"V", p[1], ")\\");
    draw_line(x + 6, y + 10, p[1], "/ |^--^| \\");
    draw3(x + 6, y + 11, p[1], "|( ", p[0], "WWWW", p[1], "__ \\");
    draw_line(x + 6, y + 12, p[1], "\\  \\______\\\\");
}


/*
    Mana Coiler (from the original game's "Mana Snake")
*/
void draw_mana_coiler(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 5, y + 4, p[0], "Y");
    draw_line(x + 3, y + 5, p[1], ".-^-.");
    draw_line(x + 2, y + 6, p[1], "/     \\      .- ~ -");
    draw(x + 1, y + 7, p[2], "()     ()    ", p[1], "/   _");
    draw_line(x + 2, y + 8, p[1], "\\_   _/    /  /   \\");
    draw_line(x + 4, y + 9, p[1], "| |     /  /");
    draw_line(x + 4, y + 10, p[1], "| |    /  /");
    draw_line(x + 4, y + 11, p[1], "\\ \\_ _/  /");
    draw_line(x + 5, y + 12, p[1], "\\_ _ _.'");
}


/*
    Arachna (from the original game's "Mana Spider")
*/
void draw_arachna(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 3, y + 3, p[0], "|/\\| ,;;;;;, |/\\|");
    draw_line(x + 3, y + 4, p[0], "//\\\\\\;-\"\"\"-;///\\\\");
    draw_line(x + 2, y + 5, p[0], "//  \\/   .   \\/  \\\\");
    draw_line(x + 1, y + 6, p[0], "(| ,-_| \\ | / |_-, |");
    draw_line(x + 3, y + 7, p[0], "//`__\\.-.-./__`\\\\");
    draw3(x + 2, y + 8, p[0], "// /.-(", p[1], "() ()", p[0], ")-.\\ \\\\");
    draw_line(x + 1, y + 9, p[0], "(\\ |)   '---'   (| /");
    draw_line(x + 2, y + 10, p[0], "` (|           |) `");
    draw_line(x + 4, y + 11, p[0], "\\)           (/");
}


/*
    Harvester Crab (from the original game's "GigaCrab")
*/
void draw_crab(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 6, y + 4, p[0], ",        ,");
    draw_line(x + 5, y + 5, p[0], "/(_,    ,_)\\");
    draw_line(x + 5, y + 6, p[0], "\\ _/    \\_ /");
    draw_line(x + 5, y + 7, p[0], "//        \\\\");
    draw5(x + 5, y + 8, p[0], "\\\\ (", p[1], "@", p[0], ")(", p[1], "@", p[0], ") //");
    draw_line(x + 6, y + 9, p[0], "\\'=\"==\"='/");
    draw_line(x + 2, y + 10, p[0], ",===/        \\===,");
    draw_line(x + 1, y + 11, p[0], "\",===\\        /===,\"");
    draw_line(x + 1, y + 12, p[0], "\" ,==='------'===, \"");
}


/*
    Plague (from the original game's "Poison Gas")
*/
void draw_plague(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    draw_line(x + 6, y + 4, p[0], "_________");
    draw_line(x + 5, y + 5, p[0], "/  _   _  \\");
    draw_line(x + 5, y + 6, p[0], "| |_| |_| |");
    draw_line(x + 5, y + 7, p[0], "|  _   _  |");
    draw_line(x + 5, y + 8, p[0], "\\_/ \\_/ \\_/");
    draw_line(x + 6, y + 9, p[0], "_   _   _");
    draw_line(x + 5, y + 10, p[0], "| \\_/ \\_/ |");
    draw_line(x + 5, y + 11, p[0], "\\_________/");
}


/*
    Electromancer (from the original game), Pyromancer and
    Cryomancer: the same mage, recoloured by the palette
    (0 robe, 1 eyes, 2 details, 3 staff, 4-6 particles),
    with lightning, embers or snow around it.
*/
void draw_mancer(
    int x,
    int y,
    const Card *card)
{
    const Color *p = card->palette;

    /* Particles first: the body is drawn over their gaps. */
    if (!strcmp(card->name, "Pyromancer"))
    {
        draw_line(x + 4, y + 4, p[5], "'");
        draw_line(x + 13, y + 4, p[5], "'");
        draw_line(x + 3, y + 5, p[5], ";");
        draw_line(x + 4, y + 5, p[4], "(");
        draw_line(x + 12, y + 5, p[5], ";");
        draw_line(x + 13, y + 5, p[4], "(");
        draw_line(x + 1, y + 6, p[4], "(");
        draw_line(x + 3, y + 6, p[6], ".");
        draw_line(x + 5, y + 6, p[4], ")");
        draw_line(x + 10, y + 6, p[4], "(");
        draw_line(x + 12, y + 6, p[6], ".");
        draw_line(x + 14, y + 6, p[4], ")");
        draw_line(x + 2, y + 7, p[5], ";");
        draw_line(x + 3, y + 7, p[4], "(");
    }
    else if (!strcmp(card->name, "Cryomancer"))
    {
        draw_line(x + 2, y + 4, p[5], "*");
        draw_line(x + 8, y + 4, p[4], ".");
        draw_line(x + 13, y + 4, p[5], "*");
        draw_line(x + 5, y + 5, p[4], ".");
        draw_line(x + 11, y + 5, p[5], "*");
        draw_line(x + 3, y + 6, p[5], "*");
        draw_line(x + 8, y + 6, p[4], ".");
        draw_line(x + 14, y + 6, p[4], ".");
        draw_line(x + 2, y + 7, p[4], ".");
        draw_line(x + 6, y + 7, p[5], "*");
    }
    else
    {
        draw_line(x + 1, y + 4, p[4], "\\");
        draw_line(x + 3, y + 4, p[4], "\\");
        draw_line(x + 10, y + 4, p[4], "_/");
        draw_line(x + 13, y + 4, p[4], "/");
        draw_line(x + 1, y + 5, p[4], "/'/'");
        draw_line(x + 8, y + 5, p[4], "/__/");
        draw_line(x + 1, y + 6, p[4], "`\\\\");
        draw_line(x + 8, y + 6, p[4], "//");
        draw_line(x + 11, y + 6, p[4], ".");
        draw_line(x + 3, y + 7, p[4], "`\\");
        draw_line(x + 7, y + 7, p[4], "/'");
        draw_line(x + 14, y + 7, p[4], "`");
    }

    draw_line(x + 15, y + 6, p[3], "\\\\");
    draw_line(x + 9, y + 7, p[0], ".==.");
    draw_line(x + 16, y + 7, p[3], "\\\\");
    draw_line(x + 2, y + 8, p[0], ".\\");
    draw_line(x + 4, y + 8, p[2], "|");
    draw_line(x + 8, y + 8, p[0], "//");
    draw_line(x + 10, y + 8, p[1], "oo");
    draw_line(x + 12, y + 8, p[0], "\\\\");
    draw_line(x + 17, y + 8, p[3], "\\\\");
    draw_line(x + 19, y + 8, p[2], ",");
    draw_line(x + 2, y + 9, p[0], "\\_'`._\\\\");
    draw_line(x + 10, y + 9, p[2], "--");
    draw_line(x + 12, y + 9, p[0], "//_.'");
    draw_line(x + 17, y + 9, p[2], "`.;");
    draw_line(x + 4, y + 10, p[0], "`.__");
    draw_line(x + 14, y + 10, p[0], "__,'");
    draw_line(x + 19, y + 10, p[3], "\\\\");
    draw_line(x + 8, y + 11, p[0], "|");
    draw_line(x + 13, y + 11, p[0], "|");
    draw_line(x + 20, y + 11, p[3], "\\");
    draw_line(x + 8, y + 12, p[0], "|");
    draw_line(x + 13, y + 12, p[0], "|");
}
