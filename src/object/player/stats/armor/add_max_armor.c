/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** add_max_health
*/
#include "game.h"
#include "object/player.h"
#include "include.h"

int add_max_armor(player_t *player, float max_armor, bool is_set_armor)
{
    if (!player || !player->stats)
        return EXIT_ERROR;
    player->stats->max_armor += max_armor;
    if (is_set_armor)
        player->stats->armor = player->stats->max_armor;
    return EXIT_SUCCESS;
}
