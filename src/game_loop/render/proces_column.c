/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** process_column
*/

#include "render.h"

static void init_column(ray_t *r, dda_t *d, column_params_t p)
{
    float camera_x = 2 * p.x / (float)SCREEN_WIDTH - 1;

    init_ray(r, p.pos, camera_x);
    init_dda(d, r, p.pos);
    perform_dda(d, r, p.game);
}

static int get_line_height(dda_t *d, ray_t *r)
{
    double dist = calc_perp_dist(d, r);

    return ((int)(SCREEN_HEIGHT / dist));
}

static void get_draw_limits(int h, int sneak, int draw[2])
{
    calc_draw_limits((draw_limits_params_t){h, sneak},
    &draw[0], &draw[1]);
}

static void draw_wall_column(wall_col_params_t p, float light, float sneak)
{
    double step;
    double texPos;
    int y;
    int texY;
    sfColor color;

    step = (double)p.ctx->tex_h / p.lineHeight;
    texPos = (p.drawStart - SCREEN_HEIGHT / 2 + sneak
        + p.lineHeight / 2.0) * step;
    y = p.drawStart;
    while (y < p.drawEnd) {
        texY = (int)texPos & (p.ctx->tex_h - 1);
        texPos += step;
        color = sfImage_getPixel(p.ctx->wall_tex, p.texX, texY);
        color = apply_shading(color, p.dda->side, p.perpWallDist, light);
        sfImage_setPixel(p.ctx->buffer, p.x, y, color);
        y++;
    }
}

static void draw_column(column_params_t p, ray_t *r, dda_t *d, int draw[2],
    float light, float sneak)
{
    double dist = calc_perp_dist(d, r);
    double wall_x = calc_wallx((wallx_params_t){d, p.pos, r, dist});
    int tex_x = calc_texx((texx_params_t){d, r, wall_x, p.ctx->tex_w});
    int h = (int)(SCREEN_HEIGHT / dist);

    p.ctx->z_buffer[p.x] = dist;
    draw_wall_column((wall_col_params_t){
    p.ctx, p.x, draw[0], draw[1], tex_x, h, d, dist}, light, sneak);
}

void process_column(column_params_t p, float light, float sneak)
{
    ray_t r;
    dda_t d;
    int draw[2];
    int line_h;

    init_column(&r, &d, p);
    if (d.hit == -1)
        return;
    line_h = get_line_height(&d, &r);
    get_draw_limits(line_h, p.sneak, draw);
    draw_column(p, &r, &d, draw, light, sneak);
}
