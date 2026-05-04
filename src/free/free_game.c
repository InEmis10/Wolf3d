/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** free_game
*/

#include "game.h"
#include <SFML/Graphics.h>
#include <SFML/Graphics/RenderWindow.h>
#include <stdlib.h>

void destroy_images(game_t *game)
{
    for (int i = 0; i < game->num_sprites; i++) {
        if (game->sprites[i].texture)
            sfImage_destroy(game->sprites[i].texture);
    }
}

void free_game(sfRenderWindow *window, game_t *game)
{
    if (game && game->player)
        free_player(game->player);
    if (game && game->map)
        free_map(game->map);
    if (game && game->clock)
        sfClock_destroy(game->clock);
    if (game && game->sprites) {
        destroy_images(game);
        free(game->sprites);
    }
    if (window)
        sfRenderWindow_destroy(window);
    if (game)
        free(game);
}
