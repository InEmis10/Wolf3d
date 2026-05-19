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

static int node_index(int x, int y)
{
    return y * MAP_WIDTH + x;
}

static float heuristic(astar_pos_t *a, astar_pos_t *b)
{
    int dx = abs(a->x - b->x);
    int dy = abs(a->y - b->y);

    return (float)(dx + dy) + (1.414f - 2.0f) * (float)(dx < dy ? dx : dy);
}

static int is_walkable(int x, int y, char **map)
{
    if (x < 0 || x >= MAP_WIDTH || y < 0 || y >= MAP_HEIGHT)
        return 0;
    return map[y][x] == 0;
}

static int diagonal_ok(astar_node_t *cur, int ddx, int ddy, char **map)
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

static void relax_neighbour(astar_ctx_t *ctx, astar_node_t *cur, int d)
{
    static const int dx[8] = {1, -1, 0, 0, 1, -1, 1, -1};
    static const int dy[8] = {0, 0, 1, -1, 1, -1, -1, 1};
    static const float dc[8] = {1, 1, 1, 1, 1.414f, 1.414f, 1.414f, 1.414f};
    int nx = cur->x + dx[d];
    int ny = cur->y + dy[d];
    int nidx;

    if (!is_walkable(nx, ny, ctx->map))
        return;
    if (d >= 4 && !diagonal_ok(cur, dx[d], dy[d], ctx->map))
        return;
    nidx = node_index(nx, ny);
    if (ctx->closed[nidx])
        return;
    update_neighbour(ctx, &ctx->nodes[nidx], cur, cur->g + dc[d]);
}

static void expand_node(astar_ctx_t *ctx, astar_node_t *cur)
{
    int d = 0;

    while (d < 8) {
        relax_neighbour(ctx, cur, d);
        d++;
    }
}

static int run_astar(astar_ctx_t *ctx, astar_path_t *out)
{
    astar_node_t *cur;
    int idx;

    while (ctx->heap_size > 0) {
        cur = astar_heap_pop(ctx->heap, &ctx->heap_size);
        idx = node_index(cur->x, cur->y);
        if (ctx->closed[idx])
            continue;
        ctx->closed[idx] = 1;
        if (cur->x == ctx->goal->x && cur->y == ctx->goal->y)
            return astar_reconstruct_path(cur, out);
        expand_node(ctx, cur);
    }
    return EXIT_SUCCESS;
}

int astar(astar_pos_t *start, astar_pos_t *goal, char **map, astar_path_t *out)
{
    astar_ctx_t ctx;
    astar_node_t *s;
    int result;

    ctx.goal = goal;
    ctx.map = map;
    if (astar_alloc_ctx(&ctx) == EXIT_ERROR)
        return EXIT_ERROR;
    astar_init_nodes(ctx.nodes);
    s = &ctx.nodes[node_index(start->x, start->y)];
    s->g = 0;
    s->f = heuristic(start, goal);
    astar_heap_push(ctx.heap, &ctx.heap_size, s);
    result = run_astar(&ctx, out);
    astar_free_ctx(&ctx);
    return result;
}
