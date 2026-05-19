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

int remove_max_stamina(player_t *player, float max_stamina,
    bool is_set_stamina)
{
    if (!player || !player->stats)
        return EXIT_ERROR;
    if (max_stamina <= 0.0f) {
        player->stats->max_stamina = DEFAULT_MAX_STAMINA;
        printf("max_health must be > 0 : max_health set to default !!");
    } else
        player->stats->max_stamina -= max_stamina;
    if (is_set_stamina)
        player->stats->stamina = max_stamina;
    return EXIT_SUCCESS;
}
