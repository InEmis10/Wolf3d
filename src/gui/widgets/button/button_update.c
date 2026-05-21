/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** button update
*/
#include "gui.h"
#include "widgets/button.h"

static void handle_btn_text_update(button_t *button)
{
    sfFloatRect bounds;

    if (!button || !button->text)
        return;
    bounds = sfRectangleShape_getGlobalBounds(button->rect);
    center_text_from_bounds(button->text, &bounds);
}

static void btn_sprite_update(button_t *button, sfVector2f *pos,
    sfVector2f *size)
{
    sfVector2u tex_size = {0};

    if (!button->sprite || !button->texture)
        return;
    sfRectangleShape_setTexture(button->rect, button->texture, sfTrue);
    scale_texture(button->texture, size, button->sprite);
    tex_size = sfTexture_getSize(button->texture);
    sfSprite_setScale(button->sprite, (sfVector2f){
            size->x / (float)tex_size.x,
            size->y / (float)tex_size.y
    });
    sfSprite_setOrigin(button->sprite, (sfVector2f) {
            (float)tex_size.x / 2.0f,
            (float)tex_size.y / 2.0f
    });
    sfSprite_setPosition(button->sprite, *pos);
}

static void rect_update(button_t *button, sfVector2f *pos,
    sfVector2f *size, sfVector2f *origin)
{
    sfRectangleShape_setFillColor(button->rect, button->color);
    sfRectangleShape_setPosition(button->rect, *pos);
    sfRectangleShape_setSize(button->rect, *size);
    sfRectangleShape_setOrigin(button->rect, *origin);
}

void button_update(button_t *button, sfVector2f *parent_size,
    sfVector2f *parent_pos)
{
    sfVector2f size = {0};
    sfVector2f pos = {0};
    sfVector2f origin = {0};
    sfFloatRect bounds;

    if (!button)
        return;
    bounds = sfRectangleShape_getGlobalBounds(button->rect);
    get_child_pos_scale(parent_size, &button->pscale, &pos);
    get_child_pos_offset(parent_pos, &pos, &button->poffset, &pos);
    get_child_size(parent_size, &button->sscale, &button->soffset, &size);
    set_origin_from_size(&size, &((sfVector2f){0.5f, 0.5f}), &origin);
    rect_update(button, &pos, &size, &origin);
    handle_btn_text_update(button);
    btn_sprite_update(button, &pos, &size);
    if (button->text)
        center_text_from_bounds(button->text, &bounds);
}
