/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** enemy_health
*/

#include "game.h"

void remove_health_enemy(game_t *game, sprite_t *enemy, float dmg)
{
    (void)game;
    enemy->health -= dmg;
    if (enemy->health <= 0) {
        enemy->health = 0;
        enemy->state = ENEMY_DEAD;
    }
}
