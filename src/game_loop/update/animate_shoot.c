/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** animate_shoot
*/

#include "game.h"
#include "object/player.h"
#include <stdio.h>
#include "weapon_def.h"

void move_rect(sfIntRect *rect, int offset, int max_value, game_t *game)
{
    rect->left += offset;
    if (rect->left >= max_value){
        rect->left = 0;
        game->shoot->shooting = false;
    }
    sfClock_restart(game->shoot->clock);
    game->shoot->cooldown = 3;
}

static float delta_time(game_t *game)
{
    sfTime time = sfClock_getElapsedTime(game->shoot->clock);
    float dt = sfTime_asSeconds(time);

    return dt;
}

void animate_shoot(game_t *game)
{
    sfIntRect rect;

    game->shoot->dt = delta_time(game);
    if (game->settings->weapon == 1 && game->render_ctx->gun->sprite)
        rect = sfSprite_getTextureRect(game->render_ctx->gun->sprite);
    if (game->settings->weapon == 0 && game->render_ctx->knife->sprite)
        rect = sfSprite_getTextureRect(game->render_ctx->knife->sprite);
    if (game->shoot->cooldown)
        game->shoot->cooldown -= 1;
    if (game->shoot->shooting && game->render_ctx->gun->sprite &&
        game->render_ctx->knife->sprite) {
        if (game->shoot->dt > 0.1 && game->settings->weapon == 1) {
            move_rect(&rect, rect.width, rect.width * 3, game);
            sfSprite_setTextureRect(game->render_ctx->gun->sprite, rect);
        }
        if (game->shoot->dt > 0.1 && game->settings->weapon == 0) {
            move_rect(&rect, rect.width, rect.width * 6, game);
            sfSprite_setTextureRect(game->render_ctx->knife->sprite, rect);
        }
    }
}

void shoot(game_t *game, sfEvent *event)
{
    const weapon_def_t *wdef = NULL;

    (void)event;
    if (!game || !game->player || !game->player->stats)
        return;
    wdef = &get_weapon_defs()[game->settings->weapon];
    if (wdef->needs_reload && game->player->stats->mag <= 0)
        return;
    if (!game->shoot->cooldown) {
        if (game->settings->weapon == 1)
            sfMusic_play(game->shoot->gun);
        if (game->settings->weapon == 0)
            sfMusic_play(game->shoot->knife);
        game->shoot->shooting = true;
        game->shoot->dt = 1000;
        player_shoot_hitscan(game);
    }
}

void shoot_with_shift(game_t *game)
{
    shoot(game, NULL);
}
