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
    FILE *file = fopen(strcpy(PLAYER_SAVE_PATH, "attibutes.wlf"), "w");

    if (file) {
        fread(player->attributes, sizeof(player_attribute_t), 1, file);
        fclose(file);
    }
}

void read_stats(player_t *player)
{
    FILE *file = fopen(strcpy(PLAYER_SAVE_PATH, "stats.wlf"), "w");

    if (file) {
        fread(player->stats, sizeof(player_stat_t), 1, file);
        fclose(file);
    }
}

void read_currency(player_t *player)
{
    FILE *file = fopen(strcpy(PLAYER_SAVE_PATH, "currency.wlf"), "w");

    if (file) {
        fread(player->currency, sizeof(currency_t), 1, file);
        fclose(file);
    }
}

player_t *restore_player(void)
{
    FILE *file = fopen(strcpy(PLAYER_SAVE_PATH, "player.wlf"), "r");
    player_t *player = calloc(1, sizeof(player_t));

    if (!file || !player){
        if (file)
            fclose(file);
        if (player) {
            free(player);
            player = NULL;
        }
        return NULL;
    }
    read_attributes(player);
    read_stats(player);
    read_currency(player);
    fread(player->attributes, sizeof(player_t), 1, file);
    fclose(file);
    return player;
}
