/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** game_loop
*/

#include <SFML/Graphics/RenderWindow.h>
#include "game.h"

void game_loop(sfRenderWindow *window, player_t *player)
{
    while (sfRenderWindow_isOpen(window)) {
        // update();
        display(window);
        event(window);
    }
}
