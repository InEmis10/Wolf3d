/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** scale texture
*/
#include "gui.h"

void scale_texture(sfTexture *tex, sfVector2f *size, sfSprite *sprite)
{
    sfVector2u tex_size;

    if (!tex || !size || !sprite)
        return;
    tex_size = sfTexture_getSize(tex);
    if (tex_size.x == 0 || tex_size.y == 0)
        return;
    sfSprite_setScale(sprite, (sfVector2f){
            size->x / (float)tex_size.x,
            size->y / (float)tex_size.y
    });
}
