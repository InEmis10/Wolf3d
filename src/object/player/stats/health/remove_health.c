/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** remove_health
*/
#include "game.h"
#include "object/player.h"
#include "include.h"

int remove_health(player_t *player, float health)
{
    if (!player || !player->stats)
        return EXIT_ERROR;
    if (player->stats->health - health < 0) {
        player->stats->health = 0;
        return EXIT_SUCCESS;
    }
    player->stats->health -= health;
    return EXIT_SUCCESS;
}
