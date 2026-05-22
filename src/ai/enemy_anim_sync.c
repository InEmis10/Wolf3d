/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** enemy_anim_sync - animation state drive
*/

#include "game.h"
#include "enemy/enemy.h"
#include "enemy/enemy_anim.h"

static anim_state_t get_anim_target(int state)
{
    static const anim_state_t map[] = {
        [ENEMY_IDLE] = ANIM_IDLE,
        [ENEMY_CHASE] = ANIM_WALK,
        [ENEMY_ATTACK] = ANIM_SHOOT,
        [ENEMY_DEAD] = ANIM_DEATH,
    };

    return map[state];
}

static void sync_shoot_frames(sprite_t *enemy, float dt)
{
    if (!enemy->shoot_frames || enemy->shoot_frames->count == 0)
        return;
    update_shoot_frames(enemy->shoot_frames, dt);
    enemy->texture = get_shoot_frame(enemy->shoot_frames);
}

static void sync_anim_frames(sprite_t *enemy, float dt)
{
    if (enemy->state == ENEMY_CHASE) {
        update_walk_frames(enemy, dt);
        return;
    }
    if (enemy->state == ENEMY_ATTACK) {
        sync_shoot_frames(enemy, dt);
        return;
    }
    reset_walk_frame(enemy);
    enemy_anim_get_rect(enemy->anim.state, enemy->anim.frame,
        &enemy->sheet_rect);
}

void sync_anim(sprite_t *enemy, float dt)
{
    anim_state_t target;

    target = get_anim_target(enemy->state);
    enemy_anim_set_state(&enemy->anim, target);
    enemy_anim_update(&enemy->anim, dt);
    sync_anim_frames(enemy, dt);
}
