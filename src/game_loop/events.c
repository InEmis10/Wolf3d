/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** events
*/

#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Window/Cursor.h>
#include <math.h>
#include "game.h"

#include <stdio.h>

static void handle_light(game_t *game)
{
    if (game->player->light == 0)
        game->player->light = 6.0;
    else
        game->player->light = 0;
}

void event(game_t *game)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(game->window, &event)) {
        gui_events(game, event);
        if (event.type == sfEvtClosed) {
            sfRenderWindow_close(game->window);
            return;
        }
        if (event.type == sfEvtKeyPressed && event.key.code == sfKeyEscape) {
            sfRenderWindow_close(game->window);
            return;
        }
        if ((event.type == sfEvtKeyPressed && event.key.code == sfKeyC) ||
            (event.type == sfEvtJoystickButtonPressed &&
            event.joystickButton.button == X_BUTTON)) {
            handle_light(game);
        }
    }
}
