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
    while (sfRenderWindow_isOpen(game->window)) {
        event(game);
        sfRenderWindow_clear(game->window, sfBlack);
        if (game->player->gui_id == GUI_NONE) {
            update(game);
            display(game);
        }
        draw_gui(game);
        sfRenderWindow_display(game->window);
    }
}
