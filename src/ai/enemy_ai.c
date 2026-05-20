/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** enemy_ai
*/

#include "game.h"
#include "enemy.h"
#include <math.h>

static float get_dist(sprite_t *enemy, player_t *player)
{
    float dx = player->x - enemy->x;
    float dy = player->y - enemy->y;

    return sqrtf(dx * dx + dy * dy);
}

static void enemy_move_toward(sprite_t *enemy, player_t *player,
    char **map, float dt)
{
    float dx = player->x - enemy->x;
    float dy = player->y - enemy->y;
    float len = sqrtf(dx * dx + dy * dy);
    float nx;
    float ny;
    float speed = ENEMY_SPEED * dt;

    if (len == 0)
        return;
    dx /= len;
    dy /= len;
    nx = enemy->x + dx * speed;
    ny = enemy->y + dy * speed;
    if (!is_wall(nx, enemy->y, map))
        enemy->x = nx;
    if (!is_wall(enemy->x, ny, map))
        enemy->y = ny;
}

static void enemy_shoot(sprite_t *enemy, player_t *player, float dt)
{
    enemy->shoot_cooldown -= dt;
    if (enemy->shoot_cooldown > 0)
        return;
    enemy->shoot_cooldown = SHOOT_COOLDOWN;
    remove_health(player, 10.0f);
}

static void update_idle(sprite_t *enemy, float dist)
{
    if (dist < DETECT_RANGE)
        enemy->state = ENEMY_CHASE;
}

static void update_chase(sprite_t *enemy, game_t *game, float dist, float dt)
{
    int idx = (int)(enemy - game->sprites);

    if (dist > LOSE_RANGE) {
        enemy->state = ENEMY_IDLE;
        return;
    }
    if (dist < STOP_RANGE) {
        enemy->state = ENEMY_ATTACK;
        return;
    }
    enemy_move_nav(enemy, &g_nav[idx], game, dt);
}

static void update_attack(sprite_t *enemy, game_t *game, float dist, float dt)
{
    if (dist > LOSE_RANGE) {
        enemy->state = ENEMY_IDLE;
        return;
    }
    if (dist > STOP_RANGE) {
        enemy->state = ENEMY_CHASE;
        return;
    }
    enemy_shoot(enemy, game->player, dt);
}

void update_enemy(sprite_t *enemy, game_t *game, float dt)
{
    float dist = get_dist(enemy, game->player);

    switch (enemy->state) {
        case ENEMY_IDLE:
            update_idle(enemy, dist);
            break;
        case ENEMY_CHASE:
            update_chase(enemy, game, dist, dt);
            break;
        case ENEMY_ATTACK:
            update_attack(enemy, game, dist, dt);
            break;
    }
}
