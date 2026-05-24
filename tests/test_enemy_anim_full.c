/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** test_enemy_anim_full
*/

#include <criterion/criterion.h>
#include <stdlib.h>
#include <stdbool.h>
#include <SFML/Graphics.h>

#define ENEMY_SPRITE_W 67
#define ENEMY_SPRITE_H 78
#define ENEMY_SHEET_COLS 8
#define ENEMY_WALK_FRAMES 5
#define ENEMY_WALK_FPS 8.0f
#define ENEMY_SHOOT_FRAMES 5
#define ENEMY_SHOOT_FPS 10.0f
#define ENEMY_DEATH_FRAMES 6
#define ENEMY_DEATH_FPS 6.0f
#define ENEMY_MAX_WALK_IMAGES 5
#define ENEMY_MAX_SHOOT_IMAGES 2
#define SHOOT_FRAME_DURATION_0 1.8f
#define SHOOT_FRAME_DURATION_1 0.15f

typedef enum {
    ANIM_IDLE = 0,
    ANIM_WALK = 1,
    ANIM_SHOOT = 2,
    ANIM_DEATH = 3,
} anim_state_t;

typedef struct enemy_anim_s {
    anim_state_t state;
    int frame;
    float timer;
    bool death_done;
    bool shoot_just_ended;
} enemy_anim_t;

int enemy_anim_set_state(enemy_anim_t *anim, anim_state_t new_state);
void enemy_anim_update(enemy_anim_t *anim, float dt);
int enemy_anim_get_rect(anim_state_t state, int frame, sfIntRect *rect);

static enemy_anim_t *make_anim(anim_state_t state)
{
    enemy_anim_t *anim = malloc(sizeof(enemy_anim_t));
    anim->state = state;
    anim->frame = 0;
    anim->timer = 0.0f;
    anim->death_done = false;
    anim->shoot_just_ended = false;
    return anim;
}

Test(enemy_anim_full, set_state_death_resets_flag)
{
    enemy_anim_t *anim = make_anim(ANIM_IDLE);
    anim->death_done = true;
    enemy_anim_set_state(anim, ANIM_DEATH);
    cr_assert_eq(anim->death_done, false);
    free(anim);
}

Test(enemy_anim_full, set_state_shoot_resets_flag)
{
    enemy_anim_t *anim = make_anim(ANIM_IDLE);
    anim->shoot_just_ended = true;
    enemy_anim_set_state(anim, ANIM_SHOOT);
    cr_assert_eq(anim->shoot_just_ended, false);
    free(anim);
}

Test(enemy_anim_full, update_advances_frame_walk)
{
    enemy_anim_t *anim = make_anim(ANIM_WALK);
    enemy_anim_update(anim, 0.13f);
    cr_assert_eq(anim->frame, 1);
    free(anim);
}

Test(enemy_anim_full, update_death_ends)
{
    enemy_anim_t *anim = make_anim(ANIM_DEATH);
    anim->frame = 5;
    anim->timer = 0.0f;
    enemy_anim_update(anim, 0.2f);
    cr_assert_eq(anim->death_done, true);
    free(anim);
}

Test(enemy_anim_full, update_shoot_ends_to_idle)
{
    enemy_anim_t *anim = make_anim(ANIM_SHOOT);
    anim->frame = 4;
    enemy_anim_update(anim, 0.11f);
    cr_assert_eq(anim->state, ANIM_IDLE);
    free(anim);
}

Test(enemy_anim_full, get_rect_frame_offset)
{
    sfIntRect rect = {0, 0, 0, 0};
    enemy_anim_get_rect(ANIM_IDLE, 2, &rect);
    cr_assert_eq(rect.left, 2 * ENEMY_SPRITE_W);
}

Test(enemy_anim_full, get_rect_death_row)
{
    sfIntRect rect = {0, 0, 0, 0};
    enemy_anim_get_rect(ANIM_DEATH, 0, &rect);
    cr_assert_eq(rect.top, ENEMY_SPRITE_H * ANIM_DEATH);
}
