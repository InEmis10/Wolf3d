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

    if (event.type == sfEvtMouseButtonPressed){
        printf("%i\n", sfMouse_getPositionRenderWindow(game->window).x);
    }
    sfRenderWindow_setMouseCursorVisible(game->window, false);
    rotate_player(game, (float)
        (sfMouse_getPositionRenderWindow(game->window).x - old));
    //sfMouse_setPositionRenderWindow((sfVector2i){0}, game->window);
    return sfMouse_getPositionRenderWindow(game->window).x;
}

