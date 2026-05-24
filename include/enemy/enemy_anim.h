/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** enemy_anim header
*/

#include <SFML/Graphics.h>
#include <stdbool.h>
#include "include.h"

#ifndef ENEMY_ANIM_H_
    #define ENEMY_ANIM_H_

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
    #define ENEMY_MAX_DEATH_IMAGES 5

    #define SHOOT_FRAME_DURATION_0 1.8f
    #define SHOOT_FRAME_DURATION_1 0.15f

    #define DEATH_FPS 6.0f
    #define DEATH_FREEZE_DURATION 2.0f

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

typedef struct walk_frames_s {
    sfImage *images[ENEMY_MAX_WALK_IMAGES];
    int count;
} walk_frames_t;

typedef struct shoot_frames_s {
    sfImage *images[ENEMY_MAX_SHOOT_IMAGES];
    int count;
    int current;
    float timer;
} shoot_frames_t;

typedef struct death_frames_s {
    sfImage *images[ENEMY_MAX_DEATH_IMAGES];
    int count;
    int current;
    float timer;
    float freeze_timer;
    bool anim_done;
    bool done;
} death_frames_t;

int enemy_anim_get_rect(anim_state_t state, int frame, sfIntRect *rect);
void enemy_anim_update(enemy_anim_t *anim, float dt);
int enemy_anim_set_state(enemy_anim_t *anim, anim_state_t new_state);

walk_frames_t *load_walk_frames(const char *folder);
void free_walk_frames(walk_frames_t *wf);
sfImage *get_walk_frame(walk_frames_t *wf, int frame_index);

shoot_frames_t *load_shoot_frames(const char *folder);
void free_shoot_frames(shoot_frames_t *sf);
sfImage *get_shoot_frame(shoot_frames_t *sf);
int update_shoot_frames(shoot_frames_t *sf, float dt);

death_frames_t *load_death_frames(const char *folder);
void free_death_frames(death_frames_t *df);
sfImage *get_death_frame(death_frames_t *df);
int update_death_frames(death_frames_t *df, float dt);
void reset_death_frames(death_frames_t *df);

#endif /* !ENEMY_ANIM_H_ */
