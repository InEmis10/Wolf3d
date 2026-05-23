/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** pause menu set up
*/
#include <unistd.h>

#include "game.h"
#include "include.h"
#include "render.h"
#include "gui/pause_menu.h"

static int render_background(game_t *game)
{
    draw_game(game);
    return EXIT_SUCCESS;
}

static void init_object(game_t *game, frame_t *pause_menu)
{
    back_button_init(game, pause_menu);
    continue_button_init(game, pause_menu);
    pause_settings_button_init(game, pause_menu);
}

frame_t *create_render_pause(game_t *game)
{
    frame_t *pause_menu = create_frame(game, BUTTON_COUNT, TEXT_COUNT,
        SPRITE_COUNT);

    if (!pause_menu)
        return NULL;
    pause_menu->color = (sfColor) {0, 0, 0, 1};
    pause_menu->size = (sfVector2f)
    {game->settings->game_resolution.x, game->settings->game_resolution.y};
    pause_menu->pos = (sfVector2f) {0, 0};
    pause_menu->rect = sfRectangleShape_create();
    sfRectangleShape_setOrigin(pause_menu->rect,
        (sfVector2f) {ORIGIN_X, ORIGIN_Y});
    init_object(game, pause_menu);
    return pause_menu;
}

int render_pause(game_t *game)
{
    frame_t *pause_menu = NULL;

    if (!game || !game->guis || !game->guis->frames[GUI_PAUSE])
        return EXIT_ERROR;
    render_background(game);
    pause_menu = game->guis->frames[GUI_PAUSE];
    pause_menu->size = (sfVector2f)
    {game->settings->game_resolution.x, game->settings->game_resolution.y};
    frame_update(game, pause_menu);
    return EXIT_SUCCESS;
}
