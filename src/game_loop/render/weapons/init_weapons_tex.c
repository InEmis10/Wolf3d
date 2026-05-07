/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** init_weapons_tex
*/

#include "game.h"
#include "render.h"
#include "include.h"

int init_weapons_tex(game_t *game)
{
    render_ctx_t *ctx = game->render_ctx;
    sfVector2u size;
    sfIntRect area = {.width = 1376, .height = 1280};

    if (!game || !game->render_ctx)
        return EXIT_ERROR;
    ctx->weapon_tex = sfTexture_createFromFile("assets/sprite/gun.png", &area);
    if (!ctx->weapon_tex)
        return EXIT_ERROR;
    ctx->weapon_sprite = sfSprite_create();
    if (!ctx->weapon_sprite) {
        sfTexture_destroy(ctx->weapon_tex);
        ctx->weapon_tex = NULL;
        return EXIT_ERROR;
    }
    sfSprite_setTexture(ctx->weapon_sprite, ctx->weapon_tex, sfTrue);
    size = sfTexture_getSize(ctx->weapon_tex);
    sfSprite_setOrigin(ctx->weapon_sprite,
        (sfVector2f){(float)size.x / 2.0f, (float)size.y});
    return EXIT_SUCCESS;
}
