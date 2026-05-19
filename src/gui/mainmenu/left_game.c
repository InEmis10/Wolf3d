/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** main menu play_button
*/
#include <stdio.h>
#include "game.h"
#include "gui/main_menu.h"
#include "widgets/button.h"
#include "widgets/frame.h"

static void open_settings(game_t *game, button_t *left_game)
{
    if (!game || !left_game)
        return;
    close_window(game);
}

static void on_enter(button_t *left_game)
{
    if (!left_game || !left_game->rect)
        return;
    left_game->sscale = (sfVector2f){
        left_game->sscale.x * ENTER_SCALE,
        left_game->sscale.y * ENTER_SCALE
    };
}

static void on_leave(button_t *left_game)
{
    if (!left_game || !left_game->rect)
        return;
    left_game->sscale = left_game->init_sscale;
}

static void init_settings_button_data(game_t *game, button_t *left_game)
{
    left_game->sscale = (sfVector2f) {0.2f, 0.2f};
    left_game->pscale = (sfVector2f) {0.5f, 0.5f};
    left_game->soffset = (sfVector2f) {0, 0};
    left_game->poffset = (sfVector2f) {0, 0};
    left_game->origin = (sfVector2f) {0.5f, 0.5f};
    left_game->init_sscale = left_game->sscale;
    left_game->color = sfTransparent;
    left_game->visible = 1;
    left_game->texture = game->gui_tex->settings_btn;
    left_game->sprite = sfSprite_create();
    left_game->nav_hovered = false;
    sfSprite_setTexture(left_game->sprite, left_game->texture, sfTrue);
}

void left_button_init(game_t *game, const frame_t *main_menu)
{
    button_t *left_game = &main_menu->buttons[2];
    sfVector2f origin = {ORIGIN_X, ORIGIN_Y};

    if (!left_game)
        return;
    left_game->rect = sfRectangleShape_create();
    sfRectangleShape_setOrigin(left_game->rect, origin);
    sfRectangleShape_setFillColor(left_game->rect, sfGreen);
    left_game->on_click = open_settings;
    left_game->on_enter = on_enter;
    left_game->on_leave = on_leave;
    left_game->hovered = 0;
    left_game->window = game->window;
    left_game->btn_id = 1;
    init_settings_button_data(game, left_game);
}
