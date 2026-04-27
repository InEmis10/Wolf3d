/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** display
*/

#include <SFML/Graphics.h>
#include "game.h"
#include "render.h"

static void set_floor_properties(sfRectangleShape *rect, sfVector2u size,
    float jump, float sneak)
{
    sfRectangleShape_setSize(rect,
        (sfVector2f){size.x, size.y / 2 + sneak - jump});
    sfRectangleShape_setPosition(rect,
        (sfVector2f){0, size.y / 2 - sneak + jump});
    sfRectangleShape_setFillColor(rect, sfColor_fromRGB(34, 139, 34));
}

void draw_floor(sfRenderWindow *window, float jump, float sneak)
{
    sfVector2u window_size;
    sfRectangleShape *rectangle;

    window_size = sfRenderWindow_getSize(window);
    rectangle = sfRectangleShape_create();
    set_floor_properties(rectangle, window_size, jump, sneak);
    sfRenderWindow_drawRectangleShape(window, rectangle, NULL);
    sfRectangleShape_destroy(rectangle);
}

static void set_ceiling_properties(sfRectangleShape *rect, sfVector2u size,
    float jump, float sneak)
{
    sfRectangleShape_setSize(rect,
        (sfVector2f){size.x, size.y / 2 - sneak + jump});
    sfRectangleShape_setFillColor(rect, sfColor_fromRGB(0, 191, 255));
}

void draw_ceiling(sfRenderWindow *window, float jump, float sneak)
{
    sfVector2u window_size;
    sfRectangleShape *rectangle;

    window_size = sfRenderWindow_getSize(window);
    rectangle = sfRectangleShape_create();
    set_ceiling_properties(rectangle, window_size, jump, sneak);
    sfRenderWindow_drawRectangleShape(window, rectangle, NULL);
    sfRectangleShape_destroy(rectangle);
}

void draw_floor_and_ceiling(sfRenderWindow *window, float jump, float sneak)
{
    draw_floor(window, jump, sneak);
    draw_ceiling(window, jump, sneak);
}

void display(sfRenderWindow *window, game_t *game)
{
    sfColor black;
    float sneak;
    float jump;

    black = sfColor_fromRGB(0, 0, 0);
    sneak = 0.0;
    jump = 0.0;
    if (sfKeyboard_isKeyPressed(sfKeyLControl))
        sneak = 30;
    if (sfKeyboard_isKeyPressed(sfKeySpace))
        jump = 30;
    sfRenderWindow_clear(window, black);
    draw_floor_and_ceiling(window, jump, sneak);
    draw_walls(window, game, jump, sneak);
    sfRenderWindow_display(window);
}
