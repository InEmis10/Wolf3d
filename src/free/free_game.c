/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** free_game
*/

#include "game.h"
#include <SFML/Graphics/RenderWindow.h>
#include <stdlib.h>

void free_game(sfRenderWindow *window, game_t *game)
{
    if (game && game->player)
        free_player(game->player);
    if (game && game->map)
        free_map(game->map);
    if (game && game->clock)
        sfClock_destroy(game->clock);
    if (window)
        sfRenderWindow_destroy(window);
    if (game)
        free(game);
}
