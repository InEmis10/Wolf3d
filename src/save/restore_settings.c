/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** save_settings
*/

#include "include.h"
#include "game.h"
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

player_settings_t *restore_settings(void)
{
    FILE *file = fopen(SETTINGS_SET_PATH, "r");
    player_settings_t *settings = calloc(1, sizeof(player_settings_t));

    if (!file || !settings){
        if (file)
            fclose(file);
        if (settings) {
            free(settings);
            settings = NULL;
        }
        return NULL;
    }
    fread(settings, sizeof(player_settings_t), 1, file);
    fclose(file);
    printf("Save restored\n");
    return settings;
}
