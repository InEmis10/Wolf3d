/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** init_player_position
*/

#include "game.h"

void init_player_position(player_t *player, map_t *map)
{
    player->x = PLAYER_START_X;
    player->y = PLAYER_START_Y;
    while (is_wall(player->x, player->y, map));
}
