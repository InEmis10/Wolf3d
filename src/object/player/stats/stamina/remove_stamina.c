/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** remove_health
*/
#include "game.h"
#include "object/player.h"
#include "include.h"

int remove_stamina(player_t *player, float stamina)
{
    if (!player || !player->stats)
        return EXIT_ERROR;
    if (player->stats->stamina - stamina < 0) {
        player->stats->stamina = 0;
        return EXIT_SUCCESS;
    }
    player->stats->stamina -= stamina;
    return EXIT_SUCCESS;
}
