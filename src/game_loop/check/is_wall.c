/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** is_wall
*/

#include <stdbool.h>
#include "game.h"

bool is_wall(float x, float y, char **map)
{
    float margin = (float)BORDER_SIZE * 0.3f;
    int cx;
    int cy;
    int checks[4][2] = {{(int)(x - margin), (int)y},
        {(int)(x + margin), (int)y}, {(int)x, (int)(y - margin)},
        {(int)x, (int)(y + margin)}
    };

    if (x < BORDER_SIZE || x >= MAP_WIDTH - BORDER_SIZE ||
        y < BORDER_SIZE || y >= MAP_HEIGHT - BORDER_SIZE)
        return true;
    for (int i = 0; i < 4; i++) {
        cx = checks[i][0];
        cy = checks[i][1];
        if (cx < 0 || cx >= MAP_WIDTH || cy < 0 || cy >= MAP_HEIGHT)
            return true;
        if (map[cy][cx] == 1)
            return true;
    }
    return false;
}
