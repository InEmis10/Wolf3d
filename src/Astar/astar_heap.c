/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** astar heap (min-heap on f)
*/

#include "astar.h"

void astar_heap_swap(astar_node_t **heap, int a, int b)
{
    astar_node_t *tmp = heap[a];

    heap[a] = heap[b];
    heap[b] = tmp;
}

void astar_heap_push(astar_node_t **heap, int *size, astar_node_t *node)
{
    int i = *size;
    int parent;

    *size += 1;
    parent = (i - 1) / 2;
    heap[i] = node;
    while (i > 0 && heap[parent]->f > heap[i]->f) {
        astar_heap_swap(heap, i, parent);
        i = parent;
        parent = (i - 1) / 2;
    }
}

void astar_heap_sift_down(astar_node_t **heap, int size, int i)
{
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    int smallest = i;

    if (left < size && heap[left]->f < heap[smallest]->f)
        smallest = left;
    if (right < size && heap[right]->f < heap[smallest]->f)
        smallest = right;
    if (smallest != i) {
        astar_heap_swap(heap, i, smallest);
        astar_heap_sift_down(heap, size, smallest);
    }
}

astar_node_t *astar_heap_pop(astar_node_t **heap, int *size)
{
    astar_node_t *top = heap[0];

    --(*size);
    heap[0] = heap[(*size)];
    astar_heap_sift_down(heap, *size, 0);
    return top;
}
