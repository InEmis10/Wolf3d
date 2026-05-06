/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** mini_map_utils
*/

#include "mini_map.h"

int is_pixel_in_bounds(sfVector2u *size, int px, int py)
{
    if (px < 0 || px >= (int)size->x)
        return 0;
    if (py < 0 || py >= (int)size->y)
        return 0;
    return 1;
}
