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
    player_settings_t *settings = NULL;

    restore_settings(settings);
    if (settings)
        return settings;
    settings = malloc(sizeof(player_settings_t) * 1);
    settings->brightness = 50;
    settings->fov = FOV;
    settings->fps = FPS;
    settings->fullscreen = sfFalse;
    settings->game_resolution = (sfVector2i){SCREEN_WIDTH, SCREEN_HEIGHT};
    settings->sens = DEFAULT_SENS;
    settings->volume = DEFAULT_VOLUME;
    return settings;
}
