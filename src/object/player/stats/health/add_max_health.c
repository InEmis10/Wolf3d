/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** add_max_health
*/
#include "game.h"
#include "object/player.h"
#include "include.h"

int add_max_health(player_t *player, float max_health, bool is_set_health)
{
    if (!player || !player->stats)
        return EXIT_ERROR;
    player->stats->max_health = max_health;
    if (is_set_health)
        player->stats->health += max_health;
    return EXIT_SUCCESS;
}
