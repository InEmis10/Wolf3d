/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** process_column  (multi-texture wall support)
*/

#include "render.h"
#include "wall_textures.h"

static void init_column(ray_t *r, dda_t *d, column_params_t *p, game_t *game)
{
    float camera_x = 2 * p->x / (float)game->settings->game_resolution.x - 1;

    init_ray(r, p->pos, camera_x);
    init_dda(d, r, p->pos);
    perform_dda(d, r, p->game);
}

static int get_line_height(dda_t *d, ray_t *r, game_t *game)
{
    double dist = calc_perp_dist(d, r);

    return ((int)(game->settings->game_resolution.y / dist));
}

static void get_draw_limits(int h, int sneak, int draw[2], game_t *game)
{
    draw_limits_params_t params;

    params.lineHeight = h;
    params.sneak = sneak;
    calc_draw_limits(&params, &draw[0], &draw[1], game);
}

static void draw_wall_pixels(wall_col_params_t *p,
    wall_pixels_ctx_t *ctx, game_t *game)
{
    double step = (double)ctx->tex_h / p->lineHeight;
    double tex_pos = (p->drawStart -
        game->settings->game_resolution.y / 2 + p->sneak
        + p->lineHeight / 2.0) * step;
    int y = p->drawStart;
    int tex_y;
    sfColor pix;
    sfColor *color;

    while (y < p->drawEnd) {
        tex_y = (int)tex_pos & (ctx->tex_h - 1);
        tex_pos += step;
        pix = sfImage_getPixel(ctx->wall_tex, p->texX, tex_y);
        color = apply_shading(&pix, p->dda->side, p->perpWallDist, ctx->light);
        sfImage_setPixel(p->ctx->buffer, p->x, y, *color);
        y++;
    }
}

static void draw_wall_column(wall_col_params_t *p, float light, game_t *game)
{
    unsigned tex_w;
    unsigned tex_h;
    wall_pixels_ctx_t wpctx;
    sfImage *wall_tex = get_wall_texture_ex(p->ctx->wall_textures,
        p->wall_type, &tex_w, &tex_h);

    if (!wall_tex)
        return;
    wpctx.wall_tex = wall_tex;
    wpctx.tex_h = tex_h;
    wpctx.light = light;
    draw_wall_pixels(p, &wpctx, game);
}

static void fill_col_params(wall_col_params_t *col,
    draw_col_t *c, col_fill_args_t *args)
{
    int h = (int)(c->p->game->settings->game_resolution.y / args->dist);
    int wall_type = (int)c->p->game->map->map[c->d->mapY][c->d->mapX];

    col->ctx = c->p->ctx;
    col->x = c->p->x;
    col->drawStart = c->draw[0];
    col->drawEnd = c->draw[1];
    col->texX = args->tex_x;
    col->lineHeight = h;
    col->dda = c->d;
    col->perpWallDist = args->dist;
    col->wall_type = wall_type;
    col->sneak = c->sneak;
}

static int get_tex_x(draw_col_t *c, double dist)
{
    unsigned tex_w;
    unsigned tex_h;
    wallx_params_t wparams;
    texx_params_t tparams;

    get_wall_texture_ex(c->p->ctx->wall_textures,
        (int)c->p->game->map->map[c->d->mapY][c->d->mapX], &tex_w, &tex_h);
    wparams.dda = c->d;
    wparams.pos = c->p->pos;
    wparams.ray = c->r;
    wparams.perpWallDist = dist;
    tparams.dda = c->d;
    tparams.ray = c->r;
    tparams.wallX = calc_wallx(&wparams);
    tparams.tex_w = tex_w;
    return (calc_texx(&tparams));
}

static void draw_column(draw_col_t *c, game_t *game)
{
    double dist = calc_perp_dist(c->d, c->r);
    col_fill_args_t args = {get_tex_x(c, dist), dist};
    wall_col_params_t col;

    c->p->ctx->z_buffer[c->p->x] = dist;
    fill_col_params(&col, c, &args);
    draw_wall_column(&col, c->light, game);
}

void process_column(column_params_t *p, float light, float sneak, game_t *game)
{
    ray_t r;
    dda_t d;
    int draw[2];
    int line_h;
    draw_col_t c;

    init_column(&r, &d, p, game);
    if (d.hit == -1)
        return;
    line_h = get_line_height(&d, &r, game);
    get_draw_limits(line_h, p->sneak, draw, game);
    c.p = p;
    c.r = &r;
    c.d = &d;
    c.draw = draw;
    c.light = light;
    c.sneak = sneak;
    draw_column(&c, game);
}
