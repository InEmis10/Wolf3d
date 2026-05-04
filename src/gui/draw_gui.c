/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** draw gui
*/
#include <stdlib.h>
#include "game.h"
#include "include.h"
#include "gui/main_menu.h"

static const gui_call_t gui_funcs[GUI_COUNT] = {
    [GUI_NONE] = NULL,
    [GUI_MAIN_MENU] = render_main_menu,
    [GUI_PAUSE] = render_pause,
};

int draw_gui(game_t *game)
{
    enum gui_id id = game->player->gui_id;

    if (id < 0 || id >= GUI_COUNT)
        return EXIT_ERROR;
    if (gui_funcs[id])
        gui_funcs[id](game);
    return EXIT_SUCCESS;
}

void gui_events(game_t *game, sfEvent event)
{
    frame_t *displayed;

    if (!game || !game->guis || !game->player)
        return;
    if (game->player->gui_id == GUI_NONE)
        return;
    displayed = game->guis->frames[game->player->gui_id];
    handle_button_event(displayed, event, game);
}

int init_gui(game_t *game)
{
    frame_t *main_menu = NULL;

    if (!game)
        return EXIT_ERROR;
    game->guis = malloc(sizeof(gui_t));
    if (!game->guis)
        return EXIT_ERROR;
    main_menu = create_render_main_menu(game);
    game->guis->frames[GUI_NONE] = NULL;
    game->guis->frames[GUI_MAIN_MENU] = main_menu;
    game->guis->frames[GUI_PAUSE] = NULL;
    return EXIT_SUCCESS;
}
