/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** update
*/

#include "game.h"
#include <SFML/System/Clock.h>

static float get_delta_time(game_t *game)
{
    sfTime elapsed = sfClock_getElapsedTime(game->clock);
    float dt = sfTime_asSeconds(elapsed);

    if (dt < (1.0f / 60.0f))
        return 0;
    sfClock_restart(game->clock);
    return dt;
}

void update(game_t *game)
{
    float dt = get_delta_time(game);

    if (dt <= 0)
        return;
}
