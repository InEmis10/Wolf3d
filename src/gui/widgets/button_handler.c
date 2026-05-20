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

static void handle_on_enter(const int hover, button_t *button, frame_t *frame)
{
    button_t *nav_btn;

    if (hover && !button->hovered && button->on_enter &&
        !button->nav_hovered) {
        nav_btn = &frame->buttons[frame->nav_button];
        if (nav_btn->nav_hovered) {
            nav_btn->on_leave(nav_btn);
            nav_btn->nav_hovered = false;
            frame->nav_button = button->btn_id;
        }
        button->hovered = true;
        button->on_enter(button);
    }
}

static void handle_on_leave(const int hover, button_t *button)
{
    if (!hover && button->hovered && button->on_leave &&
        !button->nav_hovered) {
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

static void handle_btn_text_update(button_t *button)
{
    sfFloatRect bounds;
    if (!button || !button->text || !button->rect)
        return;
    bounds = sfRectangleShape_getGlobalBounds(button->rect);
    center_text_from_bounds(button->text, &bounds);
}

void btn_sprite_update(button_t *button, sfVector2f *pos, sfVector2f *size)
{
    sfVector2u tex_size = {0};

    sfRectangleShape_setTexture(button->rect, button->texture, sfTrue);
    scale_texture(button->texture, button->rect, button->sprite);
    if (!button->sprite || !button->texture)
        return;
    tex_size = sfTexture_getSize(button->texture);
    sfSprite_setScale(button->sprite, (sfVector2f) {
            size->x / (float) tex_size.x,
            size->y / (float) tex_size.y
    });
    sfSprite_setOrigin(button->sprite, (sfVector2f) {
            (float) tex_size.x / 2.0f,
            (float) tex_size.y / 2.0f
    });
    sfSprite_setPosition(button->sprite, *pos);
}

void free_button(button_t *button)
{
    if (!button)
        return;
    if (button->sprite)
        sfSprite_destroy(button->sprite);
    if (button->text)
        sfText_destroy(button->text);
    if (button->rect)
        sfRectangleShape_destroy(button->rect);
}

void handle_button_event(frame_t *frame, const sfEvent evt, game_t *game)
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
        handle_on_enter(is_hover, button, frame);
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
    handle_btn_text_update(button);
    btn_sprite_update(button, &pos, &size);
}
