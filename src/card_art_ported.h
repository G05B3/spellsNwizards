#ifndef CARD_ART_PORTED_H
#define CARD_ART_PORTED_H

#include "cards.h"

/*=========================================================
    Card art ported from the original game
===========================================================

    Generated from ../ASCII_Card_Game/cards.c (the Windows
    version): same pictures, with the colours moved into
    each card's color_palette (p[0] = first colour used,
    and so on). Dispatched by image_id in draw_image
    (card_artwork.c).

    Credits (ASCII artists, as listed in the original):
        Elf Mage - Morfina
        Minotaur, Wyvern - Shanaka Dias
        Vampire, Vampire Bite, Magic Spirit, Fire Elemental -
            Joan G. Stark
        Coloured dragons - Roland Waylor
        Dragon Lord (Dragon King) - [nosign]
        Skeleton - jjs
        Lightning Bolt - Dave Bird
        Electromancer - Dave Bird, Ts97, l42
=========================================================*/

void draw_paladins_shield(
    int x,
    int y,
    const Card *card);

void draw_grand_wizard(
    int x,
    int y,
    const Card *card);

void draw_lich(
    int x,
    int y,
    const Card *card);

void draw_magic_spirit(
    int x,
    int y,
    const Card *card);

void draw_fire_elemental(
    int x,
    int y,
    const Card *card);

void draw_ice_elemental(
    int x,
    int y,
    const Card *card);

void draw_magic_pumpkin(
    int x,
    int y,
    const Card *card);

void draw_book_of_wisdom(
    int x,
    int y,
    const Card *card);

void draw_batgoyle(
    int x,
    int y,
    const Card *card);

void draw_cursed_statue(
    int x,
    int y,
    const Card *card);

void draw_darkling(
    int x,
    int y,
    const Card *card);

void draw_toxic_vex(
    int x,
    int y,
    const Card *card);

void draw_hoomus(
    int x,
    int y,
    const Card *card);

void draw_elf_mage(
    int x,
    int y,
    const Card *card);

void draw_elf_monk(
    int x,
    int y,
    const Card *card);

void draw_wyvern(
    int x,
    int y,
    const Card *card);

void draw_heal_force(
    int x,
    int y,
    const Card *card);

void draw_krakens_tentacle(
    int x,
    int y,
    const Card *card);

void draw_kraken(
    int x,
    int y,
    const Card *card);

void draw_sword(
    int x,
    int y,
    const Card *card);

void draw_minotaur(
    int x,
    int y,
    const Card *card);

void draw_dragon_king(
    int x,
    int y,
    const Card *card);

void draw_mana_coiler(
    int x,
    int y,
    const Card *card);

void draw_arachna(
    int x,
    int y,
    const Card *card);

void draw_crab(
    int x,
    int y,
    const Card *card);

void draw_plague(
    int x,
    int y,
    const Card *card);

void draw_mancer(
    int x,
    int y,
    const Card *card);

#endif
