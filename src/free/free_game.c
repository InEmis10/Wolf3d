/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** free_game
*/

#include "game.h"
#include <SFML/Graphics/RenderWindow.h>

void free_game(player_t *player, sfRenderWindow *window)
{
    free_player(player);
    sfRenderWindow_destroy(window);
}
