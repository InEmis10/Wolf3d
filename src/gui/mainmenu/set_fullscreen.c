/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** set_fullscreen
*/

#include "game.h"
#include "render.h"
#include <stdio.h>

void set_fullscreen(game_t *game)
{
    sfVideoMode mode = sfVideoMode_getDesktopMode();
    sfRenderWindow *window = NULL;

    sfRenderWindow_destroy(game->window);
    printf("%d / %d\n", mode.height, mode.width);
    if (!game->settings->fullscreen) {
        game->settings->game_resolution.y = mode.height;
        game->settings->game_resolution.x = mode.width;
        init_render_ctx(game->render_ctx, game);
        window = sfRenderWindow_create(mode,
            "Wolf3d", sfFullscreen, NULL);
    } else {
        window = sfRenderWindow_create(mode, "Wolf3d",
            sfClose, NULL);
    }
    game->window = window;
    game->settings->fullscreen = !game->settings->fullscreen;
}
