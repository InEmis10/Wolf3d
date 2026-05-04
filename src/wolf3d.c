/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** wolf3d
*/

#include "include.h"
#include "game.h"
#include <SFML/Graphics/RenderWindow.h>

int wolf3d(void)
{
    sfVideoMode mode = {800, 600, 32};
    sfRenderWindow *window = sfRenderWindow_create(mode, "Wolf3d",
        sfDefaultStyle | sfClose | sfFullscreen , NULL);
    game_t *game = NULL;

    game = init_game();
    if (!game || !game->player || !game->map || !window) {
        free_game(game);
        return EXIT_ERROR;
    }
    game->window = window;
    game_loop(game);
    free_game(game);
    return EXIT_SUCCESS;
}
