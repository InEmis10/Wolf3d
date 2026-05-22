/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** render_utils
*/

#include <math.h>
#include "game.h"
#include "render.h"

double calc_perp_dist(dda_t *dda, ray_t *ray)
{
    double perpWallDist;

    if (dda->side == 0)
        perpWallDist = ray->sideDistX - ray->deltaDistX;
    else
        perpWallDist = ray->sideDistY - ray->deltaDistY;
    return perpWallDist;
}

void calc_draw_limits(draw_limits_params_t *params, int *drawStart,
    int *drawEnd, game_t *game)
{
    *drawStart = -params->lineHeight / 2 +
        game->settings->game_resolution.y / 2;
    *drawStart = *drawStart - params->sneak;
    *drawEnd = params->lineHeight / 2 + game->settings->game_resolution.y / 2;
    *drawEnd = *drawEnd - params->sneak;
    if (*drawStart < 0)
        *drawStart = 0;
    if (*drawEnd >= game->settings->game_resolution.y)
        *drawEnd = game->settings->game_resolution.y - 1;
}

double calc_wallx(wallx_params_t *params)
{
    double wallX;

    if (params->dda->side == 0)
        wallX = params->pos->posY + params->perpWallDist *
            params->ray->rayDirY;
    else
        wallX = params->pos->posX + params->perpWallDist *
            params->ray->rayDirX;
    wallX -= floor(wallX);
    return wallX;
}

int calc_texx(texx_params_t *params)
{
    int texX = (int)(params->wallX * params->tex_w);

    if (params->dda->side == 0 && params->ray->rayDirX > 0)
        texX = params->tex_w - texX - 1;
    if (params->dda->side == 1 && params->ray->rayDirY < 0)
        texX = params->tex_w - texX - 1;
    return texX;
}

void init_player_pos(player_pos_t *pos, game_t *game)
{
    float back = game->player->cam_back;

    pos->posX = game->player->x - game->player->camDirX * back;
    pos->posY = game->player->y - game->player->camDirY * back;
    pos->dirX = game->player->camDirX;
    pos->dirY = game->player->camDirY;
    pos->planeX = game->player->camPlaneX;
    pos->planeY = game->player->camPlaneY;
}
