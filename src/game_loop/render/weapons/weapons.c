/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** weappons
*/

#include "game.h"
#include "render.h"

void display_weapon(game_t *game)
{
    render_ctx_t *ctx = game->render_ctx;

    if (!game || !game->render_ctx || !game->window ||
        !ctx->gun || !ctx->gun->sprite)
        return;
    sfRenderWindow_drawSprite(game->window, ctx->gun->sprite, NULL);
}
