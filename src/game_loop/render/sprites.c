/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** sprites
*/

#include <SFML/Graphics.h>
#include <stdlib.h>
#include <math.h>
#include "game.h"
#include "render.h"

static void swap(int *order, double *dist, int i, int j)
{
    int tmp_o;
    double tmp_d;

    tmp_o = order[i];
    tmp_d = dist[i];
    order[i] = order[j];
    dist[i] = dist[j];
    order[j] = tmp_o;
    dist[j] = tmp_d;
}

static void sort_inner(int *order, double *dist, int i, int n)
{
    int j;

    j = i + 1;
    while (j < n) {
        if (dist[i] < dist[j])
            swap(order, dist, i, j);
        j++;
    }
}

void sort_sprites(int *order, double *dist, int n)
{
    int i;

    i = 0;
    while (i < n - 1) {
        sort_inner(order, dist, i, n);
        i++;
    }
}

static void draw_column(render_ctx_t *ctx, sprite_t sp,
    sprite_proj_t *p, int stripe)
{
    int y;
    int d;
    int tex_y;
    sfColor c;

    y = p->start_y;
    while (y < p->end_y) {
        d = y * 256 - SCREEN_HEIGHT * 128 + p->height * 128;
        tex_y = ((d * sfImage_getSize(sp.texture).y)
            / p->height) / 256;
        c = sfImage_getPixel(sp.texture, stripe, tex_y);
        if (c.a > 0)
            sfImage_setPixel(ctx->buffer, stripe, y, c);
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

static void draw_sprite(render_ctx_t *ctx, sprite_t sp,
    sprite_proj_t *p)
{
    int x;

    x = p->start_x;
    while (x < p->end_x) {
        if (p->transform_y <= 0 || x <= 0 || x >= SCREEN_WIDTH) {
            x++;
            continue;
        }
        if (ctx->z_buffer[x] != 0.0
            && p->transform_y >= ctx->z_buffer[x]) {
            x++;
            continue;
        }
        draw_column(ctx, sp, p, x);
        x++;
    }
}

static void init_sprites(int *order, double *dist,
    game_t *game, player_pos_t *pos)
{
    int i;

    i = 0;
    while (i < game->num_sprites) {
        order[i] = i;
        dist[i] = pow(pos->posX - game->sprites[i].x, 2)
            + pow(pos->posY - game->sprites[i].y, 2);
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
        draw_sprite(ctx, sp, &p);
        i++;
    }
}

void draw_sprites(render_ctx_t *ctx, game_t *game,
    player_pos_t *pos)
{
    int n;
    int *order;
    double *dist;

    n = game->num_sprites;
    order = malloc(sizeof(int) * n);
    dist = malloc(sizeof(double) * n);
    init_sprites(order, dist, game, pos);
    sort_sprites(order, dist, n);
    render_sprites(ctx, game, pos, order);
    free(order);
    free(dist);
}
