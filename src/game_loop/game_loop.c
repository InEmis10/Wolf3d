/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** game_loop
*/

#include <SFML/Graphics/RenderWindow.h>
#include "game.h"

void game_loop(game_t *game)
{
    float dt = get_delta_time(game);
    int old = 0;

    while (sfRenderWindow_isOpen(game->window)) {
        dt = get_delta_time(game);
        event(game);
        if (game->player->gui_id == GUI_NONE) {
            update(game, dt);
            display(game);
        }
        controller_move(game, dt);
        old = mouse_move(game, dt, old);
        sfRenderWindow_clear(game->window, sfBlack);
        draw_gui(game);
        sfRenderWindow_display(game->window);
    }
}
