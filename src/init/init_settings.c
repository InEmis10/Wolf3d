/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** init_settings
*/

#include "include.h"
#include "game.h"
#include "default_values.h"
#include <stdlib.h>

player_settings_t *init_settings(void)
{
    player_settings_t *settings = restore_settings();

    if (!settings){
        settings = calloc(1, sizeof(player_settings_t));
        settings->brightness = 50;
        settings->fov = FOV;
        settings->fps = FPS;
        settings->fullscreen = sfFalse;
        settings->game_resolution.x = SCREEN_WIDTH;
        settings->game_resolution.y = SCREEN_HEIGHT;
        settings->sens = DEFAULT_SENS;
        settings->volume = DEFAULT_VOLUME;
        settings->cam_smooth = true;
        settings->sprint_enable = true;
    }
    return settings;
}
