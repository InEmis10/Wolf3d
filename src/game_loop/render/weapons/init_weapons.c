/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** init_weapons_tex
*/

#include "game.h"
#include "render.h"
#include "include.h"
#include <stdio.h>

static const char *weapons_assets[] = {
    "assets/sprite/knife_spitesheet.png",
    "assets/sprite/gun_sprite.png"
};

static sfSprite *create_sprite
(const char *filepath, sfIntRect *area, float sx, float sy)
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
    sfIntRect area_g = {.width = 500, .height = 375};
    sfIntRect area_k = {.width = 100, .height = 166};
    sfVector2u win_size = {0};
    sfVector2u tex_size = {0};

    if (!game || !game->render_ctx || !game->window)
        return EXIT_ERROR;
    ctx->gun->sprite = create_sprite(weapons_assets[1], &area_g, 1.25, 1.25);
    ctx->knife->sprite = create_sprite(weapons_assets[0], &area_k, 2, 2);
    if (!ctx->gun->sprite)
        return EXIT_ERROR;
    win_size = (sfVector2u){800, 600};
    tex_size = sfTexture_getSize(sfSprite_getTexture(ctx->gun->sprite));
    sfSprite_setPosition(ctx->gun->sprite,
        (sfVector2f){win_size.x / 3 - 90, win_size.y - tex_size.y - 95});
    tex_size = sfTexture_getSize(sfSprite_getTexture(ctx->knife->sprite));
    sfSprite_setPosition(ctx->knife->sprite,
        (sfVector2f){win_size.x / 3 + 220, win_size.y - tex_size.y + 40});
    return EXIT_SUCCESS;
}

void switch_weapon(game_t *game, sfEvent *event)
{
    if (event->mouseWheelScroll.x > 0)
        game->settings->weapon += 1;
    else
        game->settings->weapon -= 1;
    if (!weapons_assets[game->settings->weapon])
        game->settings->weapon = 0;
}

void select_weapon_0(game_t *game)
{
    game->settings->weapon = 0;
}

void select_weapon_1(game_t *game)
{
    game->settings->weapon = 1;
}
