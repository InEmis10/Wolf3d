/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** close window
*/
#include "game.h"
#include "include.h"

void close_window(game_t *game, sfEvent *event)
{
    (void)event;
    if (game && game->window) {
        game->running = false;
        sfRenderWindow_close(game->window);
    }
}
