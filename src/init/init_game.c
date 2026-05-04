/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** init_game
*/

#include "game.h"
#include <stdlib.h>

#include "include.h"

game_t *init_game(void)
{
    game_t *game = malloc(sizeof(game_t));

    if (!game)
        return NULL;
    game->clock = sfClock_create();
    game->map = init_map();
    game->player = init_player();
    if (init_gui(game) == EXIT_ERROR)
        free(game);
    return game;
}
