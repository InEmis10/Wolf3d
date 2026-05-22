/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** earthquake
*/

#include <stdio.h>
#include "game.h"
#include <stdlib.h>

static float reset_dt(game_t *game)
{
    sfTime time = sfClock_getElapsedTime(game->shake);
    float dt = sfTime_asSeconds(time);

    sfClock_restart(game->shake);
    return dt;
}

static float get_dt(game_t *game)
{
    sfTime time = sfClock_getElapsedTime(game->shake);
    float dt = sfTime_asSeconds(time);

    return dt;
}

void earthquake(game_t *game)
{
    if (game->earthquake && get_dt(game) >= 20.0f)
        game->earthquake = rand() % 4;
    if (get_dt(game) >= 40.0f && !game->earthquake) {
        game->earthquake = rand() % 4;
        reset_dt(game);
    }
}
