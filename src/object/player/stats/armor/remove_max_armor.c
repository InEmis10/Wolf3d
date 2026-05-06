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

int remove_max_armor(player_t *player, float max_armor, bool is_set_armor)
{
    if (!player || !player->stats)
        return EXIT_ERROR;
    if (max_armor <= 0.0f) {
        player->stats->max_armor = DEFAULT_MAX_ARMOR;
        printf("max_health must be > 0 : max_health set to default !!");
    } else
        player->stats->max_armor -= max_armor;
    if (is_set_armor)
        player->stats->armor = max_armor;
    return EXIT_SUCCESS;
}
