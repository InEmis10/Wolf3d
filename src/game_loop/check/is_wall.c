/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** is_wall
*/

#include <stdbool.h>

#include <stdio.h>

bool is_wall(int x, int y, int **map)
{
    if (map[x][y] == 1) {
        printf("mur\n");
        return true;
    }
    return false;
}
