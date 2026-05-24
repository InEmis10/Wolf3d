/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** weapon_def
*/

#include "weapon_def.h"

const weapon_def_t *get_weapon_defs(void)
{
    static const weapon_def_t defs[MAX_WEAPON_TYPES] = {
        [0] = {.name = "knife", .max_range = 1.0f,
            .damage = 50.0f, .hit_angle = 40.0f, .needs_reload = false},
        [1] = {.name = "pistol", .max_range = 10.0f,
            .damage = 25.0f, .hit_angle = 5.0f, .needs_reload = true},
    };

    return defs;
}
