/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** enemy_health
*/

#include "game.h"

static void remove_sprite(game_t *game, sprite_t *enemy)
{
    int idx = (int)(enemy - game->sprites);

    if (idx < 0 || idx >= game->num_sprites)
        return;
    sfImage_destroy(game->sprites[idx].texture);
    game->sprites[idx] = game->sprites[game->num_sprites - 1];
    game->num_sprites--;
}

void remove_health_enemy(game_t *game, sprite_t *enemy, float dmg)
{
    enemy->health -= dmg;
    if (enemy->health <= 0)
        remove_sprite(game, enemy);
}
