/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** test_astar
*/

#include <criterion/criterion.h>
#include <stdlib.h>
#include <string.h>

#define ASTAR_MAX_PATH 256

typedef struct astar_node_s {
    int x;
    int y;
    float g;
    float f;
    struct astar_node_s *parent;
} astar_node_t;

typedef struct {
    int x[ASTAR_MAX_PATH];
    int y[ASTAR_MAX_PATH];
    int len;
    int step;
} astar_path_t;

typedef struct astar_pos_s {
    int x;
    int y;
} astar_pos_t;

typedef struct map_s {
    size_t cols;
    size_t rows;
    char **map;
    size_t player_pos[2];
} map_t;

typedef struct game_s {
    void *player;
    map_t *map;
} game_t;

int astar(astar_pos_t *start, astar_pos_t *goal,
    game_t *game, astar_path_t *out);

static game_t *make_open_game(int rows, int cols)
{
    game_t *g = malloc(sizeof(game_t));
    map_t *m = malloc(sizeof(map_t));

    m->rows = rows;
    m->cols = cols;
    m->map = malloc(sizeof(char *) * rows);
    for (int i = 0; i < rows; i++) {
        m->map[i] = malloc(sizeof(char) * cols);
        memset(m->map[i], 0, cols);
    }
    g->map = m;
    g->player = NULL;
    return g;
}

static void free_game_test(game_t *g)
{
    for (size_t i = 0; i < g->map->rows; i++)
        free(g->map->map[i]);
    free(g->map->map);
    free(g->map);
    free(g);
}

Test(astar, same_start_and_goal)
{
    game_t *g = make_open_game(10, 10);
    astar_pos_t start = {5, 5};
    astar_pos_t goal = {5, 5};
    astar_path_t out = {0};

    int ret = astar(&start, &goal, g, &out);
    cr_assert_eq(ret, 1);
    cr_assert_eq(out.x[0], 5);
    cr_assert_eq(out.y[0], 5);
    free_game_test(g);
}

Test(astar, straight_horizontal_path)
{
    game_t *g = make_open_game(10, 10);
    astar_pos_t start = {1, 1};
    astar_pos_t goal = {4, 1};
    astar_path_t out = {0};

    int ret = astar(&start, &goal, g, &out);
    cr_assert_gt(ret, 0);
    cr_assert_eq(out.x[out.len - 1], 4);
    cr_assert_eq(out.y[out.len - 1], 1);
    free_game_test(g);
}

Test(astar, path_around_wall)
{
    game_t *g = make_open_game(10, 10);

    /* mur vertical en x=3, y=0 a y=4 */
    for (int i = 0; i <= 4; i++)
        g->map->map[i][3] = 1;

    astar_pos_t start = {1, 2};
    astar_pos_t goal = {5, 2};
    astar_path_t out = {0};

    int ret = astar(&start, &goal, g, &out);
    cr_assert_gt(ret, 0);
    cr_assert_eq(out.x[out.len - 1], 5);
    cr_assert_eq(out.y[out.len - 1], 2);
    free_game_test(g);
}

Test(astar, no_path_possible)
{
    game_t *g = make_open_game(10, 10);

    g->map->map[4][5] = 1;
    g->map->map[6][5] = 1;
    g->map->map[5][4] = 1;
    g->map->map[5][6] = 1;
    g->map->map[4][4] = 1;
    g->map->map[4][6] = 1;
    g->map->map[6][4] = 1;
    g->map->map[6][6] = 1;

    astar_pos_t start = {1, 1};
    astar_pos_t goal = {5, 5};
    astar_path_t out = {0};

    int ret = astar(&start, &goal, g, &out);
    cr_assert_eq(ret, 0);
    free_game_test(g);
}
