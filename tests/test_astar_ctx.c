/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** test_astar_ctx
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

typedef struct astar_ctx_s {
    astar_node_t *nodes;
    astar_node_t **heap;
    int *closed;
    int heap_size;
    void *goal;
} astar_ctx_t;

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

int astar_alloc_ctx(astar_ctx_t *ctx, game_t *game);
void astar_free_ctx(astar_ctx_t *ctx);
void astar_init_nodes(astar_node_t *nodes, game_t *game);

static game_t *make_game(int rows, int cols)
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

Test(astar_ctx, alloc_success)
{
    game_t *g = make_game(5, 5);
    astar_ctx_t ctx;
    int ret = astar_alloc_ctx(&ctx, g);
    cr_assert_eq(ret, 0);
    cr_assert_not_null(ctx.nodes);
    cr_assert_not_null(ctx.heap);
    cr_assert_not_null(ctx.closed);
    astar_free_ctx(&ctx);
    free_game_test(g);
}

Test(astar_ctx, heap_size_zero_after_alloc)
{
    game_t *g = make_game(4, 4);
    astar_ctx_t ctx;
    astar_alloc_ctx(&ctx, g);
    cr_assert_eq(ctx.heap_size, 0);
    astar_free_ctx(&ctx);
    free_game_test(g);
}

Test(astar_ctx, init_nodes_sets_g)
{
    game_t *g = make_game(3, 3);
    astar_ctx_t ctx;
    astar_alloc_ctx(&ctx, g);
    astar_init_nodes(ctx.nodes, g);
    cr_assert_float_eq(ctx.nodes[0].g, 1e30f, 1.0f);
    astar_free_ctx(&ctx);
    free_game_test(g);
}
