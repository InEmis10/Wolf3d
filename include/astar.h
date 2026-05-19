/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** Astar header
*/

#ifndef ASTAR_H_
    #define ASTAR_H_
    #define ASTAR_MAX_PATH 256

typedef struct astar_pos_s {
    int x;
    int y;
} astar_pos_t;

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
    astar_pos_t *goal;
    char **map;
} astar_ctx_t;


int astar(astar_pos_t *start, astar_pos_t *goal, char **map,
    astar_path_t *out);
void astar_heap_swap(astar_node_t **heap, int a, int b);
void astar_heap_push(astar_node_t **heap, int *size,
    astar_node_t *node);
void astar_heap_sift_down(astar_node_t **heap, int size, int i);
astar_node_t *astar_heap_pop(astar_node_t **heap, int *size);

int astar_reconstruct_path(astar_node_t *end, astar_path_t *out);

int astar_alloc_ctx(astar_ctx_t *ctx);
void astar_init_nodes(astar_node_t *nodes);
void astar_free_ctx(astar_ctx_t *ctx);

#endif /* !ASTAR_H_ */
