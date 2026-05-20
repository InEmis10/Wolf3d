/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** GUI asset loader
*/
#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "gui.h"

void load_gui_asset(game_t *game)
{
    texture_t *gui_tex = malloc(sizeof(texture_t));

    if (!gui_tex) {
        game->gui_tex = NULL;
        return;
    }
    game->gui_tex = gui_tex;
    gui_tex->play_btn = sfTexture_createFromFile(TEXTURE_1, NULL);
    gui_tex->settings_btn = sfTexture_createFromFile(TEXTURE_2, NULL);
    gui_tex->resume_btn = sfTexture_createFromFile(TEXTURE_3, NULL);
    gui_tex->quit_btn = sfTexture_createFromFile(TEXTURE_4, NULL);
    gui_tex->menu_btn = sfTexture_createFromFile(TEXTURE_5, NULL);
}
