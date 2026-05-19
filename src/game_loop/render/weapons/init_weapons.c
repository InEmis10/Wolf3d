/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** init_weapons_tex
*/

#include "game.h"
#include "render.h"
#include "include.h"

static sfSprite *create_sprite
(char *filepath, sfIntRect *area, float sx, float sy)
{
    sfTexture *texture = sfTexture_createFromFile(filepath, NULL);
    sfSprite *sprite = sfSprite_create();

    if (!texture || !sprite)
        return NULL;
    sfSprite_setTexture(sprite, texture, sfTrue);
    if (area)
        sfSprite_setTextureRect(sprite, *area);
    sfSprite_setScale(sprite, (sfVector2f){sx, sy});
    return sprite;
}

int init_weapons(game_t *game)
{
    render_ctx_t *ctx = game->render_ctx;
    sfIntRect area = {.width = 500, .height = 375};
    sfVector2u win_size = {0};
    sfVector2u tex_size = {0};

    if (!game || !game->render_ctx || !game->window)
        return EXIT_ERROR;
    ctx->gun->sprite = create_sprite("assets/sprite/gun_sprite.png",
        &area, 1, 1);
    if (!ctx->gun->sprite)
        return EXIT_ERROR;
    win_size = (sfVector2u){800, 600};
    tex_size = sfTexture_getSize(sfSprite_getTexture(ctx->gun->sprite));
    sfSprite_setPosition(ctx->gun->sprite,
        (sfVector2f){win_size.x / 3, win_size.y - tex_size.y});
    return EXIT_SUCCESS;
}
