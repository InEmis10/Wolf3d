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

static void play_game(game_t *game, button_t *button)
{
    if (!game || !button || !game->player)
        return;
    game->player->lock_camera = 0;
    game->player->lock_move = 0;
    game->player->gui_id = 0;
    game->running = true;
}

static void on_enter(button_t *button)
{
    const sfVector2f scale = {ENTER_SCALE, ENTER_SCALE};

    if (!button || !button->rect)
        return;
    sfRectangleShape_setScale(button->rect, scale);
}

static void on_leave(button_t *button)
{
    const sfVector2f scale = {LEAVE_SCALE, LEAVE_SCALE};

    if (!button || !button->rect)
        return;
    sfRectangleShape_setScale(button->rect, scale);
}

static void init_player_button_text(game_t *game, button_t *play, frame_t *main_menu)
{
    sfText *text = sfText_create();

    sfText_setFont(text, game->font->compacta);
    set_text(text, PLAY_TEXT, &sfWhite);
    center_text_from_rect(text, play->rect);
    main_menu->texts[0] = text;
}

void play_button_init(game_t *game, frame_t *main_menu)
{
    button_t *play = &main_menu->buttons[0];
    sfVector2f size = {200, 50};
    sfVector2f position = {((float) SCREEN_WIDTH / 2),
        (float) SCREEN_HEIGHT / 2};
    sfVector2f origin = {ORIGIN_X, ORIGIN_Y};

    if (!play)
        return;
    play->rect = sfRectangleShape_create();
    sfRectangleShape_setOrigin(play->rect, origin);
    sfRectangleShape_setPosition(play->rect, position);
    sfRectangleShape_setSize(play->rect, size);
    sfRectangleShape_setFillColor(play->rect, sfGreen);
    play->on_click = play_game;
    play->on_enter = on_enter;
    play->on_leave = on_leave;
    play->hovered = 0;
    init_player_button_text(game, play, main_menu);
}
