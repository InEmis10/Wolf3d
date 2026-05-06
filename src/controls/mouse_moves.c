/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** mouse_moves
*/

#include "include.h"
#include "game.h"
#include <stdio.h>

int mouse_move(game_t *game, int old)
{
    sfVector2i vect = {0};
    sfEvent event;
    float sensi = 0.01 / 10;
    int x_pos = sfMouse_getPositionRenderWindow(game->window).x;

    if (event.type == sfEvtMouseButtonPressed)
        printf("%i\n", x_pos);
    rotate_player(game, (float)(x_pos - old) * sensi);
    return x_pos;
}
