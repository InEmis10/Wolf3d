/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** main menu settings_button
*/
#include <stdio.h>

#include "game.h"
#include "gui/pause_menu.h"
#include "widgets/button.h"
#include "widgets/frame.h"

static void settings_view(game_t *game, button_t *settings)
{
    if (!game || !settings || !game->player)
        return;
    printf("Open settings\n");
}

static void on_enter(button_t *settings)
{
    if (!settings || !settings->rect)
        return;
    settings->sscale = (sfVector2f){
        settings->sscale.x * ENTER_SCALE,
        settings->sscale.y * ENTER_SCALE
    };
}

static void on_leave(button_t *settings)
{
    if (!settings || !settings->rect)
        return;
    settings->sscale = settings->init_sscale;
}

static void init_settings_button_data(game_t *game, button_t *settings)
{
    settings->sscale = (sfVector2f) {0.2f, 0.2f};
    settings->pscale = (sfVector2f) {0.5f, 0.45f};
    settings->soffset = (sfVector2f) {0, 0};
    settings->poffset = (sfVector2f) {0, 0};
    settings->origin = (sfVector2f) {0.5f, 0.5f};
    settings->init_sscale = settings->sscale;
    settings->color = sfTransparent;
    settings->visible = 1;
    settings->texture = game->gui_tex->settings_btn;
    settings->sprite = sfSprite_create();
    settings->nav_hovered = false;
    sfSprite_setTexture(settings->sprite, settings->texture, sfTrue);
}

void pause_settings_button_init(game_t *game, const frame_t *pause_menu)
{
    button_t *settings = &pause_menu->buttons[1];
    sfVector2f origin = {ORIGIN_X, ORIGIN_Y};

    if (!settings)
        return;
    settings->rect = sfRectangleShape_create();
    sfRectangleShape_setOrigin(settings->rect, origin);
    sfRectangleShape_setFillColor(settings->rect, sfGreen);
    settings->on_click = settings_view;
    settings->on_enter = on_enter;
    settings->on_leave = on_leave;
    settings->hovered = 0;
    settings->window = game->window;
    settings->btn_id = 0;
    init_settings_button_data(game, settings);
}
