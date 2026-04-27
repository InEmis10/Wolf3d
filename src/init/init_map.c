/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** init_map
*/

#include "game.h"
#include <stdlib.h>

void set_value(int **map, const size_t i, const size_t j)
{
    if (i == 0 || i == MAP_HEIGHT - 1 || j == 0 || j == MAP_WIDTH - 1)
        map[i][j] = 1;
    else
        map[i][j] = 0;
}

int **init_map(void)
{
    int **map;
    size_t rows = MAP_HEIGHT;
    size_t cols = MAP_WIDTH;

    map = malloc(sizeof(int *) * rows);
    for (size_t i = 0; i < rows; i++)
        map[i] = malloc(sizeof(int) * cols);
    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++) {
            set_value(map, i, j);
        }
    }
    map[MAP_HEIGHT / 2][MAP_WIDTH / 2] = 1;
    map[2][0] = 0;
    map[18][18] = 3;
    return map;
}
