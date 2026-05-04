/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** button event handler
*/
#include <stdlib.h>
#include "game.h"

static void handle_on_enter(const int hover, button_t *button)
{
    if (hover && !button->hovered && button->on_enter) {
        button->hovered = 1;
        button->on_enter(button);
    }
}

static void handle_on_leave(const int hover, button_t *button)
{
    if (hover && button->hovered && button->on_leave) {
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
