/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** set_health
*/
#include "game.h"
#include "object/player.h"
#include "include.h"

int set_walkspeed(player_t *player, float walkspeed)
{
    if (!player || !player->stats)
        return EXIT_ERROR;
    player->stats->walk_speed = walkspeed;
    return EXIT_SUCCESS;
}
