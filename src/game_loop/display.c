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
    sfColor black;

    game->player->sneak = 0;
    black = sfColor_fromRGB(0, 0, 0);
    if (sfKeyboard_isKeyPressed(sfKeyLControl))
        game->player->sneak = 30;
    sfRenderWindow_clear(game->window, black);
    draw_walls(game->window, game);
    sfRenderWindow_display(game->window);
}
