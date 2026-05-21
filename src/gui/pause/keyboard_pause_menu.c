/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** key board nav handling
*/
#include <stdbool.h>
#include <stdio.h>

#include "game.h"
#include "gui.h"
#include "gui/pause_menu.h"

static void handle_key_enter(game_t *game, const sfEvent *event,
    frame_t *frame)
{
    button_t *button = NULL;

    if (event->key.code != sfKeyReturn)
        return;
    if (frame->nav_button < BUTTON_COUNT && frame->nav_button >= 0) {
        button = &frame->buttons[frame->nav_button];
        if (button->on_click)
            button->on_click(game, button);
    }
}

static void handle_key_up(const sfEvent *event, frame_t *frame)
{
    button_t *button = NULL;

    if (event->key.code == sfKeyUp) {
        button = &frame->buttons[frame->nav_button];
        button->nav_hovered = false;
        button->on_leave(button);
        if (frame->nav_button - 1 >= 0)
            frame->nav_button -= 1;
        button = &frame->buttons[frame->nav_button];
        button->on_enter(button);
        button->nav_hovered = true;
    }
}

static void handle_key_down(const sfEvent *event, frame_t *frame)
{
    button_t *button = NULL;

    if (event->key.code == sfKeyDown) {
        button = &frame->buttons[frame->nav_button];
        button->nav_hovered = false;
        button->on_leave(button);
        if (frame->nav_button + 1 < BUTTON_COUNT)
            frame->nav_button += 1;
        button = &frame->buttons[frame->nav_button];
        button->on_enter(button);
        button->nav_hovered = true;
    }
}

static void handle_key_escape(const sfEvent *event, game_t *game)
{
    if (event->key.code != sfKeyEscape || !game || !game->player)
        return;
    printf("ESCAPE PRESSED\n");
    game->player->gui_id = GUI_NONE;
    game->running = true;
}

static void keyboard_nav(game_t *game, const sfEvent *event, frame_t *frame)
{
    button_t *button = NULL;

    if (!frame || !game || !event)
        return;
    if (event->type != sfEvtKeyPressed)
        return;
    if (frame->nav_init == false) {
        button = &frame->buttons[frame->nav_button];
        button->on_enter(button);
        frame->nav_init = true;
        button->nav_hovered = true;
    }
    handle_key_enter(game, event, frame);
    handle_key_up(event, frame);
    handle_key_down(event, frame);
    handle_key_escape(event, game);
}

void pause_menu_event(game_t *game, sfEvent *event, frame_t *frame)
{
    keyboard_nav(game, event, frame);
}
