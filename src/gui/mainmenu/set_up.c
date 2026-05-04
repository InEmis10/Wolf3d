/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** set up main menu
*/
#include "game.h"
#include "include.h"
#include "render.h"
#include "gui/main_menu.h"

static int render_background(game_t *game)
{
    sfRenderWindow_clear(game->window, sfBlack);
    draw_walls(game);
    sfRenderWindow_display(game->window);
    return EXIT_SUCCESS;
}

static void init_buttons(frame_t *main_menu)
{
    play_button_init(main_menu);
}

frame_t *create_render_main_menu(game_t *game)
{
    frame_t *main_menu = create_frame(1, 0, 0);

    if (!main_menu)
        return NULL;
    main_menu->parent = game;
    init_buttons(main_menu);
    return main_menu;
}

int render_main_menu(game_t *game)
{
    frame_t *main_menu = NULL;

    if (!game || !game->guis || !game->guis->frames[GUI_MAIN_MENU])
        return EXIT_ERROR;
    render_background(game);
    main_menu = game->guis->frames[GUI_MAIN_MENU];
    for (int i = 0; i < main_menu->button_count; i++) {
        sfRenderWindow_drawRectangleShape(game->window,
            main_menu->buttons[i].rect, NULL);
    }
    return EXIT_SUCCESS;
}
