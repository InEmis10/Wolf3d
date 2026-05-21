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

static void on_click(game_t *game, button_t *back)
{
    if (!game || !back || !game->player)
        return;
    game->player->gui_id = 1;
    game->running = false;
}

static void on_enter(button_t *back)
{
    if (!back || !back->rect)
        return;
    back->sscale = (sfVector2f){
        back->sscale.x * ENTER_SCALE,
        back->sscale.y * ENTER_SCALE
    };
}

static void on_leave(button_t *back)
{
    if (!back || !back->rect)
        return;
    back->sscale = back->init_sscale;
}

static void init_player_button_data(game_t *game, button_t *back)
{
    back->sscale = (sfVector2f) {0.2f, 0.2f};
    back->pscale = (sfVector2f) {0.5f, 0.6f};
    back->soffset = (sfVector2f) {0, 0};
    back->poffset = (sfVector2f) {0, 0};
    back->origin = (sfVector2f) {0.5f, 0.5f};
    back->init_sscale = back->sscale;
    back->color = sfTransparent;
    back->visible = 1;
    back->texture = game->gui_tex->menu_btn;
    back->sprite = sfSprite_create();
    back->nav_hovered = false;
    sfSprite_setColor(back->sprite, sfRed);
    sfSprite_setTexture(back->sprite, back->texture, sfTrue);
}

void back_button_init(game_t *game, const frame_t *pause_menu)
{
    button_t *back = &pause_menu->buttons[2];
    sfVector2f origin = {ORIGIN_X, ORIGIN_Y};

    if (!back)
        return;
    back->rect = sfRectangleShape_create();
    sfRectangleShape_setOrigin(back->rect, origin);
    sfRectangleShape_setFillColor(back->rect, sfGreen);
    back->on_click = on_click;
    back->on_enter = on_enter;
    back->on_leave = on_leave;
    back->hovered = 0;
    back->window = game->window;
    back->btn_id = 0;
    init_player_button_data(game, back);
}
