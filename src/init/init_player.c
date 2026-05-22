/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** init_player
*/

#include "game.h"
#include <stdlib.h>

static void init_player_position(player_t *player, map_t *map)
{
    player->x = PLAYER_START_X;
    player->y = PLAYER_START_Y;
    while (is_wall(player->x, player->y, map));
}

static void init_player_direction(player_t *player)
{
    player->dirX = 1;
    player->dirY = 0;
    player->planeX = 0;
    player->planeY = FOV / 100.0f;
}

static void init_player_camera(player_t *player)
{
    player->camDirX = player->dirX;
    player->camDirY = player->dirY;
    player->camPlaneX = player->planeX;
    player->camPlaneY = player->planeY;
}

static void init_player_effects(player_t *player)
{
    player->head_move_effect = 0.0f;
    player->move_effect_phase = 0.0f;
    player->move_effect_amount = 5.0f;
    player->move_effect_speed = 8.0f;
}

static void init_player_cam_smooth(player_t *player)
{
    player->cam_smooth = 6.0f;
    player->cam_back = 0.0f;
    player->cam_back_target = 0.0f;
    player->cam_back_smooth = 10.0f;
}

static void init_player_states(player_t *player)
{
    player->sneak = 0;
    player->light = 0;
    player->gui_id = 1;
}

static int stats_are_valid(player_stat_t *stats)
{
    if (!stats)
        return 0;
    if (stats->max_health <= 0.0f || stats->health <= 0.0f)
        return 0;
    return 1;
}

static void init_player_common(player_t *player)
{
    init_player_direction(player);
    init_player_camera(player);
    init_player_effects(player);
    init_player_cam_smooth(player);
    init_player_states(player);
}

static void ensure_valid_stats(player_t *player)
{
    if (stats_are_valid(player->stats))
        return;
    free(player->stats);
    player->stats = init_stats(player);
}

static player_t *init_fresh_player(map_t *map)
{
    player_t *player;

    player = malloc(sizeof(player_t));
    if (!player)
        return NULL;
    init_player_position(player, map);
    player->stats = init_stats(player);
    return player;
}

player_t *init_player(map_t *map)
{
    player_t *player;

    player = restore_player();
    if (!player)
        player = init_fresh_player(map);
    if (!player)
        return NULL;
    init_player_common(player);
    ensure_valid_stats(player);
    return player;
}
