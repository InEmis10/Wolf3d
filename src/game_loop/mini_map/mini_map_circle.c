/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** mini_map_circle
*/

#include "mini_map.h"
#include "game.h"
#include <math.h>

static void draw_circle_row(circle_params_t *p, int dy)
{
    sfVector2u size;
    int py;
    int dx_max;
    int dx;
    int px;

    size = sfImage_getSize(p->buffer);
    py = p->cy + dy;
    if (py < 0 || py >= (int)size.y)
        return;
    dx_max = (int)sqrt((double)(p->radius * p->radius - dy * dy));
    dx = -dx_max;
    while (dx <= dx_max) {
        px = p->cx + dx;
        if (is_pixel_in_bounds(&size, px, py))
            sfImage_setPixel(p->buffer, px, py, p->color);
        dx++;
    }
}

static void draw_filled_circle(circle_params_t *p)
{
    int dy;

    dy = -p->radius;
    while (dy <= p->radius) {
        draw_circle_row(p, dy);
        dy++;
    }
}

void draw_player_circle(game_t *game, float cx, float cy)
{
    circle_params_t p;
    render_ctx_t *ctx;
    int pr;

    ctx = game->render_ctx;
    pr = (int)fmaxf(2.0f, (float)MINIMAP_CELL_SIZE * 0.6f);
    p.buffer = ctx->buffer;
    p.cx = (int)roundf(cx);
    p.cy = (int)roundf(cy);
    p.radius = pr;
    p.color = sfColor_fromRGB(0, 120, 255);
    draw_filled_circle(&p);
}
