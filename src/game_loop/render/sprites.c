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

static void draw_column(render_ctx_t *ctx, sprite_t sp,
    sprite_proj_t *p, int stripe, game_t *game)
{
    int y;
    int d;
    int tex[3];
    sfColor c;
    sfVector2u size;

    if (!is_valid_sprite(sp, p))
        return;
    size = sfImage_getSize(sp.texture);
    y = p->start_y;
    while (y < p->end_y) {
        d = y * 256 - SCREEN_HEIGHT * 128 + p->height * 128;
        tex[0] = d;
        if (!compute_tex(tex, p, size, stripe))
            break;
        c = sfImage_getPixel(sp.texture, tex[1], tex[2]);
        if (c.a > 0) {
            /* apply distance shading to sprite pixel */
            c = apply_shading(c, 0, p->transform_y, game->player->light);
            sfImage_setPixel(ctx->buffer, stripe, y, c);
        }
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
    sprite_proj_t *p, game_t *game)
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
        draw_column(ctx, sp, p, x, game);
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
