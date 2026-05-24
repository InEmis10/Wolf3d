/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** change_res
*/

#include "game.h"
#include "render.h"
#include <string.h>
#include <stdio.h>

void set_res(game_t *game, sfRenderWindow *window)
{
    sfVideoMode mode = sfVideoMode_getDesktopMode();

    printf("%d / %d\n", mode.height, mode.width);
    if (!game->settings->fullscreen) {
        mode.height = game->settings->game_resolution.y;
        mode.width = game->settings->game_resolution.x;
        window = sfRenderWindow_create(mode, "Wolf3d", sfClose, NULL);
    } else {
        mode = (sfVideoMode){SCREEN_WIDTH, SCREEN_HEIGHT, 32};
        window = sfRenderWindow_create(mode, "Wolf3d", sfFullscreen, NULL);
    }
    game->window = window;
}

void change_res(game_t *game)
{
    sfRenderWindow *window = NULL;
    vect_t old = game->settings->game_resolution;

    printf("Type new resolution (XXXX/YYYY)\n");
    scanf("%d/%d", &(game->settings->game_resolution.x),
        &(game->settings->game_resolution.y));
    if (game->settings->game_resolution.y < 300 ||
        game->settings->game_resolution.x < 300) {
        printf("Too small window\n");
        game->settings->game_resolution = old;
        return;
    }
    sfRenderWindow_destroy(game->window);
    set_res(game, window);
    fix_pos(game);
    init_render_ctx(game->render_ctx, game);
}
