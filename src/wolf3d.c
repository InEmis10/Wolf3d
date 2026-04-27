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
        sfDefaultStyle | sfResize | sfClose, NULL);
    game_t *game = NULL;

    game = init_game();
    if (!game || !game->player || !game->map || !window) {
        free_game(window, game);
        return EXIT_ERROR;
    }
    game_loop(window, game);
    free_game(window, game);
    return EXIT_SUCCESS;
}
