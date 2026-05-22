/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** astar context alloc / init / free
*/

#include "astar.h"
#include "include.h"
#include "game.h"
#include <stdlib.h>

static int node_index(int x, int y, game_t *game)
{
    return y * game->map->cols + x;
}

static void zero_array(int *arr, int size)
{
    int i = 0;

    while (i < size) {
        arr[i] = 0;
        i++;
    }
}

void astar_free_ctx(astar_ctx_t *ctx)
{
    free(ctx->nodes);
    free(ctx->heap);
    free(ctx->closed);
}

static void init_node(astar_node_t *n, int x, int y)
{
    n->x = x;
    n->y = y;
    n->g = 1e30f;
    n->parent = NULL;
}

void astar_init_nodes(astar_node_t *nodes, game_t *game)
{
    size_t x;
    size_t y;

    for (y = 0; y < game->map->rows; y++) {
        for (x = 0; x < game->map->cols; x++)
            init_node(&nodes[node_index(x, y, game)], x, y);
    }
}

int astar_alloc_ctx(astar_ctx_t *ctx, game_t *game)
{
    int total = game->map->cols * game->map->rows;

    ctx->nodes = malloc(total * sizeof(astar_node_t));
    ctx->heap = malloc(total * sizeof(astar_node_t *));
    ctx->closed = malloc(total * sizeof(int));
    ctx->heap_size = 0;
    if (!ctx->nodes || !ctx->heap || !ctx->closed) {
        astar_free_ctx(ctx);
        return EXIT_ERROR;
    }
    zero_array(ctx->closed, total);
    return EXIT_SUCCESS;
}
