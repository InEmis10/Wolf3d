/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** free gui texture
*/
#include <stdlib.h>
#include "gui.h"

void free_gui_texture(texture_t *texture)
{
    if (!texture)
        return;
    sfTexture_destroy(texture->play_btn);
    sfTexture_destroy(texture->settings_btn);
    free(texture);
}
