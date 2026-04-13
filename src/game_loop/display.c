/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** display
*/

#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Graphics.h>

void draw_floor(sfRenderWindow *window)
{
    sfVector2u window_size = sfRenderWindow_getSize(window);
    sfRectangleShape *rectangle = sfRectangleShape_create();

    sfRectangleShape_setSize(rectangle,
        (sfVector2f){window_size.x, window_size.y / 2});
    sfRectangleShape_setPosition(rectangle,
        (sfVector2f){0, window_size.y / 2});
    sfRectangleShape_setFillColor(rectangle, sfColor_fromRGB(0, 100, 0));
    sfRenderWindow_drawRectangleShape(window, rectangle, NULL);
    sfRectangleShape_destroy(rectangle);
}

void draw_ceiling(sfRenderWindow *window)
{
    sfVector2u window_size = sfRenderWindow_getSize(window);
    sfRectangleShape *rectangle = sfRectangleShape_create();

    sfRectangleShape_setSize(rectangle,
        (sfVector2f){window_size.x, window_size.y / 2});
    sfRectangleShape_setFillColor(rectangle, sfColor_fromRGB(128, 128, 128));
    sfRenderWindow_drawRectangleShape(window, rectangle, NULL);
    sfRectangleShape_destroy(rectangle);
}

void draw_floor_and_ceiling(sfRenderWindow *window)
{
    draw_floor(window);
    draw_ceiling(window);
}

void display(sfRenderWindow *window)
{
    sfColor black = sfColor_fromRGB(0, 0, 0);

    sfRenderWindow_clear(window, black);
    draw_floor_and_ceiling(window);
    sfRenderWindow_display(window);
}
