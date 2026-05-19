/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1 [WSL: Ubuntu]
** File description:
** save_player
*/

#include "include.h"
#include "game.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/stat.h>

void write_attributes(game_t *game)
{
    FILE *file = fopen(strcpy(PLAYER_SAVE_PATH, "attibutes.wlf"), "w");

    if (file) {
        fwrite(game->player->attributes, sizeof(player_attribute_t), 1, file);
        fclose(file);
    }
}

void write_stats(game_t *game)
{
    FILE *file = fopen(strcpy(PLAYER_SAVE_PATH, "stats.wlf"), "w");

    if (file) {
        fwrite(game->player->stats, sizeof(player_stat_t), 1, file);
        fclose(file);
    }
}

void write_currency(game_t *game)
{
    FILE *file = fopen(strcpy(PLAYER_SAVE_PATH, "currency.wlf"), "w");

    if (file) {
        fwrite(game->player->currency, sizeof(currency_t), 1, file);
        fclose(file);
    }
}

void save_player(game_t *game)
{
    FILE *file = NULL;

    mkdir("./.save", 0775);
    mkdir("./.save/player", 0775);
    file = fopen(strcpy(PLAYER_SAVE_PATH, "player.wlf"), "w");
    write_attributes(game);
    write_stats(game);
    write_currency(game);
    fwrite(game->player->attributes, sizeof(player_settings_t), 1, file);
    fclose(file);
}
