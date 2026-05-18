/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** update
*/

#include "game.h"
#include "enemy.h"

static sprite_nav_t g_nav[MAX_SPRITES];

static void update_enemies(game_t *game, float dt)
{
    int i = 0;

    while (i < game->num_sprites) {
        update_enemy(&game->sprites[i], &g_nav[i], game, dt);
        i++;
    }
}

void update(game_t *game, float dt)
{
    float moveSpeed = PLAYER_STEP * dt;
    float rotSpeed = CAMERA_ROT_SPEED * dt;
    int moving = is_player_moving();

    handle_player_controls(game, moveSpeed, rotSpeed);
    animate_shoot(game);
    if (moving)
        update_move_effect(game, dt);
    else
        handle_idle_state(game, dt);
    update_enemies(game, dt);
}
