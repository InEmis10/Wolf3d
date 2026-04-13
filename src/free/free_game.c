/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** free_game
*/

#include "game.h"
#include <SFML/Graphics/RenderWindow.h>

void free_game(sfRenderWindow *window, game_t *game)
{
    if (game && game->player)
        free_player(game->player);
    if (game && game->map)
        free_map(game->map);
    if (window)
        sfRenderWindow_destroy(window);
}
