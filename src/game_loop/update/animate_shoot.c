/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** animate_shoot
*/

#include "game.h"
#include "object/player.h"
#include <stdio.h>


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
    sfIntRect rect;

    if (game->settings->weapon == 1 && game->render_ctx->gun->sprite)
        rect = sfSprite_getTextureRect(game->render_ctx->gun->sprite);
    if (game->settings->weapon == 0 && game->render_ctx->knife->sprite)
        rect = sfSprite_getTextureRect(game->render_ctx->knife->sprite);
    if (game->shoot->cooldown)
        game->shoot->cooldown--;
    if (game->shoot->shooting && game->render_ctx->gun->sprite &&
        game->render_ctx->knife->sprite) {
        if (game->shoot->dt_frames > 5 && game->settings->weapon == 1) {
            move_rect(&rect, rect.width, rect.width * 3, game);
            sfSprite_setTextureRect(game->render_ctx->gun->sprite, rect);
        }
        if (game->shoot->dt_frames > 3 && game->settings->weapon == 0) {
            move_rect(&rect, rect.width, rect.width * 6, game);
            sfSprite_setTextureRect(game->render_ctx->knife->sprite, rect);
        }
        game->shoot->dt_frames++;
    }
}

void shoot(game_t *game, sfEvent *event)
{
    (void)event;
    if (!game || !game->player || !game->player->stats)
        return;
    if (game->player->stats->mag <= 0)
        return;
    if (!game->shoot->cooldown) {
        game->shoot->shooting = true;
        game->shoot->dt_frames = 1000;
        player_shoot_hitscan(game);
    }
}

void shoot_with_shift(game_t *game)
{
    shoot(game, NULL);
}
