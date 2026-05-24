/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** update
*/

#include "game.h"
#include "enemy/enemy.h"
#include "score.h"

static void update_enemies(game_t *game, float dt)
{
    for (int i = 0; i < game->num_sprites; i++)
        update_enemy(&game->sprites[i], game, dt);
}

void update(game_t *game, float dt)
{
    float moveSpeed = PLAYER_STEP * dt;
    float rotSpeed = CAMERA_ROT_SPEED * dt;
    int moving = is_player_moving() && !game->earthquake;

    handle_player_controls(game, moveSpeed, rotSpeed);
    animate_shoot(game);
    earthquake(game);
    update_enemies(game, dt);
    update_respawn(game, dt);
    if (game->running)
        score_update_time(game, dt);
    if (moving)
        update_move_effect(game, dt);
    else
        handle_idle_state(game, dt);
}
