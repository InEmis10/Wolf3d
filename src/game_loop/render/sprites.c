/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** sprites
*/

#include <SFML/Graphics.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "game.h"
#include "render.h"

static int is_valid_sprite(sprite_t sp, sprite_proj_t *p)
{
    sfVector2u size;

    if (!sp.texture || p->height <= 0 || p->width <= 0)
        return 0;
    size = sfImage_getSize(sp.texture);
    if (size.x == 0 || size.y == 0)
        return 0;
    return 1;
}

static int compute_tex(int *tex, sprite_proj_t *p,
    sfVector2u size, int stripe)
{
    int tex_x;
    int tex_y;

    tex_y = ((tex[0] * size.y) / p->height) / 256;
    tex_x = (int)(256 * (stripe - p->start_x)
        * size.x / p->width) / 256;
    if (tex_x < 0 || tex_x >= (int)size.x)
        return 0;
    if (tex_y < 0 || tex_y >= (int)size.y)
        return 0;
    tex[1] = tex_x;
    tex[2] = tex_y;
    return 1;
}

static void draw_sprite_pixel(sprite_draw_params_t *d,
    int y, sfVector2u size)
{
    int tex[3];
    int dval = y * 256 - SCREEN_HEIGHT * 128 + d->p->height * 128;
    sfColor c;

    tex[0] = dval;
    if (!compute_tex(tex, d->p, size, d->stripe))
        return;
    c = sfImage_getPixel(d->sp.texture, tex[1], tex[2]);
    if (c.a <= 0)
        return;
    c = apply_shading(c, 0, d->p->transform_y,
        d->game->player->light);
    sfImage_setPixel(d->ctx->buffer, d->stripe, y, c);
}

static void draw_column(sprite_draw_params_t *d)
{
    int y;
    sfVector2u size;

    if (!is_valid_sprite(d->sp, d->p))
        return;
    size = sfImage_getSize(d->sp.texture);
    y = d->p->start_y;
    while (y < d->p->end_y) {
        draw_sprite_pixel(d, y, size);
        y++;
    }
}

static void compute_proj(sprite_proj_t *p, player_pos_t *pos,
    sprite_t sp)
{
    double inv;
    double sx;
    double sy;
    double tx;

    inv = 1.0 / (pos->planeX * pos->dirY
        - pos->dirX * pos->planeY);
    sx = sp.x - pos->posX;
    sy = sp.y - pos->posY;
    tx = inv * (pos->dirY * sx - pos->dirX * sy);
    p->transform_y = inv * (-pos->planeY * sx + pos->planeX * sy);
    p->screen_x = (int)((SCREEN_WIDTH / 2)
        * (1 + tx / p->transform_y));
}

static void compute_size(sprite_proj_t *p, sprite_t sp)
{
    p->height = abs((int)(SCREEN_HEIGHT / p->transform_y));
    p->width = p->height;
    p->start_y = -p->height / 2 + SCREEN_HEIGHT / 2 + sp.vMoveScreen;
    p->end_y = p->height / 2 + SCREEN_HEIGHT / 2 + sp.vMoveScreen;
    if (p->start_y < 0)
        p->start_y = 0;
    if (p->end_y >= SCREEN_HEIGHT)
        p->end_y = SCREEN_HEIGHT - 1;
    p->start_x = -p->width / 2 + p->screen_x;
    p->end_x = p->width / 2 + p->screen_x;
    if (p->start_x < 0)
        p->start_x = 0;
    if (p->end_x >= SCREEN_WIDTH)
        p->end_x = SCREEN_WIDTH - 1;
}

static int can_draw_sprite(render_ctx_t *ctx,
    sprite_proj_t *p, int x)
{
    if (p->transform_y <= 0 || x <= 0 || x >= SCREEN_WIDTH)
        return 0;
    if (ctx->z_buffer[x] != 0.0
        && p->transform_y >= ctx->z_buffer[x])
        return 0;
    return 1;
}

static void draw_sprite(render_ctx_t *ctx, sprite_t sp,
    sprite_proj_t *p, game_t *game)
{
    int x;
    sprite_draw_params_t d;

    d.ctx = ctx;
    d.sp = sp;
    d.p = p;
    d.game = game;
    x = p->start_x;
    while (x < p->end_x) {
        if (!can_draw_sprite(ctx, p, x)) {
            x++;
            continue;
        }
        d.stripe = x;
        draw_column(&d);
        x++;
    }
}

static void init_sprites(int *order, double *dist,
    game_t *game, player_pos_t *pos)
{
    int i;
    double dx;
    double dy;

    if (!game || game->num_sprites <= 0 || !game->sprites)
        return;
    i = 0;
    while (i < game->num_sprites) {
        order[i] = i;
        dx = pos->posX - game->sprites[i].x;
        dy = pos->posY - game->sprites[i].y;
        dist[i] = dx * dx + dy * dy;
        i++;
    }
}

static void render_sprites(render_ctx_t *ctx, game_t *game,
    player_pos_t *pos, int *order)
{
    int i;
    sprite_proj_t p;
    sprite_t sp;

    i = 0;
    while (i < game->num_sprites) {
        sp = game->sprites[order[i]];
        compute_proj(&p, pos, sp);
        compute_size(&p, sp);
        draw_sprite(ctx, sp, &p, game);
        i++;
    }
}

void draw_sprites(render_ctx_t *ctx, game_t *game,
    player_pos_t *pos)
{
    int n;
    int *order;
    double *dist;

    if (!ctx || !game || !pos || game->num_sprites <= 0 || !game->sprites)
        return;
    n = game->num_sprites;
    order = malloc(sizeof(int) * n);
    dist = malloc(sizeof(double) * n);
    init_sprites(order, dist, game, pos);
    sort_sprites(order, dist, n);
    render_sprites(ctx, game, pos, order);
    free(order);
    free(dist);
}
