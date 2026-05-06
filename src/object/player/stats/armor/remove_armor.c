/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** remove_health
*/
#include "game.h"
#include "object/player.h"
#include "include.h"

int remove_armor(player_t *player, float armor)
{
    if (!player || !player->stats)
        return EXIT_ERROR;
    if (player->stats->armor - armor < 0) {
        player->stats->armor = 0;
        return EXIT_SUCCESS;
    }
    player->stats->armor -= armor;
    return EXIT_SUCCESS;
}
