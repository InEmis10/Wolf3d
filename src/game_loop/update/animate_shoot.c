/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** animate_shoot
*/

#include "game.h"


void move_rect(sfIntRect *rect, int offset, int max_value, game_t *game)
{
    rect->left += offset;
    if (rect->left >= max_value){
        rect->left = 0;
        game->shoot->shooting = false;
    }
    game->shoot->dt_frames = 0;
    game->shoot->cooldown = 20;
}

void animate_shoot(game_t *game)
{
    sfIntRect rect = sfSprite_getTextureRect(game->render_ctx->gun->sprite);

    if (game->shoot->cooldown){
        game->shoot->cooldown--;
    }
    if (game->shoot->shooting) {
        if (game->shoot->dt_frames > 5) {
            move_rect(&rect, rect.width, rect.width * 3, game);
            sfSprite_setTextureRect(game->render_ctx->gun->sprite, rect);
        }
        game->shoot->dt_frames++;
    }
}

void shoot(game_t *game, sfEvent *event)
{
    (void)event;
    if (!game->shoot->cooldown) {
        game->shoot->shooting = true;
        game->shoot->dt_frames = 1000;
    }
}
