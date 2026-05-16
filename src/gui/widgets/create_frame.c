/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** create frame
*/
#include <stdio.h>
#include <stdlib.h>

#include "game.h"
#include "include.h"
#include "widgets/frame.h"

static int verify_integrity(const frame_t *frame)
{
    if (frame->button_count > 0 && !frame->buttons)
        return EXIT_FAILURE;
    if (frame->text_count > 0 && !frame->texts)
        return EXIT_FAILURE;
    if (frame->sprite_count > 0 && !frame->sprites)
        return EXIT_FAILURE;
    printf("Component success initalized \n");
    return EXIT_SUCCESS;
}

static void free_buttons(const frame_t *frame)
{
    button_t button;

    if (!frame->buttons)
        return;
    for (int i = 0; i < frame->button_count; i++) {
        button = frame->buttons[i];
        free_button(&button);
    }
    free(frame->buttons);
}

static void free_texts(const frame_t *frame)
{
    if (!frame->texts)
        return;
    for (int i = 0; i < frame->text_count; i++)
        if (frame->texts[i] != NULL)
            sfText_destroy(frame->texts[i]);
    free(frame->texts);
}

static void free_sprites(const frame_t *frame)
{
    if (!frame->sprites)
        return;
    for (int i = 0; i < frame->sprite_count; i++)
        if (frame->sprites[i] != NULL)
            sfSprite_destroy(frame->sprites[i]);
    free(frame->sprites);
}

void *free_frame(frame_t *frame)
{
    if (!frame)
        return NULL;
    free_buttons(frame);
    free_texts(frame);
    free_sprites(frame);
    sfRectangleShape_destroy(frame->rect);
    free(frame);
    return NULL;
}

frame_t *create_frame(game_t *game, int buttons, int texts, int sprites)
{
    frame_t *frame = malloc(sizeof(frame_t));

    if (!frame)
        return NULL;
    frame->buttons = buttons > 0 ? calloc(buttons, sizeof(button_t)) : NULL;
    frame->button_count = buttons;
    frame->texts = texts > 0 ? calloc(texts, sizeof(sfText *)) : NULL;
    frame->text_count = texts;
    frame->sprites = sprites > 0 ? calloc(sprites, sizeof(sfSprite *)) : NULL;
    frame->sprite_count = sprites;
    frame->window = game->window;
    frame->nav_button = 0;
    frame->nav_init = false;
    if (verify_integrity(frame) == EXIT_ERROR)
        return free_frame(frame);
    return frame;
}
