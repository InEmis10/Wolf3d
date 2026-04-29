/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** update
*/

#include "game.h"
#include <SFML/System/Clock.h>
#include <stdio.h>
#include <math.h>

static float get_delta_time(game_t *game)
{
    sfTime time = sfClock_getElapsedTime(game->clock);
    float dt = sfTime_asSeconds(time);

    sfClock_restart(game->clock);
    return dt;
}

static void move_forward(game_t *game, float moveSpeed)
{
    float newX = game->player->x + game->player->dirX * moveSpeed;
    float newY = game->player->y + game->player->dirY * moveSpeed;

    if (!is_wall(newX, game->player->y, game->map)) {
        game->player->x = newX;
        printf("pos: %.2f | %.2f\n", game->player->x, game->player->y);
    }
    if (!is_wall(game->player->x, newY, game->map)) {
        game->player->y = newY;
        printf("pos: %.2f | %.2f\n", game->player->x, game->player->y);
    }
}

static void move_backward(game_t *game, float moveSpeed)
{
    float newX = game->player->x - game->player->dirX * moveSpeed;
    float newY = game->player->y - game->player->dirY * moveSpeed;

    if (!is_wall(newX, game->player->y, game->map)) {
        game->player->x = newX;
        printf("pos: %.2f | %.2f\n", game->player->x, game->player->y);
    }
    if (!is_wall(game->player->x, newY, game->map)) {
        game->player->y = newY;
        printf("pos: %.2f | %.2f\n", game->player->x, game->player->y);
    }
}

static void move_left(game_t *game, float moveSpeed)
{
    float newX = game->player->x - game->player->planeX * moveSpeed;
    float newY = game->player->y - game->player->planeY * moveSpeed;

    if (!is_wall(newX, game->player->y, game->map)) {
        game->player->x = newX;
        printf("pos: %.2f | %.2f\n", game->player->x, game->player->y);
    }
    if (!is_wall(game->player->x, newY, game->map)) {
        game->player->y = newY;
        printf("pos: %.2f | %.2f\n", game->player->x, game->player->y);
    }
}

static void move_right(game_t *game, float moveSpeed)
{
    float newX = game->player->x + game->player->planeX * moveSpeed;
    float newY = game->player->y + game->player->planeY * moveSpeed;

    if (!is_wall(newX, game->player->y, game->map)) {
        game->player->x = newX;
        printf("pos: %.2f | %.2f\n", game->player->x, game->player->y);
    }
    if (!is_wall(game->player->x, newY, game->map)) {
        game->player->y = newY;
        printf("pos: %.2f | %.2f\n", game->player->x, game->player->y);
    }
}

void rotate_player(game_t *game, float rotSpeed, sfRenderWindow *window)
{
    float oldDirX = game->player->dirX;
    float oldPlaneX = game->player->planeX;

    game->player->dirX =
        game->player->dirX * cos(rotSpeed)
        - game->player->dirY * sin(rotSpeed);
    game->player->dirY =
        oldDirX * sin(rotSpeed) + game->player->dirY * cos(rotSpeed);
    game->player->planeX =
        game->player->planeX * cos(rotSpeed)
        - game->player->planeY * sin(rotSpeed);
    game->player->planeY =
        oldPlaneX * sin(rotSpeed) + game->player->planeY * cos(rotSpeed);
    sfMouse_setPosition((sfVector2i){sfRenderWindow_getSize(window).x / 2,
        sfRenderWindow_getSize(window).y / 2}, window);
}

void update(game_t *game, sfRenderWindow *window)
{
    float dt = get_delta_time(game);
    float moveSpeed = PLAYER_STEP * dt;
    float rotSpeed = sfMouse_getPositionRenderWindow(window).x - sfRenderWindow_getSize(window).x;

    if (sfKeyboard_isKeyPressed(sfKeyLShift))
        moveSpeed = (PLAYER_STEP * 2) * dt;
    if (sfKeyboard_isKeyPressed(sfKeyLControl))
        moveSpeed = (PLAYER_STEP / 1.5) * dt;
    if (sfKeyboard_isKeyPressed(sfKeyZ))
        move_forward(game, moveSpeed);
    if (sfKeyboard_isKeyPressed(sfKeyS))
        move_backward(game, moveSpeed);
    if (sfKeyboard_isKeyPressed(sfKeyQ))
        move_left(game, moveSpeed);
    if (sfKeyboard_isKeyPressed(sfKeyD))
        move_right(game, moveSpeed);
    rotate_player(game, rotSpeed, window);
}
