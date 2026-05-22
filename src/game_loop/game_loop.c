/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** game_loop
*/

#include <stdio.h>
#include <SFML/Graphics/RenderWindow.h>
#include "game.h"

void game_loop(game_t *game)
{
    int old = game->settings->game_resolution.x / 2;

    while (sfRenderWindow_isOpen(game->window)) {
        game->dt = get_delta_time(game);
        event(game);
        sfRenderWindow_clear(game->window, sfBlack);
        if (game->running) {
            sfRenderWindow_setMouseCursorVisible(game->window, sfFalse);
            sfRenderWindow_setMouseCursorGrabbed(game->window, sfTrue);
            update(game, game->dt);
            display(game);
            controller_move(game, game->dt);
            old = mouse_move(game, old);
        } else {
            sfRenderWindow_setMouseCursorVisible(game->window, sfTrue);
            sfRenderWindow_setMouseCursorGrabbed(game->window, sfFalse);
        }
        draw_gui(game);
        sfRenderWindow_display(game->window);
    }
}
