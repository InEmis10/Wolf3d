/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** mini_map_cone
*/

#include "mini_map.h"
#include "game.h"
#include <math.h>

static void calc_bounds(bounds_t *b,
    cone_bounds_params_t *p, sfVector2u *size)
{
    b->minx = (int)(p->cx - p->length);
    b->maxx = (int)(p->cx + p->length);
    b->miny = (int)(p->cy - p->length);
    b->maxy = (int)(p->cy + p->length);
    if (b->minx < 0)
        b->minx = 0;
    if (b->miny < 0)
        b->miny = 0;
    if (b->maxx >= (int)size->x)
        b->maxx = (int)size->x - 1;
    if (b->maxy >= (int)size->y)
        b->maxy = (int)size->y - 1;
}

static int check_pixel(cone_check_t *c, cone_params_t *p, int x, int y)
{
    c->vx = x + 0.5f - p->cx;
    c->vy = y + 0.5f - p->cy;
    c->d2 = c->vx * c->vx + c->vy * c->vy;
    if (c->d2 <= 0.0001f)
        return 0;
    c->d = sqrtf(c->d2);
    c->dot = (c->vx * p->dirX + c->vy * p->dirY) / c->d;
    return 1;
}

static void draw_cone_row(cone_params_t *p, bounds_t *b, int y)
{
    int x = b->minx;
    cone_check_t c;

    while (x <= b->maxx) {
        if (!check_pixel(&c, p, x, y)) {
            x++;
            continue;
        }
        if (c.d2 > p->length * p->length) {
            x++;
            continue;
        }
        if (c.dot >= p->cos_thresh)
            sfImage_setPixel(p->buffer, x, y, p->color);
        x++;
    }
}

static void draw_cone(cone_params_t *p)
{
    bounds_t b;
    sfVector2u size = sfImage_getSize(p->buffer);
    cone_bounds_params_t bp = {.cx = p->cx, .cy = p->cy, .length = p->length};
    int y;

    calc_bounds(&b, &bp, &size);
    y = b.miny;
    while (y <= b.maxy) {
        draw_cone_row(p, &b, y);
        y++;
    }
}

void draw_player_cone(game_t *game, float cx, float cy)
{
    render_ctx_t *ctx = game->render_ctx;
    cone_params_t p = {
        .buffer = ctx->buffer,
        .cx = cx,
        .cy = cy,
        .dirX = game->player->dirX,
        .dirY = game->player->dirY,
        .length = MINIMAP_CELL_SIZE * 4.0f,
        .cos_thresh = cosf((FOV / 2.0f) * (3.14159f / 180.0f)),
        .color = sfColor_fromRGBA(0, 100, 255, 120),
    };

    draw_cone(&p);
}
