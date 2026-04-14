/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** is_wall
*/

#include <stdbool.h>
#include "game.h"

#include <stdio.h>

bool is_wall(float x, float y, int **map)
{
    int ix = (int)x;
    int iy = (int)y;

    if (ix < BORDER_SIZE || ix >= MAP_WIDTH - BORDER_SIZE ||
        iy < BORDER_SIZE || iy >= MAP_HEIGHT + BORDER_SIZE)
        return true;
    if (map[ix][iy] == 1) {
        printf("mur\n");
        return true;
    }
    return false;
}
