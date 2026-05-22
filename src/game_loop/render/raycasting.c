/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** raycasting
*/

#include <math.h>
#include "game.h"

void init_ray(ray_t *ray, player_pos_t *pos, float cameraX)
{
    ray->rayDirX = pos->dirX + pos->planeX * cameraX;
    ray->rayDirY = pos->dirY + pos->planeY * cameraX;
    ray->deltaDistX = fabs(1 / ray->rayDirX);
    ray->deltaDistY = fabs(1 / ray->rayDirY);
}

static void init_dda_x(dda_t *dda, ray_t *ray, player_pos_t *pos)
{
    if (ray->rayDirX < 0) {
        dda->stepX = -1;
        ray->sideDistX = (pos->posX - dda->mapX) * ray->deltaDistX;
    } else {
        dda->stepX = 1;
        ray->sideDistX = (dda->mapX + 1.0 - pos->posX) * ray->deltaDistX;
    }
}

static void init_dda_y(dda_t *dda, ray_t *ray, player_pos_t *pos)
{
    if (ray->rayDirY < 0) {
        dda->stepY = -1;
        ray->sideDistY = (pos->posY - dda->mapY) * ray->deltaDistY;
    } else {
        dda->stepY = 1;
        ray->sideDistY = (dda->mapY + 1.0 - pos->posY) * ray->deltaDistY;
    }
}

void init_dda(dda_t *dda, ray_t *ray, player_pos_t *pos)
{
    dda->mapX = (int)pos->posX;
    dda->mapY = (int)pos->posY;
    dda->hit = 0;
    dda->side = 0;
    init_dda_x(dda, ray, pos);
    init_dda_y(dda, ray, pos);
}

static int check_max_distance(ray_t *ray)
{
    float dist;

    if (ray->sideDistX < ray->sideDistY)
        dist = ray->sideDistX;
    else
        dist = ray->sideDistY;
    if (dist > MAX_RENDER_DISTANCE)
        return 1;
    return 0;
}

static void step_dda_x(dda_t *dda, ray_t *ray)
{
    ray->sideDistX += ray->deltaDistX;
    dda->mapX += dda->stepX;
    dda->side = 0;
}

static void step_dda_y(dda_t *dda, ray_t *ray)
{
    ray->sideDistY += ray->deltaDistY;
    dda->mapY += dda->stepY;
    dda->side = 1;
}

static void perform_dda_step(dda_t *dda, ray_t *ray)
{
    if (ray->sideDistX < ray->sideDistY)
        step_dda_x(dda, ray);
    else
        step_dda_y(dda, ray);
}

static int is_out_of_bounds(dda_t *dda, map_t *map)
{
    if (dda->mapX < 0 || dda->mapX >= (int)map->cols)
        return 1;
    if (dda->mapY < 0 || dda->mapY >= (int)map->rows)
        return 1;
    return 0;
}

void perform_dda(dda_t *dda, ray_t *ray, game_t *game)
{
    while (dda->hit == 0) {
        if (check_max_distance(ray)) {
            dda->hit = -1;
            break;
        }
        perform_dda_step(dda, ray);
        if (is_out_of_bounds(dda, game->map)) {
            dda->hit = -1;
            break;
        }
        if (game->map->map[dda->mapY][dda->mapX] > 0) {
            dda->hit = 1;
            break;
        }
    }
}
