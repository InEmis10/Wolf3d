/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** enemy_def - scalable enemy type definitions
*/

#ifndef ENEMY_DEF_H_
    #define ENEMY_DEF_H_

    #define MAX_ENEMY_TYPES 2

typedef struct {
    const char *name;
    const char *asset_folder;
    float max_health;
    float shoot_damage;
    float shoot_cooldown;
    float move_speed;
    float detect_range;
    float stop_range;
    float lose_range;
} enemy_def_t;

const enemy_def_t *get_enemy_defs(void);

#endif /* !ENEMY_DEF_H_ */
