/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** test_free
*/

#include <criterion/criterion.h>
#include <stdlib.h>
#include <string.h>

typedef struct map_s {
    size_t cols;
    size_t rows;
    char **map;
    size_t player_pos[2];
} map_t;

typedef struct player_s {
    int gui_id;
    float x; float y;
    float dirX; float dirY;
    float planeX; float planeY;
    float sneak; float light;
    float camDirX; float camDirY;
    float camPlaneX; float camPlaneY;
    float head_move_effect;
    float move_effect_phase;
    float move_effect_amount;
    float move_effect_speed;
    float cam_smooth;
    float cam_back;
    float cam_back_target;
    float cam_back_smooth;
    void *currency;
    void *stats;
    void *settings;
    void *attributes;
} player_t;

void free_map(map_t *map);
void free_player(player_t *player);

static map_t *make_map(int rows, int cols)
{
    map_t *m = malloc(sizeof(map_t));
    m->rows = rows;
    m->cols = cols;
    m->map = malloc(sizeof(char *) * rows);
    for (int i = 0; i < rows; i++)
        m->map[i] = malloc(sizeof(char) * cols);
    return m;
}

Test(free_funcs, free_map_no_crash)
{
    map_t *m = make_map(5, 5);
    free_map(m);
    cr_assert(true);
}

Test(free_funcs, free_player_no_crash)
{
    player_t *p = malloc(sizeof(player_t));
    free_player(p);
    cr_assert(true);
}

Test(free_funcs, free_map_larger)
{
    map_t *m = make_map(20, 20);
    free_map(m);
    cr_assert(true);
}
