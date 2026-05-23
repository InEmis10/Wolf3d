/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** weapon_def
*/

#include <stdbool.h>

#ifndef WEAPON_DEF_H_
    #define WEAPON_DEF_H_
    #define MAX_WEAPON_TYPES 2

typedef struct {
    const char *name;
    float max_range;
    float damage;
    float hit_angle;
    bool needs_reload;
} weapon_def_t;

extern const weapon_def_t WEAPON_DEFS[MAX_WEAPON_TYPES];

#endif
