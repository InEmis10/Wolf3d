/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** mouse_moves
*/

#include "include.h"
#include "game.h"
#include <SFML/Window/Mouse.h>
#include <stdio.h>

int mouse_move(game_t *game, int old)
{
    sfVector2i pos = sfMouse_getPositionRenderWindow(game->window);
    int center_x = SCREEN_WIDTH / 2;
    int center_y = SCREEN_HEIGHT / 2;
    float sensi = 0.003f;
    int dx = pos.x - center_x;
    sfVector2i center = {center_x, center_y};

    if (!game || !game->window)
        return old;
    if (game->player->lock_camera)
        return old;
    if (dx != 0)
        rotate_player(game, (float)dx * sensi);
    sfMouse_setPositionRenderWindow(center, game->window);
    return center_x;
}
