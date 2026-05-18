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
    #define ENEMY_SPEED 2.0f
    #define WAYPOINT_RADIUS 0.3f

typedef struct sprite_nav_s {
    astar_path_t path;
    float repath_timer;
} sprite_nav_t;

void update_enemy(sprite_t *sp, sprite_nav_t *nav, game_t *game, float dt);

#endif /* !ENEMY_H_ */
