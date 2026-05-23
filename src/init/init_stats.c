/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** init_stats
*/

#include <stddef.h>
#include "game.h"
#include <stdlib.h>
#include "object/player.h"

static player_stat_t *init_default_stats(player_t *player)
{
    player_stat_t *stats = NULL;

    if (!player)
        return NULL;
    stats = malloc(sizeof(player_stat_t));
    if (!stats)
        return NULL;
    stats->max_armor = DEFAULT_MAX_ARMOR;
    stats->max_health = DEFAULT_MAX_HEALTH;
    stats->max_stamina = DEFAULT_MAX_STAMINA;
    stats->armor = stats->max_armor;
    stats->health = stats->max_health;
    stats->stamina = stats->max_stamina;
    stats->ammo = DEFAULT_MAX_AMMO;
    stats->mag = DEFAULT_MAG_SIZE;
    return stats;
}

//Need impl load from save else load default !!!
player_stat_t *init_stats(player_t *player)
{
    player_stat_t *stats = NULL;

    if (!player)
        return NULL;
    stats = init_default_stats(player);
    return stats;
}
