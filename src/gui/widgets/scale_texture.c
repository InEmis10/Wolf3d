/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** scale texture
*/
#include "gui.h"

void scale_texture(sfTexture *tex, sfRectangleShape *rect, sfSprite *sprite)
{
    sfVector2u tex_size = sfTexture_getSize(tex);
    sfVector2f rect_size = sfRectangleShape_getSize(rect);

    sfSprite_setScale(sprite, (sfVector2f){(rect_size.x / (float) tex_size.x),
            (rect_size.y / (float) tex_size.y)});
}
