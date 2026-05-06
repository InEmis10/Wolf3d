/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** button event handler
*/
#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "gui.h"

static void handle_on_enter(const int hover, button_t *button)
{
    if (hover && !button->hovered && button->on_enter) {
        button->hovered = 1;
        button->on_enter(button);
    }
}

static void handle_on_leave(const int hover, button_t *button)
{
    if (!hover && button->hovered && button->on_leave) {
        button->hovered = 0;
        button->on_leave(button);
    }
}

static void handle_on_click(const int hover, button_t *button, game_t *game,
    const sfEvent *event)
{
    if (hover && event->type == sfEvtMouseButtonReleased &&
        button->on_click) {
        button->on_click(game, button);
    }
}

void handle_button_event(const frame_t *frame, const sfEvent evt, game_t *game)
{
    sfVector2i mouse_pos = sfMouse_getPosition((sfWindow *) game->window);
    button_t *button = NULL;
    sfFloatRect bounds;
    int is_hover = 0;

    for (int i = 0; i < frame->button_count; i++) {
        button = &frame->buttons[i];
        bounds = sfRectangleShape_getGlobalBounds(button->rect);
        is_hover = sfFloatRect_contains(
            &bounds, (float) mouse_pos.x, (float) mouse_pos.y);
        handle_on_enter(is_hover, button);
        handle_on_leave(is_hover, button);
        handle_on_click(is_hover, button, game, &evt);
    }
}

void button_update(button_t *button, sfVector2f *parent_size,
    sfVector2f *parent_pos)
{
    sfVector2f size = {0};
    sfVector2f pos = {0};
    sfVector2f origin = {0};

    get_child_pos_scale(parent_size, &button->pscale, &pos);
    get_child_pos_offset(parent_pos, &pos, &button->poffset, &pos);
    get_child_size(parent_size, &button->sscale, &button->soffset, &size);
    sfRectangleShape_setFillColor(button->rect, button->color);
    sfRectangleShape_setPosition(button->rect, pos);
    sfRectangleShape_setSize(button->rect, size);
    set_origin_from_size(&size, &((sfVector2f) {0.5f, 0.5f}), &origin);
    sfRectangleShape_setOrigin(button->rect, origin);
}
