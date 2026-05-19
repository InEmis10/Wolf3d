/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** is_wall
*/

#include <stdbool.h>
#include "game.h"
#include <math.h>

static bool is_out_of_bounds(float x, float y)
{
    if (x < BORDER_SIZE || x >= MAP_WIDTH - BORDER_SIZE)
        return true;
    if (y < BORDER_SIZE || y >= MAP_HEIGHT - BORDER_SIZE)
        return true;
    return false;
}

static bool check_point(int cx, int cy, char **map)
{
    if (cx < 0 || cx >= MAP_WIDTH || cy < 0 || cy >= MAP_HEIGHT)
        return true;
    return map[cy][cx] == 1;
}

static void fill_checks(float x, float y, float m, int checks[9][2])
{
    int pts[9][2] = {
        {(int)floorf(x), (int)floorf(y)},
        {(int)floorf(x - m), (int)floorf(y)},
        {(int)floorf(x + m), (int)floorf(y)},
        {(int)floorf(x), (int)floorf(y - m)},
        {(int)floorf(x), (int)floorf(y + m)},
        {(int)floorf(x - m), (int)floorf(y - m)},
        {(int)floorf(x + m), (int)floorf(y - m)},
        {(int)floorf(x - m), (int)floorf(y + m)},
        {(int)floorf(x + m), (int)floorf(y + m)},
    };

    for (int i = 0; i < 9; i++) {
        checks[i][0] = pts[i][0];
        checks[i][1] = pts[i][1];
    }
}

bool is_wall(float x, float y, char **map)
{
    float margin = (float)BORDER_SIZE * 0.3f;
    int checks[9][2];

    if (is_out_of_bounds(x, y))
        return true;
    fill_checks(x, y, margin, checks);
    for (int i = 0; i < 9; i++)
        if (check_point(checks[i][0], checks[i][1], map))
            return true;
    return false;
}
