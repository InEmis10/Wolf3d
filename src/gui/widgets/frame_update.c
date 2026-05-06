/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** frame update
*/
#include <game.h>

void frame_update(game_t *game, frame_t *frame)
{
    for (int i = 0; i < frame->button_count; i++) {
        if (!frame->buttons[i].visible)
            return;
        sfRenderWindow_drawRectangleShape(game->window,
            frame->buttons[i].rect, NULL);
        button_update(&frame->buttons[i], &frame->size,
            &frame->pos);
    }
    for (int i = 0; i < frame->text_count; i++) {
        sfRenderWindow_drawText(game->window,
            frame->texts[i], NULL);
    }
    for (int i = 0; i < frame->sprite_count; i++) {
        sfRenderWindow_drawSprite(game->window,
            frame->sprites[i], NULL);
    }
}
