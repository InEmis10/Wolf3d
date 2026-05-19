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

static void on_click(game_t *game, button_t *continu)
{
    if (!game || !continu || !game->player)
        return;
    game->player->gui_id = 0;
    game->running = true;
}

static void on_enter(button_t *continu)
{
    if (!continu || !continu->rect)
        return;
    continu->sscale = (sfVector2f){
        continu->sscale.x * ENTER_SCALE,
        continu->sscale.y * ENTER_SCALE
    };
}

static void on_leave(button_t *continu)
{
    if (!continu || !continu->rect)
        return;
    continu->sscale = continu->init_sscale;
}

static void init_player_button_data(game_t *game, button_t *continu)
{
    continu->sscale = (sfVector2f) {0.2f, 0.2f};
    continu->pscale = (sfVector2f) {0.5f, 0.2f};
    continu->soffset = (sfVector2f) {0, 0};
    continu->poffset = (sfVector2f) {0, 0};
    continu->origin = (sfVector2f) {0.5f, 0.5f};
    continu->init_sscale = continu->sscale;
    continu->color = sfTransparent;
    continu->visible = 1;
    continu->texture = game->gui_tex->play_btn;
    continu->sprite = sfSprite_create();
    continu->nav_hovered = false;
    sfSprite_setTexture(continu->sprite, continu->texture, sfTrue);
}

void play_button_init(game_t *game, const frame_t *pause_menu)
{
    button_t *play = &pause_menu->buttons[0];
    sfVector2f origin = {ORIGIN_X, ORIGIN_Y};

    if (!play)
        return;
    play->rect = sfRectangleShape_create();
    sfRectangleShape_setOrigin(play->rect, origin);
    sfRectangleShape_setFillColor(play->rect, sfGreen);
    play->on_click = on_click;
    play->on_enter = on_enter;
    play->on_leave = on_leave;
    play->hovered = 0;
    play->window = game->window;
    play->btn_id = 0;
    init_player_button_data(game, play);
}
