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
    player_t *player = NULL;

    if (!window)
        return EXIT_ERROR;
    player = init_player();
    if (!player)
        return EXIT_ERROR;
    game_loop(window, player);
    free_game(player, window);
    return EXIT_SUCCESS;
}
