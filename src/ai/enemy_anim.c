/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** enemy_anim implementation
*/

#include "enemy/enemy_anim.h"

static int get_frame_count(anim_state_t state)
{
    switch (state) {
        case ANIM_IDLE:
            return 1;
        case ANIM_WALK:
            return ENEMY_WALK_FRAMES;
        case ANIM_SHOOT:
            return ENEMY_SHOOT_FRAMES;
        case ANIM_DEATH:
            return ENEMY_DEATH_FRAMES;
        default:
            return 1;
    }
}

static float get_fps(anim_state_t state)
{
    switch (state) {
        case ANIM_IDLE:
            return 1.0f;
        case ANIM_WALK:
            return ENEMY_WALK_FPS;
        case ANIM_SHOOT:
            return ENEMY_SHOOT_FPS;
        case ANIM_DEATH:
            return ENEMY_DEATH_FPS;
        default:
            return 1.0f;
    }
}

int enemy_anim_set_state(enemy_anim_t *anim, anim_state_t new_state)
{
    if (!anim)
        return -1;
    if (anim->state == new_state)
        return 0;
    anim->state = new_state;
    anim->frame = 0;
    anim->timer = 0.0f;
    if (new_state == ANIM_DEATH)
        anim->death_done = false;
    if (new_state == ANIM_SHOOT)
        anim->shoot_just_ended = false;
    return 0;
}

static void handle_death_end(enemy_anim_t *anim, int frame_count)
{
    anim->death_done = true;
    anim->frame = frame_count - 1;
}

static void handle_shoot_end(enemy_anim_t *anim)
{
    anim->shoot_just_ended = true;
    anim->frame = 0;
    anim->state = ANIM_IDLE;
}

static void handle_frame_overflow(enemy_anim_t *anim, int frame_count)
{
    static const int loop_start[] = {
        [ANIM_IDLE] = 0,
        [ANIM_WALK] = 1,
        [ANIM_SHOOT] = 0,
        [ANIM_DEATH] = 0,
    };

    if (anim->state == ANIM_DEATH)
        return handle_death_end(anim, frame_count);
    if (anim->state == ANIM_SHOOT)
        return handle_shoot_end(anim);
    anim->frame = loop_start[anim->state];
}

static void advance_frame(enemy_anim_t *anim, float frame_duration)
{
    int frame_count;

    anim->timer -= frame_duration;
    anim->frame++;
    frame_count = get_frame_count(anim->state);
    if (anim->frame >= frame_count)
        handle_frame_overflow(anim, frame_count);
}

void enemy_anim_update(enemy_anim_t *anim, float dt)
{
    float frame_duration;

    if (!anim || anim->death_done)
        return;
    frame_duration = 1.0f / get_fps(anim->state);
    anim->timer += dt;
    if (anim->timer >= frame_duration)
        advance_frame(anim, frame_duration);
}

int enemy_anim_get_rect(anim_state_t state, int frame, sfIntRect *rect)
{
    if (!rect)
        return -1;
    rect->left = (frame % ENEMY_SHEET_COLS) * ENEMY_SPRITE_W;
    rect->top = (state) * ENEMY_SPRITE_H;
    rect->width = ENEMY_SPRITE_W;
    rect->height = ENEMY_SPRITE_H;
    return 0;
}
