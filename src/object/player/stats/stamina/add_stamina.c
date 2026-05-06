/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** add_health
*/
#include "game.h"
#include "object/player.h"
#include "include.h"

int add_walkspeed(player_t *player, float stamina)
{
    if (!player || !player->stats)
        return EXIT_ERROR;
    if (player->stats->stamina + stamina > player->stats->max_stamina) {
        player->stats->stamina = player->stats->max_stamina;
        return EXIT_SUCCESS;
    }
    player->stats->stamina += stamina;
    return EXIT_SUCCESS;
}
