/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** is_wall
*/

#include <stdbool.h>
#include "game.h"
#include <math.h>

static bool is_out_of_bounds(float x, float y, map_t *map)
{
    if (x < BORDER_SIZE || x >= map->cols - BORDER_SIZE)
        return true;
    if (y < BORDER_SIZE || y >= map->rows - BORDER_SIZE)
        return true;
    return false;
}

static bool check_point(int cx, int cy, map_t *map)
{
    if (cx < 0 || cx >= (int)map->cols || cy < 0 || cy >= (int)map->rows)
        return true;
    return map->map[cy][cx] == 1;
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

bool is_wall(float x, float y, map_t *map)
{
    float margin = (float)BORDER_SIZE * 0.3f;
    int checks[9][2];

    if (is_out_of_bounds(x, y, map))
        return true;
    fill_checks(x, y, margin, checks);
    for (int i = 0; i < 9; i++)
        if (check_point(checks[i][0], checks[i][1], map))
            return true;
    return false;
}
