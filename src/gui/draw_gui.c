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
#include "gui/pause_menu.h"

static const gui_call_t gui_funcs[GUI_COUNT] = {
    [GUI_NONE] = NULL,
    [GUI_MAIN_MENU] = render_main_menu,
    [GUI_PAUSE] = render_pause,
};

static const gui_event_t gui_events[GUI_COUNT] = {
    [GUI_NONE] = NULL,
    [GUI_MAIN_MENU] = main_menu_event,
    [GUI_PAUSE] = pause_menu_event,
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

void gui_events_handle(game_t *game, sfEvent *event)
{
    frame_t *displayed;
    int guiid = 0;
    gui_event_t ev_call = NULL;

    if (!game || !game->guis || !game->player)
        return;
    guiid = game->player->gui_id;
    if (guiid == GUI_NONE)
        return;
    displayed = game->guis->frames[guiid];
    ev_call = gui_events[guiid];
    if (ev_call)
        ev_call(game, event, displayed);
    handle_button_event(displayed, event, game);
}

int init_gui(game_t *game)
{
    if (!game)
        return EXIT_ERROR;
    game->guis = malloc(sizeof(gui_t));
    if (!game->guis)
        return EXIT_ERROR;
    game->guis->frames[GUI_NONE] = NULL;
    game->guis->frames[GUI_MAIN_MENU] = create_render_main_menu(game);
    game->guis->frames[GUI_PAUSE] = create_render_pause(game);
    return EXIT_SUCCESS;
}
