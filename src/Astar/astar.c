/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** astar core
*/

#include "astar.h"
#include "include.h"
#include "game.h"
#include <math.h>
#include <stdlib.h>

static int node_index(size_t x, size_t y, map_t *map)
{
    return y * map->cols + x;
}

static float heuristic(astar_pos_t *a, astar_pos_t *b)
{
    size_t dx = abs(a->x - b->x);
    size_t dy = abs(a->y - b->y);

    return (float)(dx + dy) + (1.414f - 2.0f) * (float)(dx < dy ? dx : dy);
}

static int is_walkable(size_t x, size_t y, map_t *map)
{
    if (x < 0 || x >= map->cols || y < 0 || y >= map->rows)
        return 0;
    return map->map[y][x] == 0;
}

static int diagonal_ok(astar_node_t *cur, int ddx, int ddy, map_t *map)
{
    return is_walkable(cur->x + ddx, cur->y, map)
        && is_walkable(cur->x, cur->y + ddy, map);
}

static void update_neighbour(astar_ctx_t *ctx, astar_node_t *nb,
    astar_node_t *cur, float ng)
{
    astar_pos_t pos;

    if (ng >= nb->g)
        return;
    pos.x = nb->x;
    pos.y = nb->y;
    nb->g = ng;
    nb->f = ng + heuristic(&pos, ctx->goal);
    nb->parent = cur;
    astar_heap_push(ctx->heap, &ctx->heap_size, nb);
}

static void relax_neighbour(astar_ctx_t *ctx, astar_node_t *cur,
    int d, map_t *map)
{
    static const int dx[8] = {1, -1, 0, 0, 1, -1, 1, -1};
    static const int dy[8] = {0, 0, 1, -1, 1, -1, -1, 1};
    static const float dc[8] = {1, 1, 1, 1, 1.414f, 1.414f, 1.414f, 1.414f};
    int nx = cur->x + dx[d];
    int ny = cur->y + dy[d];
    int nidx;

    if (!is_walkable(nx, ny, map))
        return;
    if (d >= 4 && !diagonal_ok(cur, dx[d], dy[d], map))
        return;
    nidx = node_index(nx, ny, map);
    if (ctx->closed[nidx])
        return;
    update_neighbour(ctx, &ctx->nodes[nidx], cur, cur->g + dc[d]);
}

static void expand_node(astar_ctx_t *ctx, astar_node_t *cur, map_t *map)
{
    int d = 0;

    while (d < 8) {
        relax_neighbour(ctx, cur, d, map);
        d++;
    }
}

static int run_astar(astar_ctx_t *ctx, astar_path_t *out, map_t *map)
{
    astar_node_t *cur;
    int idx;

    while (ctx->heap_size > 0) {
        cur = astar_heap_pop(ctx->heap, &ctx->heap_size);
        idx = node_index(cur->x, cur->y, map);
        if (ctx->closed[idx])
            continue;
        ctx->closed[idx] = 1;
        if (cur->x == ctx->goal->x && cur->y == ctx->goal->y)
            return astar_reconstruct_path(cur, out);
        expand_node(ctx, cur, map);
    }
    return EXIT_SUCCESS;
}

int astar(astar_pos_t *start, astar_pos_t *goal,
    game_t *game, astar_path_t *out)
{
    astar_ctx_t ctx;
    astar_node_t *s;
    int result;

    ctx.goal = goal;
    if (astar_alloc_ctx(&ctx, game) == EXIT_ERROR)
        return EXIT_ERROR;
    astar_init_nodes(ctx.nodes, game);
    s = &ctx.nodes[node_index(start->x, start->y, game->map)];
    s->g = 0;
    s->f = heuristic(start, goal);
    astar_heap_push(ctx.heap, &ctx.heap_size, s);
    result = run_astar(&ctx, out, game->map);
    astar_free_ctx(&ctx);
    return result;
}
