/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** events
*/

#include <SFML/Graphics/RenderWindow.h>
#include <math.h>
#include "game.h"

#include <stdio.h>

static void check_wall_front(game_t *game)
{
    float newX = game->player->x + game->player->dirX * PLAYER_STEP;
    float newY = game->player->y + game->player->dirY * PLAYER_STEP;

    if (!is_wall(newX, game->player->y, game->map)) {
        game->player->x = newX;
        printf("pos: %.2f | %.2f\n", game->player->x, game->player->y);
    }
    if (!is_wall(game->player->x, newY, game->map)) {
        game->player->y = newY;
        printf("pos: %.2f | %.2f\n", game->player->x, game->player->y);
    }
}

static void check_wall_back(game_t *game)
{
    float newX = game->player->x - game->player->dirX * PLAYER_STEP;
    float newY = game->player->y - game->player->dirY * PLAYER_STEP;

    if (!is_wall(newX, game->player->y, game->map)) {
        game->player->x = newX;
        printf("pos: %.2f | %.2f\n", game->player->x, game->player->y);
    }
    if (!is_wall(game->player->x, newY, game->map)) {
        game->player->y = newY;
        printf("pos: %.2f | %.2f\n", game->player->x, game->player->y);
    }
}

static void check_wall_left(game_t *game)
{
    float newX = game->player->x - game->player->planeX * PLAYER_STEP;
    float newY = game->player->y - game->player->planeY * PLAYER_STEP;

    if (!is_wall(newX, game->player->y, game->map)) {
        game->player->x = newX;
        printf("pos: %.2f | %.2f\n", game->player->x, game->player->y);
    }
    if (!is_wall(game->player->x, newY, game->map)) {
        game->player->y = newY;
        printf("pos: %.2f | %.2f\n", game->player->x, game->player->y);
    }
}

static void check_wall_right(game_t *game)
{
    float newX = game->player->x + game->player->planeX * PLAYER_STEP;
    float newY = game->player->y + game->player->planeY * PLAYER_STEP;

    if (!is_wall(newX, game->player->y, game->map)) {
        game->player->x = newX;
        printf("pos: %.2f | %.2f\n", game->player->x, game->player->y);
    }
    if (!is_wall(game->player->x, newY, game->map)) {
        game->player->y = newY;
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
            check_wall_front(game);
        }
        if (sfKeyboard_isKeyPressed(sfKeyS)) {
            check_wall_back(game);
        }
        if (sfKeyboard_isKeyPressed(sfKeyQ)) {
            check_wall_left(game);
        }
        if (sfKeyboard_isKeyPressed(sfKeyD)) {
            check_wall_right(game);
        }
        if (sfKeyboard_isKeyPressed(sfKeyLeft)) {
            float rotSpeed = -CAMERA_ROT_SPEED;

            float oldDirX = game->player->dirX;
            game->player->dirX = game->player->dirX * cos(rotSpeed) - game->player->dirY * sin(rotSpeed);
            game->player->dirY = oldDirX * sin(rotSpeed) + game->player->dirY * cos(rotSpeed);

            float oldPlaneX = game->player->planeX;
            game->player->planeX = game->player->planeX * cos(rotSpeed) - game->player->planeY * sin(rotSpeed);
            game->player->planeY = oldPlaneX * sin(rotSpeed) + game->player->planeY * cos(rotSpeed);
        }
        if (sfKeyboard_isKeyPressed(sfKeyRight)) {
            float rotSpeed = CAMERA_ROT_SPEED;

            float oldDirX = game->player->dirX;
            game->player->dirX = game->player->dirX * cos(rotSpeed) - game->player->dirY * sin(rotSpeed);
            game->player->dirY = oldDirX * sin(rotSpeed) + game->player->dirY * cos(rotSpeed);

            float oldPlaneX = game->player->planeX;
            game->player->planeX = game->player->planeX * cos(rotSpeed) - game->player->planeY * sin(rotSpeed);
            game->player->planeY = oldPlaneX * sin(rotSpeed) + game->player->planeY * cos(rotSpeed);
        }
    }
}
