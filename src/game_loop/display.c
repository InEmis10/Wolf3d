/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** display
*/

#include <SFML/Graphics.h>
#include "game.h"
#include "render.h"

void display(game_t *game)
{
    game->player->sneak = 0;
    if (sfKeyboard_isKeyPressed(sfKeyLControl))
        game->player->sneak = 30;
    draw_game(game);
    display_weapon(game);
}
