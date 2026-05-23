/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1 [WSL: Ubuntu]
** File description:
** restore_player
*/

#include "include.h"
#include "game.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>

void read_attributes(player_t *player)
{
    FILE *file = NULL;

    player->attributes = malloc(sizeof(player_attribute_t));
    file = fopen(".save/player/attributes.wlf", "r");
    if (file && player->attributes) {
        fread(player->attributes, sizeof(player_attribute_t), 1, file);
        fclose(file);
    }
}

void read_stats(player_t *player)
{
    FILE *file = NULL;

    player->stats = malloc(sizeof(player_stat_t));
    file = fopen(".save/player/stats.wlf", "r");
    if (file && player->stats) {
        fread(player->stats, sizeof(player_stat_t), 1, file);
        fclose(file);
    }
}

void read_currency(player_t *player)
{
    FILE *file = NULL;

    player->currency = malloc(sizeof(currency_t));
    file = fopen(".save/player/currency.wlf", "r");
    if (file && player->currency) {
        fread(player->currency, sizeof(currency_t), 1, file);
        fclose(file);
    }
}

player_t *restore_player(void)
{
    FILE *file = fopen(".save/player/player.wlf", "r");
    player_t *player = malloc(sizeof(player_t));

    if (!file) {
        free(player);
        return NULL;
    }
    if (file && player) {
        fread(player, sizeof(player_t), 1, file);
        read_attributes(player);
        read_stats(player);
        read_currency(player);
        fclose(file);
    }
    return player;
}
