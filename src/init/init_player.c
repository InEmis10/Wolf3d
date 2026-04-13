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

    player->x = 0;
    player->y = 0;
    player->angle = 90;
    return player;
}
