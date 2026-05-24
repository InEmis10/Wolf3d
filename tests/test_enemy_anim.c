/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** test_enemy_anim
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

static enemy_anim_t *make_anim(void)
{
    enemy_anim_t *anim = malloc(sizeof(enemy_anim_t));
    anim->state = ANIM_IDLE;
    anim->frame = 0;
    anim->timer = 0.0f;
    anim->death_done = false;
    anim->shoot_just_ended = false;
    return anim;
}

/* enemy_anim_set_state */
Test(enemy_anim, set_state_changes_state)
{
    enemy_anim_t *anim = make_anim();
    int ret = enemy_anim_set_state(anim, ANIM_WALK);
    cr_assert_eq(ret, 0);
    cr_assert_eq(anim->state, ANIM_WALK);
    free(anim);
}

Test(enemy_anim, set_state_same_no_reset)
{
    enemy_anim_t *anim = make_anim();
    anim->frame = 3;
    int ret = enemy_anim_set_state(anim, ANIM_IDLE);
    cr_assert_eq(ret, 0);
    cr_assert_eq(anim->frame, 3);
    free(anim);
}

Test(enemy_anim, set_state_null)
{
    int ret = enemy_anim_set_state(NULL, ANIM_WALK);
    cr_assert_eq(ret, -1);
}

/* enemy_anim_get_rect */
Test(enemy_anim, get_rect_idle)
{
    sfIntRect rect = {0, 0, 0, 0};
    int ret = enemy_anim_get_rect(ANIM_IDLE, 0, &rect);
    cr_assert_eq(ret, 0);
    cr_assert_eq(rect.left, 0);
    cr_assert_eq(rect.top, 0);
    cr_assert_eq(rect.width, ENEMY_SPRITE_W);
    cr_assert_eq(rect.height, ENEMY_SPRITE_H);
}

Test(enemy_anim, get_rect_walk_row)
{
    sfIntRect rect = {0, 0, 0, 0};
    int ret = enemy_anim_get_rect(ANIM_WALK, 0, &rect);
    cr_assert_eq(ret, 0);
    cr_assert_eq(rect.top, ENEMY_SPRITE_H * ANIM_WALK);
}

Test(enemy_anim, get_rect_null)
{
    int ret = enemy_anim_get_rect(ANIM_IDLE, 0, NULL);
    cr_assert_eq(ret, -1);
}

/* enemy_anim_update */
Test(enemy_anim, update_null_no_crash)
{
    enemy_anim_update(NULL, 0.1f);
    cr_assert(true);
}

Test(enemy_anim, update_death_done_no_advance)
{
    enemy_anim_t *anim = make_anim();
    anim->state = ANIM_DEATH;
    anim->death_done = true;
    anim->frame = 2;
    enemy_anim_update(anim, 1.0f);
    cr_assert_eq(anim->frame, 2);
    free(anim);
}

Test(enemy_anim, update_advances_timer)
{
    enemy_anim_t *anim = make_anim();
    anim->state = ANIM_WALK;
    enemy_anim_update(anim, 0.05f);
    cr_assert_float_eq(anim->timer, 0.05f, 0.001f);
    free(anim);
}
