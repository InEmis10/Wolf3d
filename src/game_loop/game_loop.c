/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** game_loop
*/

#include <SFML/Graphics/RenderWindow.h>
#include "game.h"

void game_loop(sfRenderWindow *window, game_t *game)
{
    while (sfRenderWindow_isOpen(window)) {
        // update(game);
        display(window, game);
        event(window, game);
    }
}
