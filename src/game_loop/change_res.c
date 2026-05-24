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


void change_res(game_t *game)
{
    sfVideoMode mode = sfVideoMode_getDesktopMode();
    sfRenderWindow *window = NULL;

    printf("Type new resolution (XXXX/YYYY)\n");
    scanf("%d/%d", &(game->settings->game_resolution.x),
        &(game->settings->game_resolution.y));
    sfRenderWindow_destroy(game->window);
    printf("%d / %d\n", mode.height, mode.width);
    if (!game->settings->fullscreen) {
        mode.height = game->settings->game_resolution.y;
        mode.width = game->settings->game_resolution.x;
        window = sfRenderWindow_create(mode, "Wolf3d", sfClose, NULL);
    } else {
        mode = (sfVideoMode){SCREEN_WIDTH, SCREEN_HEIGHT, 32};
        window = sfRenderWindow_create(mode, "Wolf3d", sfFullscreen, NULL);
    }
    fix_pos(game);
    init_render_ctx(game->render_ctx, game);
    game->window = window;
}
