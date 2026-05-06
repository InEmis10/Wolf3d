/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** is_valid
*/

#include "game.h"
#include "render.h"

int is_valid_sprite(sprite_t *sp, sprite_proj_t *p)
{
    sfVector2u size = sfImage_getSize(sp->texture);

    if (!sp->texture || p->height <= 0 || p->width <= 0)
        return 0;
    if (size.x == 0 || size.y == 0)
        return 0;
    return 1;
}
