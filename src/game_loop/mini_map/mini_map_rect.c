/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** mini_map_rect
*/

#include "game.h"
#include "mini_map.h"

static void draw_rect_row(rect_params_t *p, int yy)
{
    sfVector2u size;
    int py;
    int xx;
    int px;

    size = sfImage_getSize(p->buffer);
    py = p->y + yy;
    if (py < 0 || py >= (int)size.y)
        return;
    xx = 0;
    while (xx < p->w) {
        px = p->x + xx;
        if (is_pixel_in_bounds(&size, px, py))
            sfImage_setPixel(p->buffer, px, py, p->color);
        xx++;
    }
}

static void draw_filled_rect(rect_params_t *p)
{
    int yy;

    yy = 0;
    while (yy < p->h) {
        draw_rect_row(p, yy);
        yy++;
    }
}

void draw_case_cell(draw_cell_params_t *p)
{
    rect_params_t r;

    r.buffer = p->ctx->buffer;
    r.x = p->ox;
    r.y = p->oy;
    r.w = p->cell;
    r.h = p->cell;
    r.color = p->color;
    draw_filled_rect(&r);
}
