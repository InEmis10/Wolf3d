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
    sfRectangleShape *dot = sfRectangleShape_create();
    sfVector2f win_size = {800 / 2, 600 / 2};
    sfColor dot_color = sfWhite;

    if (game->shoot->hit_flash > 0) {
        dot_color = sfRed;
        game->shoot->hit_flash--;
    }
    sfRectangleShape_setSize(dot, (sfVector2f){5, 5});
    sfRectangleShape_setPosition(dot, win_size);
    sfRectangleShape_setFillColor(dot, dot_color);
    sfRectangleShape_setOutlineColor(dot, dot_color);
    if (!game || !game->render_ctx || !game->window ||
        !ctx->gun || !ctx->gun->sprite)
        return;
    if (game->running) {
        sfRenderWindow_drawRectangleShape(game->window, dot, NULL);
        if (game->settings->weapon == 0)
            sfRenderWindow_drawSprite(game->window, ctx->knife->sprite, NULL);
        if (game->settings->weapon == 1)
            sfRenderWindow_drawSprite(game->window, ctx->gun->sprite, NULL);
    }
    sfRectangleShape_destroy(dot);
}
