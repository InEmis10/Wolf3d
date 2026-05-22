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

player_t *init_player(map_t *map)
{
    player_t *player = restore_player();

    if (!player) {
        player = malloc(sizeof(player_t));
        init_player_position(player, map);
        init_player_direction(player);
        init_player_camera(player);
        init_player_effects(player);
        init_player_cam_smooth(player);
        init_stats(player);
        init_player_states(player);
    } else {
        init_player_direction(player);
        init_player_camera(player);
        init_player_effects(player);
        init_player_states(player);
    }
    return player;
}
