/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** update_cam
*/

#include "game.h"
#include <math.h>

int is_player_moving(void)
{
    if (sfKeyboard_isKeyPressed(sfKeyZ))
        return true;
    if (sfKeyboard_isKeyPressed(sfKeyS))
        return true;
    if (sfKeyboard_isKeyPressed(sfKeyQ))
        return true;
    if (sfKeyboard_isKeyPressed(sfKeyD))
        return true;
    if (sfJoystick_getAxisPosition(0, sfJoystickY) > DEAD_ZONE ||
        sfJoystick_getAxisPosition(0, sfJoystickY) < - DEAD_ZONE)
        return true;
    if (sfJoystick_getAxisPosition(0, sfJoystickX) > DEAD_ZONE ||
        sfJoystick_getAxisPosition(0, sfJoystickX) < - DEAD_ZONE)
        return true;
    if (sfJoystick_getAxisPosition(0, sfJoystickU) > DEAD_ZONE ||
        sfJoystick_getAxisPosition(0, sfJoystickU) < - DEAD_ZONE)
        return true;
    return false;
}

void update_move_effect(game_t *game, float dt)
{
    float lerp = 0.0f;

    game->player->move_effect_phase += game->player->move_effect_speed * dt;
    game->player->head_move_effect = sinf(game->player->move_effect_phase *
        2.0f) * game->player->move_effect_amount;
    game->player->cam_back_target = 0.12f;
    lerp = fminf(1.0f, game->player->cam_smooth * dt);
    smooth_cam_dir(game, lerp);
    smooth_cam_plane(game, lerp);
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

void update_cam_back(game_t *game, float dt)
{
    float cblerp;

    cblerp = fminf(1.0f, game->player->cam_back_smooth * dt);
    game->player->cam_back += (game->player->cam_back_target -
        game->player->cam_back) * cblerp;
}

static void smooth_camera(game_t *game, float dt)
{
    float lerp;

    if (!game->settings->cam_smooth)
        game->player->cam_smooth = 100.0f;
    else
        game->player->cam_smooth = 6.0f;
    lerp = fminf(1.0f, game->player->cam_smooth * dt);
    smooth_cam_dir(game, lerp);
    smooth_cam_plane(game, lerp);
}

void handle_idle_state(game_t *game, float dt)
{
    if (game->earthquake) {
        update_move_effect(game, 30);
    }
    damp_head_effect(game, dt);
    game->player->cam_back_target = 0.0f;
    update_cam_back(game, dt);
    smooth_camera(game, dt);
}
