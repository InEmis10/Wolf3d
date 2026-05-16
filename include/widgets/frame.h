/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** frame header
*/
#ifndef G_ING_210_BDX_2_1_WOLF3D_1_FRAME_H
    #define G_ING_210_BDX_2_1_WOLF3D_1_FRAME_H
    #include <SFML/Graphics.h>
    #include "button.h"
    #include <stdbool.h>

typedef struct frame_s {
    sfRenderWindow *window;
    button_t *buttons;
    int button_count;
    sfText **texts;
    int text_count;
    sfSprite **sprites;
    int sprite_count;
    sfRectangleShape *rect;
    sfColor color;
    sfVector2f pos;
    sfVector2f size;
    int nav_button;
    bool nav_init;
} frame_t;

frame_t *create_frame(game_t *game, int buttons, int texts, int sprites);
void *free_frame(frame_t *frame);
void frame_update(game_t *game, frame_t *frame);

#endif //G_ING_210_BDX_2_1_WOLF3D_1_FRAME_H
