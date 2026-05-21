/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** aboslute size / absolute pos
*/

#include "gui.h"

sfVector2f get_absolute_value(sfVector2f *offset,
    sfVector2f *scale, sfVector2u *win_s)
{
    sfVector2f value;

    if (!win_s)
        return (sfVector2f){0, 0};
    value.x = offset->x + scale->x * (float)win_s->x;
    value.y = offset->y + scale->y * (float)win_s->y;
    return value;
}
