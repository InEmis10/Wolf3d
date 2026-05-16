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

static void play_game(game_t *game, button_t *play)
{
    if (!game || !play || !game->player)
        return;
    game->player->gui_id = 0;
    game->running = true;
}

static void on_enter(button_t *play)
{
    if (!play || !play->rect)
        return;
    play->sscale = (sfVector2f){
        play->sscale.x * ENTER_SCALE,
        play->sscale.y * ENTER_SCALE
    };
}

static void on_leave(button_t *play)
{
    if (!play || !play->rect)
        return;
    play->sscale = play->init_sscale;
}

static void init_player_button_data(game_t *game, button_t *play)
{
    play->sscale = (sfVector2f) {0.2f, 0.2f};
    play->pscale = (sfVector2f) {0.5f, 0.2f};
    play->soffset = (sfVector2f) {0, 0};
    play->poffset = (sfVector2f) {0, 0};
    play->origin = (sfVector2f) {0.5f, 0.5f};
    play->init_sscale = play->sscale;
    play->color = sfTransparent;
    play->visible = 1;
    play->texture = game->gui_tex->play_btn;
    play->sprite = sfSprite_create();
    play->nav_hovered = false;
    sfSprite_setTexture(play->sprite, play->texture, sfTrue);
}

void play_button_init(game_t *game, const frame_t *main_menu)
{
    button_t *play = &main_menu->buttons[0];
    sfVector2f origin = {ORIGIN_X, ORIGIN_Y};

    if (!play)
        return;
    play->rect = sfRectangleShape_create();
    sfRectangleShape_setOrigin(play->rect, origin);
    sfRectangleShape_setFillColor(play->rect, sfGreen);
    play->on_click = play_game;
    play->on_enter = on_enter;
    play->on_leave = on_leave;
    play->hovered = 0;
    play->window = game->window;
    play->btn_id = 0;
    init_player_button_data(game, play);
}
