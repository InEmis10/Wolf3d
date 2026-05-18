/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** astar path reconstruction
*/

#include "astar.h"

static int count_path_len(astar_node_t *end)
{
    int len = 0;
    astar_node_t *cur = end;

    while (cur) {
        len++;
        cur = cur->parent;
    }
    return len > ASTAR_MAX_PATH ? ASTAR_MAX_PATH : len;
}

static void fill_path(astar_path_t *out, astar_node_t *end, int len)
{
    astar_node_t *cur = end;
    int i = len - 1;

    while (i >= 0 && cur) {
        out->x[i] = cur->x;
        out->y[i] = cur->y;
        cur = cur->parent;
        i--;
    }
    out->step = 0;
}

int astar_reconstruct_path(astar_node_t *end, astar_path_t *out)
{
    int len = count_path_len(end);

    out->len = len;
    fill_path(out, end, len);
    return len;
}
