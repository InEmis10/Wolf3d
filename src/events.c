/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** events
*/

#include <SFML/Graphics/RenderWindow.h>
#include "game.h"

void event(sfRenderWindow *window)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(window, &event)) {
        if (event.type == sfEvtClosed) {
            sfRenderWindow_close(window);
            return;
        }
        if (event.type == sfEvtKeyPressed && event.key.code == sfKeyEscape) {
            sfRenderWindow_close(window);
            return;
        }
    }
}
