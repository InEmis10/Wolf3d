/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** move_cam
*/

#include "include.h"
#include "game.h"
#include "sprite.h"
#include <stdio.h>

static void move_y(game_t *game, float moveSpeed)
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

static void move_x(game_t *game, float moveSpeed)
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

void controller_keys(game_t *game)
{
    if (sfJoystick_isButtonPressed(0, A_BUTTON))
        return;
    if (sfJoystick_isButtonPressed(0, Y_BUTTON))
        return;
    if (sfJoystick_isButtonPressed(0, LB_BUTTON))
        return;
    if (sfJoystick_isButtonPressed(0, RB_BUTTON))
        animate_shoot(game);
    if (sfJoystick_isButtonPressed(0, START_BUTTON))
        return sfRenderWindow_close(game->window);
}

void controller_move(game_t *game, float dt)
{
    float moveSpeed = PLAYER_STEP * dt;

    if (sfJoystick_isButtonPressed(0, B_BUTTON))
        moveSpeed = (PLAYER_STEP * 2) * dt;
    if (sfJoystick_getAxisPosition(0, sfJoystickY) > DEAD_ZONE ||
        sfJoystick_getAxisPosition(0, sfJoystickY) < - DEAD_ZONE)
        move_y(game, (sfJoystick_getAxisPosition(0, sfJoystickY) / 100)
            * moveSpeed);
    if (sfJoystick_getAxisPosition(0, sfJoystickX) > DEAD_ZONE ||
        sfJoystick_getAxisPosition(0, sfJoystickX) < - DEAD_ZONE)
        move_x(game, (sfJoystick_getAxisPosition(0, sfJoystickX) / 100)
            * moveSpeed);
    if (sfJoystick_getAxisPosition(0, sfJoystickU) > DEAD_ZONE ||
        sfJoystick_getAxisPosition(0, sfJoystickU) < - DEAD_ZONE)
        rotate_player(game, sfJoystick_getAxisPosition(0, sfJoystickU) / 1500);
    controller_keys(game);
}
