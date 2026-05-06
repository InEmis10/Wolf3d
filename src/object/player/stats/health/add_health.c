/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** add_health
*/
#include "game.h"
#include "object/player.h"
#include "include.h"

int add_health(player_t *player, float health)
{
    if (!player || !player->stats)
        return EXIT_ERROR;
    if (player->stats->health + health > player->stats->max_health) {
        player->stats->health = player->stats->max_health;
        return EXIT_SUCCESS;
    }
    player->stats->health += health;
    return EXIT_SUCCESS;
}
