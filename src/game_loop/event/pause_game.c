/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** smooth_cam
*/
#include "game.h"

void pause_game(game_t *game)
{
    if (game->running) {
        if (!game || !game->player)
            return;
        game->player->gui_id = 2;
        game->running = false;
    }
}
