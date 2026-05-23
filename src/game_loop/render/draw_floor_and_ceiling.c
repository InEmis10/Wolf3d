/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** draw_floor_and_ceiling
*/

#include "game.h"
#include "render.h"

static void init_player_dir(player_dir_t *dir, game_t *game)
{
    float back = game->player->cam_back;

    dir->dirX = game->player->camDirX;
    dir->dirY = game->player->camDirY;
    dir->planeX = game->player->camPlaneX;
    dir->planeY = game->player->camPlaneY;
    dir->posX = game->player->x - dir->dirX * back;
    dir->posY = game->player->y - dir->dirY * back;
}

static void init_ray_dirs(ray_dirs_t *rays, player_dir_t *dir)
{
    rays->rayDirX0 = dir->dirX - dir->planeX;
    rays->rayDirY0 = dir->dirY - dir->planeY;
    rays->rayDirX1 = dir->dirX + dir->planeX;
    rays->rayDirY1 = dir->dirY + dir->planeY;
}

static float calc_row_dist(int y, int horizon, game_t *game)
{
    int p;
    float rowDist;

    p = y - horizon;
    if (p == 0)
        p = 1;
    rowDist = (game->settings->game_resolution.y / 2.0f) / (float)p;
    if (rowDist < 0)
        rowDist = -rowDist;
    return rowDist;
}

static void init_floor_step(floor_step_t *step, ray_dirs_t *rays,
    player_dir_t *dir, game_t *game)
{
    step->rowDist = rays->rowDist;
    step->stepX = rays->rowDist *
        (rays->rayDirX1 - rays->rayDirX0) / game->settings->game_resolution.x;
    step->stepY = rays->rowDist *
        (rays->rayDirY1 - rays->rayDirY0) / game->settings->game_resolution.x;
    step->floorX = dir->posX + rays->rowDist * rays->rayDirX0;
    step->floorY = dir->posY + rays->rowDist * rays->rayDirY0;
}

static float calc_shade(float rowDist, game_t *game)
{
    float shade;

    shade = 1.0f - (rowDist / (SHADOW_DIST + game->player->light));
    if (shade < 0)
        shade = 0;
    return shade;
}

static sfColor get_tex_color(render_ctx_t *ctx, int tx, int ty, int is_floor)
{
    sfColor col;

    if (is_floor)
        col = sfImage_getPixel(ctx->floor_tex, tx, ty);
    else
        col = sfImage_getPixel(ctx->ceil_tex, tx, ty);
    return col;
}

static void apply_shade_to_color(sfColor *col, float shade)
{
    col->r = (sfUint8)(col->r * shade);
    col->g = (sfUint8)(col->g * shade);
    col->b = (sfUint8)(col->b * shade);
}

static void render_row(row_render_t *params, game_t *game)
{
    int x;
    int tx;
    int ty;
    sfColor col;

    x = 0;
    while (x < game->settings->game_resolution.x) {
        tx = (int)(params->step->floorX * params->tex_w) & (params->tex_w - 1);
        ty = (int)(params->step->floorY * params->tex_h) & (params->tex_h - 1);
        params->step->floorX += params->step->stepX;
        params->step->floorY += params->step->stepY;
        col = get_tex_color(params->ctx, tx, ty, params->is_floor);
        apply_shade_to_color(&col, params->shade);
        sfImage_setPixel(params->ctx->buffer, x, params->y, col);
        x++;
    }
}

static void process_scanline(scanline_params_t *params, game_t *game)
{
    int horizon;
    int is_floor;
    float rowDist;
    floor_step_t step;
    float shade;

    horizon = game->settings->game_resolution.y / 2 -
        (int)(params->game->player->sneak
        + params->game->player->head_move_effect);
    is_floor = params->y > horizon;
    rowDist = calc_row_dist(params->y, horizon, game);
    params->rays->rowDist = rowDist;
    init_floor_step(&step, params->rays, params->dir, game);
    shade = calc_shade(rowDist, params->game);
    render_row(&(row_render_t){params->ctx, &step, params->tex_w,
            params->tex_h, params->y, is_floor, shade}, game);
}

void draw_floor_and_ceiling(render_ctx_t *ctx, game_t *game)
{
    player_dir_t dir;
    ray_dirs_t rays;
    int tex_w;
    int tex_h;
    int y;

    init_player_dir(&dir, game);
    init_ray_dirs(&rays, &dir);
    tex_w = (int)sfImage_getSize(ctx->floor_tex).x;
    tex_h = (int)sfImage_getSize(ctx->floor_tex).y;
    y = 0;
    while (y < game->settings->game_resolution.y) {
        process_scanline(&(scanline_params_t){ctx, game, y, &dir, &rays,
                tex_w, tex_h}, game);
        y++;
    }
}
