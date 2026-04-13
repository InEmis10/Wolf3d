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
    player->angle = 90;
    return player;
}
