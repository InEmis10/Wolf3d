/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** init font
*/

#include <stdio.h>
#include <stdlib.h>
#include "game.h"

void free_game_font(font_t *font)
{
    sfFont **ptr = (sfFont **) font;
    int count = sizeof(font_t) / sizeof(sfFont *);

    if (!font)
        return;
    while (count) {
        sfFont_destroy(*ptr);
        ptr++;
        count--;
    }
    free(font);
}

font_t *init_game_font(void)
{
    font_t *new_font_t = malloc(sizeof(font_t));

    new_font_t->compacta = sfFont_createFromFile("assets/font/compacta.ttf");
    return new_font_t;
}
