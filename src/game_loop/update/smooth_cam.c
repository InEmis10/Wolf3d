/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** smooth_cam
*/

#include "game.h"

void smooth_cam_dir(game_t *game, float lerp)
{
    game->player->camDirX += (game->player->dirX - game->player->camDirX) *
        lerp;
    game->player->camDirY += (game->player->dirY - game->player->camDirY) *
        lerp;
}

void smooth_cam_plane(game_t *game, float lerp)
{
    game->player->camPlaneX += (game->player->planeX -
        game->player->camPlaneX) * lerp;
    game->player->camPlaneY += (game->player->planeY -
        game->player->camPlaneY) * lerp;
}
