/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** free_game
*/

#include "game.h"
#include <SFML/Graphics/RenderWindow.h>
#include <stdlib.h>
#include "gui.h"

void free_frame_list(gui_t *gui)
{
    if (!gui)
        return;
    free_frame(gui->frames[GUI_MAIN_MENU]);
    free(gui);
}

void free_game(game_t *game)
{
    if (game && game->player)
        free_player(game->player);
    if (game && game->map)
        free_map(game->map);
    if (game && game->clock)
        sfClock_destroy(game->clock);
    if (game && game->window)
        sfRenderWindow_destroy(game->window);
    if (game && game->guis)
        free_frame_list(game->guis);
    if (game)
        free(game);
}
