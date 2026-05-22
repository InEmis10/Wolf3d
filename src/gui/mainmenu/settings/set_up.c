/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** set_up
*/

#include "gui/main_menu.h"
#include "gui.h"
#include "game.h"
#include <stdio.h>

void init_settings_screen(game_t *game, sfView *settings)
{
    sfRenderWindow_setView(game->window, settings);
    sfView_zoom(settings, 2);
    printf("IN\n");
}

void display_settings(game_t *game)
{
    sfView *settings = sfView_create();
    sfView *game_view = sfView_create();

    game->game_view = game_view;
    sfRenderWindow_setView(game->window, game_view);
    //sfRenderWindow_setView(game->window, game_view);
    //init_settings_screen(game, settings);
}
