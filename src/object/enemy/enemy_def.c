/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** enemy_def - enemy type table
*/

#include "enemy/enemy_def.h"

const enemy_def_t ENEMY_DEFS[MAX_ENEMY_TYPES] = {
    [0] = {
        .name = "soldier",
        .asset_folder = "assets/sprite/enemy",
        .max_health = 100.0f,
        .shoot_damage = 10.0f,
        .shoot_cooldown = 1.0f,
        .move_speed = 1.5f,
        .detect_range = 6.0f,
        .stop_range = 2.5f,
        .lose_range = 9.0f,
    },
};
