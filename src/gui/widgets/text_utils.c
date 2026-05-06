/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** text utils
*/
#include <stdio.h>
#include "gui.h"

void set_text(sfText *text, char *str, sfColor *color)
{
    if (str)
        sfText_setString(text, str);
    if (color)
        sfText_setColor(text, *color);
}

void center_text_from_rect(sfText *text, sfRectangleShape *rect)
{
    sfVector2f pos = sfRectangleShape_getPosition(rect);
    sfFloatRect bounds;

    bounds = sfText_getLocalBounds(text);
    sfText_setOrigin(text, (sfVector2f){
            bounds.left + bounds.width / 2.0f,
            bounds.top + bounds.height / 2.0f
    });
    sfText_setPosition(text, pos);
}
