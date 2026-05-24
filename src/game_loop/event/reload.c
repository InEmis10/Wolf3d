/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** reload
*/

#include "game.h"
#include "object/player.h"
#include "weapon_def.h"

void reload_weapon(game_t *game)
{
    player_stat_t *stats = NULL;
    const weapon_def_t *wdef = NULL;
    int needed;

    if (!game || !game->player || !game->player->stats)
        return;
    wdef = &get_weapon_defs()[game->settings->weapon];
    if (!wdef->needs_reload)
        return;
    stats = game->player->stats;
    if (stats->mag == DEFAULT_MAG_SIZE)
        return;
    needed = DEFAULT_MAG_SIZE - stats->mag;
    if (stats->ammo <= 0)
        return;
    if (stats->ammo < needed)
        return;
    stats->ammo -= needed;
    stats->mag = DEFAULT_MAG_SIZE;
    sfMusic_play(game->shoot->reload);
}
