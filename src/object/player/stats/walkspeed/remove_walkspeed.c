/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** remove_health
*/
#include "game.h"
#include "object/player.h"
#include "include.h"

int remove_walkspeed(player_t *player, float walkspeed)
{
    if (!player || !player->stats)
        return EXIT_ERROR;
    if (player->stats->walk_speed - walkspeed < 0) {
        player->stats->walk_speed = 0;
        return EXIT_SUCCESS;
    }
    player->stats->walk_speed -= walkspeed;
    return EXIT_SUCCESS;
}
