/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** test_astar_heap
*/

#include <criterion/criterion.h>
#include <stdlib.h>

typedef struct astar_node_s {
    int x;
    int y;
    float g;
    float f;
    struct astar_node_s *parent;
} astar_node_t;

void astar_heap_push(astar_node_t **heap, int *size, astar_node_t *node);
void astar_heap_sift_down(astar_node_t **heap, int size, int i);
astar_node_t *astar_heap_pop(astar_node_t **heap, int *size);

Test(astar_heap, push_single)
{
    astar_node_t **heap = malloc(sizeof(astar_node_t *) * 16);
    astar_node_t *n = malloc(sizeof(astar_node_t));
    int size = 0;

    n->f = 1.0f;
    astar_heap_push(heap, &size, n);
    cr_assert_eq(size, 1);
    cr_assert_eq(heap[0], n);
    free(n);
    free(heap);
}

Test(astar_heap, push_orders_by_f)
{
    astar_node_t **heap = malloc(sizeof(astar_node_t *) * 16);
    astar_node_t *a = malloc(sizeof(astar_node_t));
    astar_node_t *b = malloc(sizeof(astar_node_t));
    int size = 0;

    a->f = 5.0f;
    b->f = 2.0f;
    astar_heap_push(heap, &size, a);
    astar_heap_push(heap, &size, b);
    cr_assert_eq(heap[0], b);
    free(a);
    free(b);
    free(heap);
}

Test(astar_heap, pop_returns_min)
{
    astar_node_t **heap = malloc(sizeof(astar_node_t *) * 16);
    astar_node_t *a = malloc(sizeof(astar_node_t));
    astar_node_t *b = malloc(sizeof(astar_node_t));
    astar_node_t *c = malloc(sizeof(astar_node_t));
    int size = 0;

    a->f = 3.0f; b->f = 1.0f; c->f = 2.0f;
    astar_heap_push(heap, &size, a);
    astar_heap_push(heap, &size, b);
    astar_heap_push(heap, &size, c);
    astar_node_t *top = astar_heap_pop(heap, &size);
    cr_assert_eq(top, b);
    cr_assert_eq(size, 2);
    free(a); free(b); free(c);
    free(heap);
}
