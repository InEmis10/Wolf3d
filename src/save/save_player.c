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
#include "errno.h"

void write_attributes(game_t *game)
{
    FILE *file = fopen(".save/player/attributes.wlf", "w");

    if (file && game->player->attributes) {
        fwrite(game->player->attributes, sizeof(player_attribute_t), 1, file);
        fclose(file);
    }
}

void write_stats(game_t *game)
{
    FILE *file = fopen(".save/player/stats.wlf", "w");

    if (file && game->player->stats) {
        fwrite(game->player->stats, sizeof(player_stat_t), 1, file);
        fclose(file);
    }
}

void write_currency(game_t *game)
{
    FILE *file = fopen(".save/player/currency.wlf", "w");

    if (file && game->player->currency) {
        fwrite(game->player->currency, sizeof(currency_t), 1, file);
        fclose(file);
    }
}

void save_player(game_t *game)
{
    FILE *file = NULL;

    if (game->player) {
        mkdir("./.save", 0775);
        mkdir("./.save/player", 0775);
        file = fopen(".save/player/player.wlf", "w");
        if (file) {
            fwrite(game->player, sizeof(player_t), 1, file);
            fclose(file);
        }
        write_stats(game);
        write_attributes(game);
        write_currency(game);
    }
}
