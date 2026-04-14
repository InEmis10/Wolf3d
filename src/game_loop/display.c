/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** display
*/

#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics.h>
#include <math.h>

#include "game.h"

void draw_floor(sfRenderWindow *window, float jump, float sneak)
{
    sfVector2u window_size = sfRenderWindow_getSize(window);
    sfRectangleShape *rectangle = sfRectangleShape_create();

    sfRectangleShape_setSize(rectangle,
        (sfVector2f){window_size.x, window_size.y / 2 + sneak - jump});
    sfRectangleShape_setPosition(rectangle,
        (sfVector2f){0, window_size.y / 2 - sneak + jump});
    sfRectangleShape_setFillColor(rectangle, sfColor_fromRGB(60, 179, 113));
    sfRenderWindow_drawRectangleShape(window, rectangle, NULL);
    sfRectangleShape_destroy(rectangle);
}

void draw_ceiling(sfRenderWindow *window, float jump, float sneak)
{
    sfVector2u window_size = sfRenderWindow_getSize(window);
    sfRectangleShape *rectangle = sfRectangleShape_create();

    sfRectangleShape_setSize(rectangle,
        (sfVector2f){window_size.x, window_size.y / 2 - sneak + jump});
    sfRectangleShape_setFillColor(rectangle, sfColor_fromRGB(0, 191, 255));
    sfRenderWindow_drawRectangleShape(window, rectangle, NULL);
    sfRectangleShape_destroy(rectangle);
}

void draw_floor_and_ceiling(sfRenderWindow *window, float jump, float sneak)
{
    draw_floor(window, jump, sneak);
    draw_ceiling(window, jump, sneak);
}

void draw_walls(sfRenderWindow *window, game_t *game, float jump, float sneak)
{
    const float posX = game->player->x;
    const float posY = game->player->y;

    const float dirX = game->player->dirX;
    const float dirY = game->player->dirY;

    const float planeX = game->player->planeX;
    const float planeY = game->player->planeY;

    sfRectangleShape *line = sfRectangleShape_create();

    for (int x = 0; x < SCREEN_WIDTH; x++) {
        float cameraX = 2 * x / (float)SCREEN_WIDTH - 1;

        float rayDirX = dirX + planeX * cameraX;
        float rayDirY = dirY + planeY * cameraX;

        double deltaDistX = fabs(1 / rayDirX);
        double deltaDistY = fabs(1 / rayDirY);

        double sideDistX;
        double sideDistY;
        int stepX;
        int stepY;
        int hit = 0;
        int side;

        int mapX = (int)posX;
        int mapY = (int)posY;

        double perpWallDist;

        if (rayDirX < 0) {
            stepX = -1;
            sideDistX = (posX - mapX) * deltaDistX;
        } else {
            stepX = 1;
            sideDistX = (mapX + 1.0 - posX) * deltaDistX;
        }

        if (rayDirY < 0) {
            stepY = -1;
            sideDistY = (posY - mapY) * deltaDistY;
        } else {
            stepY = 1;
            sideDistY = (mapY + 1.0 - posY) * deltaDistY;
        }

        while (hit == 0) {
            if (sideDistX < sideDistY) {
                sideDistX += deltaDistX;
                mapX += stepX;
                side = 0;
            } else {
                sideDistY += deltaDistY;
                mapY += stepY;
                side = 1;
            }

            float dist = (side == 0) ? sideDistX : sideDistY;
            if (dist > MAX_RENDER_DISTANCE) {
                hit = -1;
                break;
            }

            if (mapX < 0 || mapX >= MAP_WIDTH ||
                mapY < 0 || mapY >= MAP_HEIGHT) {
                hit = -1;
                break;
            }

            if (game->map[mapX][mapY] > 0)
                hit = 1;
        }

        if (hit == -1)
            continue;

        if (side == 0)
            perpWallDist = sideDistX - deltaDistX;
        else
            perpWallDist = sideDistY - deltaDistY;
        
        int lineHeight = (int)(SCREEN_HEIGHT / perpWallDist);
        int drawStart = -lineHeight / 2 + SCREEN_HEIGHT / 2 - sneak + jump;
        int drawEnd = lineHeight / 2 + SCREEN_HEIGHT / 2 - sneak + jump;

        if (drawStart < 0)
            drawStart = 0;
        if (drawEnd >= SCREEN_HEIGHT)
            drawEnd = SCREEN_HEIGHT - 1;
        
        sfColor color = sfRed;

        if (side == 1)
            color = sfColor_fromRGB(150, 0, 0);

        float shade = 1.0 - (perpWallDist / MAX_RENDER_DISTANCE);
        if (shade < 0)
            shade = 0;

        color = sfColor_fromRGB(255 * shade, 0, 0);
        
        sfRectangleShape_setPosition(line, (sfVector2f){x, drawStart});
        sfRectangleShape_setSize(line, (sfVector2f){1, drawEnd - drawStart});
        sfRectangleShape_setFillColor(line, color);
        sfRenderWindow_drawRectangleShape(window, line, NULL);
    }
    sfRectangleShape_destroy(line);
}

void display(sfRenderWindow *window, game_t *game)
{
    sfColor black = sfColor_fromRGB(0, 0, 0);
    float sneak = 0.0;
    if (sfKeyboard_isKeyPressed(sfKeyLControl))
        sneak = 30;
    float jump = 0.0;
    if (sfKeyboard_isKeyPressed(sfKeySpace))
        jump = 30;

    sfRenderWindow_clear(window, black);
    draw_floor_and_ceiling(window, jump, sneak);
    draw_walls(window, game, jump, sneak);
    sfRenderWindow_display(window);
}
