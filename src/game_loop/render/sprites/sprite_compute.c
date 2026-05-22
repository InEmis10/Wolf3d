/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** sprite_compute
*/

#include <math.h>
#include "game.h"
#include "render.h"
#include <stdlib.h>

int compute_tex(tex_compute_t *params)
{
    int start_x;
    int tex_x;
    int tex_y;

    start_x = params->p->screen_x - params->p->width / 2;
    tex_x = (int)(256 * (params->stripe - start_x) * params->size.x /
        params->p->width) / 256;
    tex_y = ((params->tex[0] * params->size.y) / params->p->height) / 256;
    if (tex_x < 0 || tex_x >= (int)params->size.x)
        return 0;
    if (tex_y < 0 || tex_y >= (int)params->size.y)
        return 0;
    params->tex[1] = tex_x;
    params->tex[2] = tex_y;
    return 1;
}

void compute_proj(sprite_proj_t *p, player_pos_t *pos,
    sprite_t *sp, game_t *game)
{
    double inv;
    double sx;
    double sy;
    double tx;

    inv = 1.0 / (pos->planeX * pos->dirY - pos->dirX * pos->planeY);
    sx = sp->x - pos->posX;
    sy = sp->y - pos->posY;
    tx = inv * (pos->dirY * sx - pos->dirX * sy);
    p->transform_y = inv * (-pos->planeY * sx + pos->planeX * sy);
    p->screen_x = (int)((game->settings->game_resolution.x / 2) *
        (1 + tx / p->transform_y));
}

static void compute_size_height(sprite_proj_t *p, sprite_t *sp,
    float sneak, game_t *game)
{
    p->height = abs((int)(game->settings->game_resolution.y / p->transform_y));
    p->width = p->height;
    p->start_y = -p->height / 2 + game->settings->game_resolution.y /
        2 + sp->vMoveScreen - sneak;
    p->end_y = p->height / 2 + game->settings->game_resolution.y /
        2 + sp->vMoveScreen - sneak;
    if (p->start_y < 0)
        p->start_y = 0;
    if (p->end_y >= game->settings->game_resolution.y)
        p->end_y = game->settings->game_resolution.y - 1;
}

static void compute_size_width(sprite_proj_t *p, game_t *game)
{
    p->start_x = -p->width / 2 + p->screen_x;
    p->end_x = p->width / 2 + p->screen_x;
    if (p->start_x < 0)
        p->start_x = 0;
    if (p->end_x >= game->settings->game_resolution.x)
        p->end_x = game->settings->game_resolution.x - 1;
}

void compute_size(sprite_proj_t *p, sprite_t *sp, float sneak, game_t *game)
{
    compute_size_height(p, sp, sneak, game);
    compute_size_width(p, game);
}
