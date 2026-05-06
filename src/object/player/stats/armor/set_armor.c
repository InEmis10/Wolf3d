/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** set_health
*/
#include "game.h"
#include "object/player.h"
#include "include.h"

int set_armor(player_t *player, float armor)
{
    if (!player || !player->stats)
        return EXIT_ERROR;
    player->stats->armor = armor;
    return EXIT_SUCCESS;
}
