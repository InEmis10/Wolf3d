/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** enemy_health
*/

#include "game.h"
#include "score.h"

void remove_health_enemy(game_t *game, sprite_t *enemy, float dmg)
{
    enemy->health -= dmg;
    if (enemy->health > 0)
        return;
    enemy->health = 0;
    if (enemy->state != ENEMY_DEAD)
        score_add_kill(game);
    enemy->state = ENEMY_DEAD;
}
