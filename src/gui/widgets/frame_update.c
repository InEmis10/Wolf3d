/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** frame update
*/
#include <game.h>
#include <stdio.h>

static void f_btn_update(const game_t *game, frame_t *frame)
{
    sfText *text = NULL;
    button_t *button;

    if (!game || !frame)
        return;
    for (int i = 0; i < frame->button_count; i++) {
        button = &frame->buttons[i];
        text = button->text;
        if (!button->visible)
            continue;
        button_update(button, &frame->size,
                &frame->pos);
        sfRenderWindow_drawRectangleShape(game->window,
            button->rect, NULL);
        if (button->texture)
            sfRenderWindow_drawSprite(game->window, button->sprite, NULL);
        if (text)
            sfRenderWindow_drawText(game->window, text, NULL);
    }
}

void frame_update(game_t *game, frame_t *frame)
{
    if (!frame || !game || !game->window)
        return;
    f_btn_update(game, frame);
    for (int i = 0; i < frame->text_count; i++) {
        sfRenderWindow_drawText(game->window,
            frame->texts[i], NULL);
    }
    for (int i = 0; i < frame->sprite_count; i++) {
        sfRenderWindow_drawSprite(game->window,
            frame->sprites[i], NULL);
    }
}
