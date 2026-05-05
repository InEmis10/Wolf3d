/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** mouse_moves
*/

#include "include.h"
#include "game.h"
#include <stdio.h>

int mouse_move(game_t *game, float dt, int old)
{
    sfVector2i vect = {0};
    sfEvent event;
    float sensi = 0.01 / 10;

    if (event.type == sfEvtMouseButtonPressed){
        printf("%i\n", sfMouse_getPositionRenderWindow(game->window).x);
    }
    if (game->running){
        sfRenderWindow_setMouseCursorVisible(game->window, sfFalse);
        sfRenderWindow_setMouseCursorGrabbed(game->window, sfTrue);
    }
    rotate_player(game, (float)
        (sfMouse_getPositionRenderWindow(game->window).x - old) * sensi);
    return sfMouse_getPositionRenderWindow(game->window).x;
}
