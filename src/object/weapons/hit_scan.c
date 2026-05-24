/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** hit_scan
*/

#include "game.h"
#include "weapon_def.h"
#include "object/player.h"
#include <math.h>

static float get_enemy_screen_angle(game_t *game, sprite_t *sp)
{
    float dx = sp->x - game->player->x;
    float dy = sp->y - game->player->y;
    float dot = dx * game->player->dirX + dy * game->player->dirY;
    float cross = dx * game->player->dirY - dy * game->player->dirX;
    float angle_deg;

    if (dot <= 0)
        return 999.0f;
    angle_deg = fabsf(atan2f(cross, dot) * 180.0f / 3.14159f);
    return angle_deg;
}

static float get_enemy_dist(game_t *game, sprite_t *sp)
{
    float dx = sp->x - game->player->x;
    float dy = sp->y - game->player->y;

    return sqrtf(dx * dx + dy * dy);
}

static int find_best_target(game_t *game, const weapon_def_t *wdef)
{
    float best_dist = 999.0f;
    float dist;
    float angle;
    int best = -1;

    for (int i = 0; i < game->num_sprites; i++) {
        dist = get_enemy_dist(game, &game->sprites[i]);
        if (dist > wdef->max_range)
            continue;
        angle = get_enemy_screen_angle(game, &game->sprites[i]);
        if (angle > wdef->hit_angle)
            continue;
        if (dist < best_dist) {
            best_dist = dist;
            best = i;
        }
    }
    return best;
}

void player_shoot_hitscan(game_t *game)
{
    const weapon_def_t *wdef;
    size_t widx = game->settings->weapon;
    int best;

    if (widx >= MAX_WEAPON_TYPES)
        return;
    if (!game->player || !game->player->stats)
        return;
    wdef = &get_weapon_defs()[widx];
    if (wdef->needs_reload) {
        if (game->player->stats->mag <= 0)
            return;
        game->player->stats->mag--;
    }
    best = find_best_target(game, wdef);
    if (best >= 0) {
        remove_health_enemy(game, &game->sprites[best], wdef->damage);
        game->shoot->hit_flash = FLASH_VISOR_TIME;
    }
}
