/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** init_weapons_tex
*/

#include "game.h"
#include "render.h"
#include "include.h"
#include "weapon_def.h"
#include <stdio.h>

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

static void get_weapon_path(int index, char *buf, size_t size)
{
    snprintf(buf, size, "assets/sprite/%s_spritesheet.png",
        get_weapon_defs()[index].name);
}

static void set_weapons_pos(game_t *game)
{
    sfVector2u win_size = sfRenderWindow_getSize(game->window);
    sfVector2u tex_size;
    render_ctx_t *ctx = game->render_ctx;

    tex_size = sfTexture_getSize(sfSprite_getTexture(ctx->gun->sprite));
    sfSprite_setPosition(ctx->gun->sprite,
        (sfVector2f){win_size.x / 3 - 90, win_size.y - tex_size.y - 95});
    tex_size = sfTexture_getSize(sfSprite_getTexture(ctx->knife->sprite));
    sfSprite_setPosition(ctx->knife->sprite,
        (sfVector2f){win_size.x / 3 + 220, win_size.y - tex_size.y + 40});
}

static int load_weapon_sprites(render_ctx_t *ctx)
{
    sfIntRect area_g = {.width = 500, .height = 375};
    sfIntRect area_k = {.width = 100, .height = 166};
    char path_gun[256];
    char path_knife[256];

    get_weapon_path(1, path_gun, sizeof(path_gun));
    get_weapon_path(0, path_knife, sizeof(path_knife));
    ctx->gun->sprite = create_sprite(path_gun, &area_g, 1.25, 1.25);
    ctx->knife->sprite = create_sprite(path_knife, &area_k, 2.5, 2.5);
    return ctx->gun->sprite ? EXIT_SUCCESS : EXIT_ERROR;
}

int init_weapons(game_t *game)
{
    if (!game || !game->render_ctx)
        return EXIT_ERROR;
    if (load_weapon_sprites(game->render_ctx) == EXIT_ERROR)
        return EXIT_ERROR;
    set_weapons_pos(game);
    return EXIT_SUCCESS;
}

void switch_weapon(game_t *game, sfEvent *event)
{
    if (event->mouseWheelScroll.x > 0)
        game->settings->weapon += 1;
    else
        game->settings->weapon -= 1;
    if (game->settings->weapon >= MAX_WEAPON_TYPES)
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
