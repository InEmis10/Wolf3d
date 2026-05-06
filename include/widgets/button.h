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
    sfVector2f pscale;
    sfVector2f poffset;
    sfVector2f sscale;
    sfVector2f soffset;
    sfVector2f origin;
    sfColor color;
    void (*on_click) (game_t *game, struct button_s *button);
    void (*on_enter) (struct button_s *button);
    void (*on_leave) (struct button_s *button);
    int hovered;
    int visible;
} button_t;

void button_update(button_t *button, sfVector2f *parent_size,
    sfVector2f *parent_pos);

#endif //G_ING_210_BDX_2_1_WOLF3D_1_BUTTON_H
