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

void center_text_from_bounds(sfText *text, sfFloatRect *bounds)
{
    sfFloatRect text_bounds;

    if (!text)
        return;
    text_bounds = sfText_getLocalBounds(text);
    sfText_setOrigin(text, (sfVector2f){
            text_bounds.left + text_bounds.width / 2.0f,
            text_bounds.top + text_bounds.height / 2.0f
    });
    sfText_setPosition(text, (sfVector2f){
            bounds->left + bounds->width / 2.0f,
            bounds->top + bounds->height / 2.0f
    });
}
