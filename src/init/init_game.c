/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** init_game
*/

#include "game.h"
#include <SFML/Graphics.h>
#include <stdlib.h>

game_t *init_game(void)
{
    game_t *game = malloc(sizeof(game_t));

    game->clock = sfClock_create();
    game->map = init_map();
    game->player = init_player();
    game->num_sprites = 2;
    game->sprites = malloc(sizeof(sprite_t) * game->num_sprites);
    game->sprites[0] = (sprite_t){5.5, 5.5,
        sfImage_createFromFile("assets/Officer1.png"), 1, 1, 0, 0};
    game->sprites[1] = (sprite_t){8.5, 8.5,
        sfImage_createFromFile("assets/barrel.png"), 1, 1, 0, 0};
    return game;
}
