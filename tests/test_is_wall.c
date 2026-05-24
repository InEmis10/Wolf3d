/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** test_is_wall
*/

#include <criterion/criterion.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define BORDER_SIZE 1.4

typedef struct map_s {
    size_t cols;
    size_t rows;
    char **map;
    size_t player_pos[2];
} map_t;

bool is_wall(float x, float y, map_t *map);

static map_t *make_map(int rows, int cols)
{
    map_t *m = malloc(sizeof(map_t));
    m->rows = rows;
    m->cols = cols;
    m->map = malloc(sizeof(char *) * rows);
    for (int i = 0; i < rows; i++) {
        m->map[i] = malloc(sizeof(char) * cols);
        memset(m->map[i], 0, cols);
        m->map[i][0] = 1;
        m->map[i][cols - 1] = 1;
    }
    memset(m->map[0], 1, cols);
    memset(m->map[rows - 1], 1, cols);
    return m;
}

static void free_map_test(map_t *m)
{
    for (size_t i = 0; i < m->rows; i++)
        free(m->map[i]);
    free(m->map);
    free(m);
}

Test(is_wall, center_is_not_wall)
{
    map_t *m = make_map(10, 10);
    cr_assert_not(is_wall(5.0f, 5.0f, m));
    free_map_test(m);
}

Test(is_wall, border_is_wall)
{
    map_t *m = make_map(10, 10);
    cr_assert(is_wall(0.5f, 5.0f, m));
    free_map_test(m);
}

Test(is_wall, out_of_bounds_is_wall)
{
    map_t *m = make_map(10, 10);
    cr_assert(is_wall(-1.0f, 5.0f, m));
    free_map_test(m);
}
