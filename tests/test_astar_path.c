/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** test_astar_path
*/

#include <criterion/criterion.h>
#include <stdlib.h>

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

int astar_reconstruct_path(astar_node_t *end, astar_path_t *out);

Test(astar_path, single_node)
{
    astar_node_t *n = malloc(sizeof(astar_node_t));
    astar_path_t out = {0};

    n->x = 3; n->y = 4; n->parent = NULL;
    int len = astar_reconstruct_path(n, &out);
    cr_assert_eq(len, 1);
    cr_assert_eq(out.x[0], 3);
    cr_assert_eq(out.y[0], 4);
    cr_assert_eq(out.step, 0);
    free(n);
}

Test(astar_path, two_nodes)
{
    astar_node_t *a = malloc(sizeof(astar_node_t));
    astar_node_t *b = malloc(sizeof(astar_node_t));
    astar_path_t out = {0};

    a->x = 1; a->y = 1; a->parent = NULL;
    b->x = 2; b->y = 2; b->parent = a;
    int len = astar_reconstruct_path(b, &out);
    cr_assert_eq(len, 2);
    cr_assert_eq(out.x[0], 1);
    cr_assert_eq(out.x[1], 2);
    free(a); free(b);
}

Test(astar_path, three_nodes)
{
    astar_node_t *a = malloc(sizeof(astar_node_t));
    astar_node_t *b = malloc(sizeof(astar_node_t));
    astar_node_t *c = malloc(sizeof(astar_node_t));
    astar_path_t out = {0};

    a->x = 0; a->y = 0; a->parent = NULL;
    b->x = 1; b->y = 0; b->parent = a;
    c->x = 2; c->y = 0; c->parent = b;
    int len = astar_reconstruct_path(c, &out);
    cr_assert_eq(len, 3);
    cr_assert_eq(out.x[2], 2);
    free(a); free(b); free(c);
}
