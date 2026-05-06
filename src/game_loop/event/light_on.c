/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** ligth on
*/
#include "game.h"

void handle_light(game_t *game)
{
    if (game->player->light == 0)
        game->player->light = 6.0f;
    else
        game->player->light = 0;
}
