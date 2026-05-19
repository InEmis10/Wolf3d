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

typedef struct sprite_nav_s {
    astar_path_t path;
    float repath_timer;
} sprite_nav_t;

void update_enemy(sprite_t *enemy, game_t *game, float dt);

#endif /* !ENEMY_H_ */
