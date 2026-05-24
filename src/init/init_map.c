/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** init_map
*/

#include "game.h"
#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>
#include <string.h>

static void set_value(char **map, const size_t i, const size_t j)
{
    if (i == 0 || i == DEFAULT_MAP_HEIGHT - 1
        || j == 0 || j == DEFAULT_MAP_WIDTH - 1)
        map[i][j] = 2;
    else
        map[i][j] = 0;
}

static void create_new_map(FILE *file, size_t rows, size_t cols, map_t *map)
{
    char return_line = '\n';
    char *rows_s = malloc(sizeof(char) * map->rows);
    char *cols_s = malloc(sizeof(char) * map->cols);

    map->map[DEFAULT_MAP_HEIGHT / 2][DEFAULT_MAP_WIDTH / 2] = 2;
    sprintf(rows_s, "%zu\n", map->rows);
    sprintf(cols_s, "%zu\n", map->cols);
    fwrite(rows_s, sizeof(char), strlen(rows_s), file);
    fwrite(cols_s, sizeof(char), strlen(cols_s), file);
    for (size_t i = 0; i < rows; i++) {
        for (size_t j = 0; j < cols; j++){
            map->map[i][j] += '0';
            fwrite(&map->map[i][j], sizeof(char), 1, file);
            map->map[i][j] -= '0';
        }
        fwrite(&return_line, sizeof(char), 1, file);
    }
    fclose(file);
}

static int fallback_map(map_t *map)
{
    size_t cols = DEFAULT_MAP_WIDTH;
    size_t rows = DEFAULT_MAP_HEIGHT;
    FILE *file = fopen(".save/maps/map1.map", "w");

    if (!file) {
        printf("Unable to create map file\n");
        return EXIT_FAILURE;
    }
    for (size_t i = 0; i < rows; i++)
        for (size_t j = 0; j < cols; j++)
            set_value(map->map, i, j);
    map->rows = rows;
    map->cols = cols;
    create_new_map(file, rows, cols, map);
    return EXIT_SUCCESS;
}

static int rerror(char *msg)
{
    printf("%s\n", msg);
    return EXIT_ERROR;
}

static int line(map_t *map, int i, FILE *file)
{
    size_t j = 0;

    for (; j < map->cols; j++) {
        fread(&map->map[i][j], sizeof(char), 1, file);
        map->map[i][j] -= '0';
    }
    if (j != map->cols)
        return rerror("Incorrect size");
    return EXIT_SUCCESS;
}

static int check_file(game_t *game, FILE *file)
{
    for (int i = 0; game->argv[i] && game->argv[i]; i++)
        if (!strcmp(game->argv[i], "-m")){
            fclose(file);
            file = fopen(game->argv[i + 1], "r");
            printf("Map loaded : %s\n", game->argv[i + 1]);
        }
    if (!file)
        return EXIT_ERROR;
    return EXIT_SUCCESS;
}

static int read_map(map_t *map, game_t *game)
{
    FILE *file = fopen(".save/maps/map1.map", "r");
    size_t len = 0;
    char *rows_s = NULL;
    char *cols_s = NULL;

    if (!map->map || !file || check_file(game, file))
        return printf("Unable to restore map\n") > 0 ? EXIT_FAILURE : 84;
    getline(&rows_s, &len, file);
    getline(&cols_s, &len, file);
    map->cols = atoi(cols_s);
    map->rows = atoi(rows_s);
    for (len = 0; len < map->rows; len++){
        if (line(map, len, file))
            return EXIT_ERROR;
        fseek(file, 1, SEEK_CUR);
    }
    if (len != map->cols)
        return rerror("Incorrect size");
    fclose(file);
    return printf("Map restored\n") > 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}

map_t *init_map(game_t *game)
{
    size_t rows = MAX_MAP_HEIGHT;
    size_t cols = MAX_MAP_WIDTH;
    map_t *map = calloc(1, sizeof(map_t));

    map->map = malloc(sizeof(char *) * rows);
    for (size_t i = 0; i < rows; i++)
        map->map[i] = malloc(sizeof(char) * cols);
    map->rows = rows;
    map->cols = cols;
    mkdir(".save", 0775);
    mkdir(".save/maps", 0775);
    if (read_map(map, game))
        fallback_map(map);
    return map;
}
