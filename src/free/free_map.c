/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** free_map
*/

#include "game.h"
#include <stdlib.h>

void free_map(char **map)
{
    for (size_t i = 0; i < MAP_HEIGHT; i++)
        free(map[i]);
    free(map);
}
