/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** process_column
*/

#include "render.h"

static void init_column(ray_t *r, dda_t *d, column_params_t *p)
{
    float camera_x = 2 * p->x / (float)SCREEN_WIDTH - 1;

    init_ray(r, p->pos, camera_x);
    init_dda(d, r, p->pos);
    perform_dda(d, r, p->game);
}

static int get_line_height(dda_t *d, ray_t *r)
{
    double dist = calc_perp_dist(d, r);

    return ((int)(SCREEN_HEIGHT / dist));
}

static void get_draw_limits(int h, int sneak, int draw[2])
{
    draw_limits_params_t params;

    params.lineHeight = h;
    params.sneak = sneak;
    calc_draw_limits(&params, &draw[0], &draw[1]);
}

static void draw_wall_column(wall_col_params_t *p, game_t *game, float sneak)
{
    double step = (double)p->ctx->tex_h / p->lineHeight;
    double texPos = (p->drawStart - SCREEN_HEIGHT / 2 + sneak
        + p->lineHeight / 2.0) * step;
    int y = p->drawStart;
    int texY;
    sfColor *color;
    sfColor pix;

    while (y < p->drawEnd) {
        texY = (int)texPos & (p->ctx->tex_h - 1);
        texPos += step;
        pix = sfImage_getPixel(p->ctx->wall_tex, p->texX, texY);
        color = apply_shading(&pix, p->dda->side, p->perpWallDist,
            game->player->light);
        sfImage_setPixel(p->ctx->buffer, p->x, y, *color);
        y++;
    }
}

static void draw_column(draw_col_t *c, game_t *game, float sneak)
{
    double dist = calc_perp_dist(c->d, c->r);
    int h = (int)(SCREEN_HEIGHT / dist);
    wallx_params_t wparams = {
        .dda = c->d, .pos = c->p->pos, .ray = c->r, .perpWallDist = dist};
    double wall_x = calc_wallx(&wparams);
    texx_params_t tparams = {
        .dda = c->d, .ray = c->r, .wallX = wall_x, .tex_w = c->p->ctx->tex_w};
    int tex_x = calc_texx(&tparams);
    wall_col_params_t col;

    c->p->ctx->z_buffer[c->p->x] = dist;
    col.ctx = c->p->ctx;
    col.x = c->p->x;
    col.drawStart = c->draw[0];
    col.drawEnd = c->draw[1];
    col.texX = tex_x;
    col.lineHeight = h;
    col.dda = c->d;
    col.perpWallDist = dist;
    draw_wall_column(&col, game, sneak);
}

void process_column(column_params_t *p, game_t *game, float sneak)
{
    ray_t r;
    dda_t d;
    int draw[2];
    int line_h;
    draw_col_t c;

    init_column(&r, &d, p);
    if (d.hit == -1)
        return;
    line_h = get_line_height(&d, &r);
    get_draw_limits(line_h, p->sneak, draw);
    c.p = p;
    c.r = &r;
    c.d = &d;
    c.draw = draw;
    draw_column(&c, game, sneak);
}
