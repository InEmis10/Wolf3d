/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** events
*/

#include <SFML/Graphics/RenderWindow.h>
#include "game.h"

#include <stdio.h>

static void check_wall(game_t *game)
{
    if (game->player->x < MAP_WIDTH - 1 &&
        !is_wall(game->player->x + 1, game->player->y, game->map)) {
        game->player->x += 1.0;
        printf("pos: %.2f | %.2f\n", game->player->x, game->player->y);
    }
}

void event(sfRenderWindow *window, game_t *game)
{
    sfEvent event;

    while (sfRenderWindow_pollEvent(window, &event)) {
        if (event.type == sfEvtClosed) {
            sfRenderWindow_close(window);
            return;
        }
        if (event.type == sfEvtKeyPressed && event.key.code == sfKeyEscape) {
            sfRenderWindow_close(window);
            return;
        }
        if (sfKeyboard_isKeyPressed(sfKeyZ)) {
            check_wall(game);
        }
    }
}
