/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** set_health
*/
#include "game.h"
#include "object/player.h"
#include "include.h"

int set_stamina(player_t *player, float stamina)
{
    if (!player || !player->stats)
        return EXIT_ERROR;
    player->stats->stamina = stamina;
    return EXIT_SUCCESS;
}
