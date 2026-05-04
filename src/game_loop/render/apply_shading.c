/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** apply_shading
*/

#include <SFML/Graphics.h>
#include "game.h"

static void apply_side_shading(sfColor *color, int side)
{
    if (side == 1) {
        color->r /= 2;
        color->g /= 2;
        color->b /= 2;
    }
}

static void apply_distance_shading(sfColor *color, double perpWallDist,
    float light)
{
    float shade = 1.0 - (perpWallDist / (SHADOW_DIST + light));

    if (shade < 0)
        shade = 0;
    color->r *= shade;
    color->g *= shade;
    color->b *= shade;
}

sfColor apply_shading(sfColor color, int side, double perpWallDist,
    float light)
{
    apply_side_shading(&color, side);
    apply_distance_shading(&color, perpWallDist, light);
    return color;
}
