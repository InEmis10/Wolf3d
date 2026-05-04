/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** init_player
*/

#include "game.h"
#include <stdlib.h>

player_t *init_player(void)
{
    player_t *player = malloc(sizeof(player_t));

    player->x = PLAYER_START_X;
    player->y = PLAYER_START_Y;
    player->dirX = 1;
    player->dirY = 0;
    player->planeX = 0;
    player->planeY = FOV / 100.0f;
    player->sneak = 0;
    player->light = 0;
    player->gui_id = 1;
    player->lock_camera = 0;
    player->lock_move = 0;
    return player;
}
