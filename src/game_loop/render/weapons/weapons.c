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
    sfVector2u win_size;
    sfVector2u tex_size;
    float scale = 1.0f;
    float desired_width;

    if (!game || !game->render_ctx || !game->window)
        return;
    if (!ctx->weapon_sprite || !ctx->weapon_tex)
        return;
    win_size = sfRenderWindow_getSize(game->window);
    tex_size = sfTexture_getSize(ctx->weapon_tex);
    if (tex_size.x == 0)
        return;
    desired_width = (float)win_size.x * 0.45f;
    scale = desired_width / (float)tex_size.x;
    sfSprite_setScale(ctx->weapon_sprite, (sfVector2f){scale, scale});
    sfSprite_setPosition(ctx->weapon_sprite, (sfVector2f){(float)
            win_size.x * 0.8, (float)win_size.y + ((float)win_size.y * 0.1)});
    sfRenderWindow_drawSprite(game->window, ctx->weapon_sprite, NULL);
}
