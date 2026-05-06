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

void restore_settings(player_settings_t *settings)
{
    FILE *file = fopen(SETTINGS_SET_PATH, "r");

    settings = malloc(sizeof(player_settings_t) * 1);
    if (!file || errno == 2){
        if (file)
            fclose(file);
        if (settings)
            free(settings);
        settings = NULL;
        return;
    }
    fread(settings, sizeof(player_settings_t), 1, file);
    fclose(file);
    printf("Save restored\n");
}
