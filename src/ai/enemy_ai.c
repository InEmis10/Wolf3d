/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** enemy_ai - state machine
*/

#include "game.h"
#include "enemy/enemy.h"
#include "enemy/enemy_anim.h"
#include <math.h>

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
    enemy_move_nav(enemy, &game->nav[idx], game, dt);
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
    enemy_shoot(enemy, game, dt);
}

static void update_dead(sprite_t *enemy, float dt)
{
    if (!enemy->death_frames)
        return;
    update_death_frames(enemy->death_frames, dt);
    enemy->texture = get_death_frame(enemy->death_frames);
}

static void dispatch_state(sprite_t *enemy, game_t *game, float dist,
    float dt)
{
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
        case ENEMY_DEAD:
            break;
    }
}

void update_enemy(sprite_t *enemy, game_t *game, float dt)
{
    float dist;

    if (enemy->state == ENEMY_DEAD || enemy->health <= 0.0f) {
        enemy->state = ENEMY_DEAD;
        update_dead(enemy, dt);
        return;
    }
    dist = get_dist(enemy, game->player);
    dispatch_state(enemy, game, dist, dt);
    sync_anim(enemy, dt);
}
