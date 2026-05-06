/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** update_cam
*/

#include "game.h"
#include <math.h>

/* Forward declarations for static helper functions used before their
 * definitions to satisfy C99 (no implicit declarations). */
static void damp_head_effect(game_t *game, float dt);
static void update_cam_back(game_t *game, float dt);
static void smooth_cam_dir(game_t *game, float lerp);
static void smooth_cam_plane(game_t *game, float lerp);
static void smooth_camera(game_t *game, float dt);

int is_player_moving(void)
{
    if (sfKeyboard_isKeyPressed(sfKeyZ))
        return 1;
    if (sfKeyboard_isKeyPressed(sfKeyS))
        return 1;
    if (sfKeyboard_isKeyPressed(sfKeyQ))
        return 1;
    if (sfKeyboard_isKeyPressed(sfKeyD))
        return 1;
    return 0;
}

void update_move_effect(game_t *game, float dt)
{
    game->player->move_effect_phase += game->player->move_effect_speed * dt;
    game->player->head_move_effect = sinf(game->player->move_effect_phase *
        2.0f) * game->player->move_effect_amount;
    game->player->cam_back_target = 0.12f;
    /* while moving, also smooth camera orientation and update back offset */
    {
        float lerp = fminf(1.0f, game->player->cam_smooth * dt);
        smooth_cam_dir(game, lerp);
        smooth_cam_plane(game, lerp);
    }
    update_cam_back(game, dt);
}

static void damp_head_effect(game_t *game, float dt)
{
    float damp;
    float factor;

    damp = 6.0f;
    factor = fminf(1.0f, damp * dt);
    game->player->head_move_effect = game->player->head_move_effect *
        (1.0f - factor);
}

static void update_cam_back(game_t *game, float dt)
{
    float cblerp;

    /* lerp cam_back toward its target (target must be set by caller) */
    cblerp = fminf(1.0f, game->player->cam_back_smooth * dt);
    game->player->cam_back += (game->player->cam_back_target -
        game->player->cam_back) * cblerp;
}

static void smooth_cam_dir(game_t *game, float lerp)
{
    game->player->camDirX += (game->player->dirX - game->player->camDirX) *
        lerp;
    game->player->camDirY += (game->player->dirY - game->player->camDirY) *
        lerp;
}

static void smooth_cam_plane(game_t *game, float lerp)
{
    game->player->camPlaneX += (game->player->planeX -
        game->player->camPlaneX) * lerp;
    game->player->camPlaneY += (game->player->planeY -
        game->player->camPlaneY) * lerp;
}

static void smooth_camera(game_t *game, float dt)
{
    float lerp;

    lerp = fminf(1.0f, game->player->cam_smooth * dt);
    smooth_cam_dir(game, lerp);
    smooth_cam_plane(game, lerp);
}

void handle_idle_state(game_t *game, float dt)
{
    damp_head_effect(game, dt);
    /* when idle, target the back offset to zero then update */
    game->player->cam_back_target = 0.0f;
    update_cam_back(game, dt);
    smooth_camera(game, dt);
}
