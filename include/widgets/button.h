/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** button header
*/
#ifndef G_ING_210_BDX_2_1_WOLF3D_1_BUTTON_H
    #define G_ING_210_BDX_2_1_WOLF3D_1_BUTTON_H
    #include "SFML/Graphics.h"

//Forward
typedef struct game_s game_t;

//Struct
typedef struct button_s {
    sfRectangleShape *rect;
    sfText *text;
    sfFloatRect bounds;
    void (*on_click) (game_t *game, struct button_s *button);
    void (*on_enter) (struct button_s *button);
    void (*on_leave) (struct button_s *button);
    int hovered;
} button_t;

#endif //G_ING_210_BDX_2_1_WOLF3D_1_BUTTON_H
