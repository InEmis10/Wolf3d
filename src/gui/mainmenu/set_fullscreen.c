/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** set_fullscreen
*/

#include "game.h"
#include "render.h"
#include <stdio.h>

void fix_pos(game_t *game)
{
    sfVector2u win_size = sfRenderWindow_getSize(game->window);
    sfVector2u tex_size = sfTexture_getSize(sfSprite_getTexture(
            game->render_ctx->gun->sprite));

    tex_size = sfTexture_getSize(sfSprite_getTexture(
            game->render_ctx->gun->sprite));
    sfSprite_setPosition(game->render_ctx->gun->sprite,
        (sfVector2f){win_size.x - 600, win_size.y - 450});
    tex_size = sfTexture_getSize(sfSprite_getTexture(
            game->render_ctx->knife->sprite));
    sfSprite_setPosition(game->render_ctx->knife->sprite,
        (sfVector2f){win_size.x - tex_size.x + 400,
            win_size.y - tex_size.y - 40});
}

void set_fullscreen(game_t *game)
{
    sfVideoMode mode = sfVideoMode_getDesktopMode();
    sfRenderWindow *window = NULL;

    sfRenderWindow_destroy(game->window);
    printf("%d / %d\n", mode.height, mode.width);
    if (!game->settings->fullscreen) {
        game->settings->game_resolution.y = mode.height;
        game->settings->game_resolution.x = mode.width;
        window = sfRenderWindow_create(mode, "Wolf3d", sfFullscreen, NULL);
        game->settings->fullscreen = true;
    } else {
        mode = (sfVideoMode){SCREEN_WIDTH, SCREEN_HEIGHT, 32};
        window = sfRenderWindow_create(mode, "Wolf3d", sfClose, NULL);
        game->settings->fullscreen = false;
    }
    fix_pos(game);
    init_render_ctx(game->render_ctx, game);
    game->settings->game_resolution.x = mode.width;
    game->settings->game_resolution.y = mode.height;
    game->window = window;
}
