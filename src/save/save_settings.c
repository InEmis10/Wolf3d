/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** save_settings
*/

#include "include.h"
#include "game.h"
#include <sys/stat.h>
#include <sys/types.h>
#include <stdio.h>
#include <errno.h>
#include <unistd.h>

void save_settings(game_t *game)
{
    FILE *file = NULL;

    mkdir("./.save", 0775);
    file = fopen(SETTINGS_SET_PATH, "w");
    fwrite(game->settings, sizeof(player_settings_t), 1, file);
    fclose(file);
}
