/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** set pos from parent
*/
#include "gui.h"

void get_child_size(sfVector2f *parent_size, sfVector2f *child_scale,
    sfVector2f *child_offset, sfVector2f *dest)
{
    dest->x = parent_size->x * child_scale->x + child_offset->x;
    dest->y = parent_size->y * child_scale->y + child_offset->y;
}

void get_child_pos_scale(sfVector2f *parent_size,
    sfVector2f *child_scale, sfVector2f *dest)
{
    dest->x = parent_size->x * child_scale->x;
    dest->y = parent_size->y * child_scale->y;
}

void get_child_pos_offset(sfVector2f *parent_pos,
    sfVector2f *scaled_pos, sfVector2f *child_offset, sfVector2f *dest)
{
    dest->x = parent_pos->x + scaled_pos->x + child_offset->x;
    dest->y = parent_pos->y + scaled_pos->y + child_offset->y;
}

void set_origin_from_size(sfVector2f *size, sfVector2f *factor,
    sfVector2f *dest)
{
    dest->x = size->x * factor->x;
    dest->y = size->y * factor->y;
}
