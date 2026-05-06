/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** remove_max_health
*/
#include "game.h"
#include <stdio.h>
#include "object/player.h"
#include "include.h"

int remove_max_health(player_t *player, float max_health, bool is_set_health)
{
    if (!player || !player->stats)
        return EXIT_ERROR;
    if (max_health <= 0.0f) {
        player->stats->max_health = DEFAULT_MAX_HEALTH;
        printf("max_health must be > 0 : max_health set to default !!");
    } else
        player->stats->max_health -= max_health;
    if (is_set_health)
        player->stats->health = max_health;
    return EXIT_SUCCESS;
}
