/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** add_max_health
*/
#include "game.h"
#include "object/player.h"
#include "include.h"

int add_max_stamina(player_t *player, float max_stamina, bool is_set_stamina)
{
    if (!player || !player->stats)
        return EXIT_ERROR;
    player->stats->max_stamina += max_stamina;
    if (is_set_stamina)
        player->stats->stamina = max_stamina;
    return EXIT_SUCCESS;
}
