/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** enemy_def - enemy type table
*/

#include "enemy/enemy_def.h"
#include "enemy/enemy_anim.h"
#include "enemy/enemy.h"

const enemy_def_t ENEMY_DEFS[MAX_ENEMY_TYPES] = {
    [0] = {
        .name = "soldier",
        .asset_folder = "assets/sprite/enemy",
        .max_health = 100.0f,
        .shoot_damage = 10.0f,
        .shoot_cooldown = ENEMY_SHOOT_FRAME_INTERVAL,
        .move_speed = ENEMY_SPEED,
        .detect_range = DETECT_RANGE,
        .stop_range = STOP_RANGE,
        .lose_range = LOSE_RANGE,
    },
};
