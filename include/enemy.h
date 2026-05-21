/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** Enemy header
*/

#include "game.h"
#include "astar.h"

#ifndef ENEMY_H_
    #define ENEMY_H_
    #define ENEMY_REPATH_INTERVAL 0.5f
    #define ENEMY_SPEED 1.0f
    #define WAYPOINT_RADIUS 0.3f
    #define DETECT_RANGE 6.0f
    #define STOP_RANGE 2.5f
    #define LOSE_RANGE 9.0f
    #define SHOOT_COOLDOWN 1.2f
    #define MAX_ENEMIES 64

typedef struct sprite_nav_s {
    astar_path_t path;
    float repath_timer;
} sprite_nav_t;

typedef struct {
    float dx;
    float dy;
    float dist;
} vec2_t;

extern sprite_nav_t g_nav[MAX_ENEMIES];

void update_enemy(sprite_t *enemy, game_t *game, float dt);
void init_enemy_nav(void);
void enemy_move_nav(sprite_t *enemy, sprite_nav_t *nav,
    game_t *game, float dt);
void sync_anim(sprite_t *enemy, float dt);
void enemy_shoot(sprite_t *enemy, player_t *player, float dt);
float get_dist(sprite_t *enemy, player_t *player);
void reset_walk_frame(sprite_t *enemy);
void update_walk_frames(sprite_t *enemy, float dt);

#endif /* !ENEMY_H_ */
