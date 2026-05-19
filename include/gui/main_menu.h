/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** main menu header
*/
#ifndef G_ING_210_BDX_2_1_WOLF3D_1_MAIN_MENU_H
    #define G_ING_210_BDX_2_1_WOLF3D_1_MAIN_MENU_H
    #include "../gui.h"
    #define SIZE_X 200
    #define SIZE_Y 50
    #define ORIGIN_X (float) (SIZE_X / 2)
    #define ORIGIN_Y (float) (SIZE_Y / 2)
    #define ENTER_SCALE 1.25
    #define MENU_ROT_SPEED 0.3f

//Frame context

    #define PLAY_TEXT "Play"

    #define BUTTON_COUNT 3
    #define TEXT_COUNT 0
    #define SPRITE_COUNT 0


void play_button_init(game_t *game, const frame_t *pause_menu);
void settings_button_init(game_t *game, const frame_t *main_menu);
int render_main_menu(game_t *game);
frame_t *create_render_main_menu(game_t *game);
void main_menu_event(game_t *game, sfEvent *event, frame_t *frame);
void left_button_init(game_t *game, const frame_t *main_menu);

#endif //G_ING_210_BDX_2_1_WOLF3D_1_MAIN_MENU_H
