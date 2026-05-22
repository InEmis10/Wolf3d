/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** mini_map_render
*/

#include "mini_map.h"
#include "game.h"

static void display_case(game_t *game, size_t i, size_t j)
{
    render_ctx_t *ctx;
    draw_cell_params_t p;
    int cell;
    sfColor color;

    ctx = game->render_ctx;
    if (!ctx || !ctx->buffer || !game->map)
        return;
    cell = MINIMAP_CELL_SIZE;
    p.ctx = ctx;
    p.ox = MINIMAP_MARGIN + (int)j * cell;
    p.oy = MINIMAP_MARGIN + (int)i * cell;
    p.cell = cell;
    if (game->map->map[i][j] != 0)
        color = sfColor_fromRGB(60, 60, 60);
    else
        color = sfColor_fromRGB(200, 200, 200);
    p.color = color;
    draw_case_cell(&p);
}

static void draw_map_grid(game_t *game)
{
    size_t i;
    size_t j;

    i = 0;
    while (i < game->map->rows) {
        j = 0;
        while (j < game->map->cols) {
            display_case(game, i, j);
            j++;
        }
        i++;
    }
}

void display_mini_map(game_t *game)
{
    float cell;
    float cx;
    float cy;

    if (!game || !game->map || !game->render_ctx)
        return;
    draw_map_grid(game);
    cell = MINIMAP_CELL_SIZE;
    cx = MINIMAP_MARGIN + game->player->x * cell;
    cy = MINIMAP_MARGIN + game->player->y * cell;
    draw_player_cone(game, cx, cy);
    draw_player_circle(game, cx, cy);
}
