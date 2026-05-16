/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** aboslute size / absolute pos
*/

#include "gui.h"

sfVector2f button_get_absolute_position(const button_t *btn, sfVector2i *win_s)
{
    sfVector2f pos;

    pos.x = btn->poffset.x + btn->pscale.x * (float)win_s->x;
    pos.y = btn->poffset.y + btn->pscale.y * (float)win_s->y;
    return pos;
}

sfVector2f button_get_absolute_size(const button_t *btn, sfVector2u *win_s)
{
    sfVector2f size;

    size.x = btn->soffset.x + btn->sscale.x * (float)win_s->x;
    size.y = btn->soffset.y + btn->sscale.y * (float)win_s->y;
    return size;
}
