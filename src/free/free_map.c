/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** free_map
*/

#include "game.h"
#include <stdlib.h>

void free_map(map_t *map)
{
    for (size_t i = 0; i < map->rows; i++)
        free(map->map[i]);
    free(map->map);
    free(map);
}
