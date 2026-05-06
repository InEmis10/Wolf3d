/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** add_health
*/
#include "game.h"
#include "object/player.h"
#include "include.h"

int add_armor(player_t *player, float armor)
{
    if (!player || !player->stats)
        return EXIT_ERROR;
    if (player->stats->armor + armor > player->stats->max_armor) {
        player->stats->armor = player->stats->max_armor;
        return EXIT_SUCCESS;
    }
    player->stats->armor += armor;
    return EXIT_SUCCESS;
}
