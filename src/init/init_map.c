/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** init_map
*/

#include "game.h"
#include <stdlib.h>
#include <stdio.h>

static void set_value(char **map, const size_t i, const size_t j)
{
    if (i == 0 || i == MAP_HEIGHT - 1 || j == 0 || j == MAP_WIDTH - 1)
        map[i][j] = 1;
    else
        map[i][j] = 0;
}

static int fallback_map(map_t *map, size_t rows)
{
    size_t cols = MAP_WIDTH;
    FILE *file = fopen("maps/map1.map", "w");

    if (!file) {
        printf("Unable to create map file\n");
        return EXIT_FAILURE;
    }
    for (size_t i = 0; i < rows; i++)
        for (size_t j = 0; j < cols; j++)
            set_value(map->map, i, j);
    map->map[MAP_HEIGHT / 2][MAP_WIDTH / 2] = 1;
    fwrite(&map->cols, sizeof(size_t), 1, file);
    fwrite(&map->rows, sizeof(size_t), 1, file);
    for (size_t i = 0; i < rows; i++)
        for (size_t j = 0; j < cols; j++)
            fwrite(&map->map[i][j], sizeof(char), 1, file);
    fclose(file);
    return EXIT_SUCCESS;
}

static int read_map(map_t *map)
{
    FILE *file = fopen("maps/map1.map", "r");

    if (!map->map || !file) {
        printf("Unable to restore map\n");
        return EXIT_FAILURE;
    }
    fread(&map->cols, sizeof(size_t), 1, file);
    fread(&map->rows, sizeof(size_t), 1, file);
    for (size_t i = 0; i < map->rows; i++)
        for (size_t j = 0; j < map->cols; j++)
            fread(&map->map[i][j], sizeof(char), 1, file);
    fclose(file);
    printf("Map restored\n");
    return EXIT_SUCCESS;
}

char **init_map(void)
{
    size_t rows = MAP_HEIGHT;
    size_t cols = MAP_WIDTH;
    map_t *map = calloc(1, sizeof(map_t));

    map->map = malloc(sizeof(char *) * rows);
    for (size_t i = 0; i < rows; i++)
        map->map[i] = malloc(sizeof(char) * cols);
    map->rows = rows;
    map->cols = cols;
    if (read_map(map))
        fallback_map(map, rows);
    return map->map;
}
