/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** score logic
*/

#include "score.h"
#include "game.h"

int score_compute(game_score_t *gs)
{
    if (!gs)
        return 0;
    return gs->kills * SCORE_KILL_PTS
        + (int)gs->survival_time * SCORE_TIME_PTS;
}

void score_add_kill(game_t *game)
{
    if (!game || !game->game_score)
        return;
    game->game_score->kills++;
    game->game_score->score = score_compute(game->game_score);
}

void score_update_time(game_t *game, float dt)
{
    if (!game || !game->game_score)
        return;
    game->game_score->survival_time += dt;
    game->game_score->score = score_compute(game->game_score);
}
