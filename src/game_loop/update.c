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

float get_delta_time(game_t *game)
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

void rotate_player(game_t *game, float rotSpeed)
{
    float oldDirX = game->player->dirX;
    float oldPlaneX = game->player->planeX;
    float cosR = cosf(rotSpeed);
    float sinR = sinf(rotSpeed);

    game->player->dirX =
        (game->player->dirX * cosR
        - game->player->dirY * sinR);
    game->player->dirY =
        oldDirX * sinR + game->player->dirY * cosR;
    game->player->planeX =
        game->player->planeX * cosR
        - game->player->planeY * sinR;
    game->player->planeY =
        oldPlaneX * sinR + game->player->planeY * cosR;
}

static void handle_movement(game_t *game, float moveSpeed)
{
    if (sfKeyboard_isKeyPressed(sfKeyLShift))
        moveSpeed = (PLAYER_STEP * 2) * moveSpeed / PLAYER_STEP;
    if (sfKeyboard_isKeyPressed(sfKeyLControl))
        moveSpeed = (PLAYER_STEP / 1.5) * moveSpeed / PLAYER_STEP;
    if (sfKeyboard_isKeyPressed(sfKeyZ))
        move_forward(game, moveSpeed);
    if (sfKeyboard_isKeyPressed(sfKeyS))
        move_backward(game, moveSpeed);
    if (sfKeyboard_isKeyPressed(sfKeyQ))
        move_left(game, moveSpeed);
    if (sfKeyboard_isKeyPressed(sfKeyD))
        move_right(game, moveSpeed);
}

static void handle_rotation(game_t *game, float rotSpeed)
{
    if (sfKeyboard_isKeyPressed(sfKeyLeft))
        rotate_player(game, -rotSpeed);
    if (sfKeyboard_isKeyPressed(sfKeyRight))
        rotate_player(game, rotSpeed);
}

void update(game_t *game, float dt)
{
    float moveSpeed = PLAYER_STEP * dt;
    float rotSpeed = CAMERA_ROT_SPEED * dt;

    if (game->player->lock_move == 0)
        handle_movement(game, moveSpeed);
    if (game->player->lock_camera == 0)
        handle_rotation(game, rotSpeed);
}
