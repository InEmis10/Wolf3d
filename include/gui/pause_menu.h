/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** main menu header
*/
#ifndef G_ING_210_BDX_2_1_WOLF3D_1_PAUSE_MENU_H
    #define G_ING_210_BDX_2_1_WOLF3D_1_PAUSE_MENU_H
    #include "../gui.h"
    #define SIZE_X 200
    #define SIZE_Y 50
    #define ORIGIN_X (float) (SIZE_X / 2)
    #define ORIGIN_Y (float) (SIZE_Y / 2)
    #define ENTER_SCALE 1.25

//Frame context

    #define BUTTON_COUNT 3
    #define TEXT_COUNT 0
    #define SPRITE_COUNT 0


int render_pause(game_t *game);
frame_t *create_render_pause(game_t *game);
void back_button_init(game_t *game, const frame_t *pause_menu);
void continue_button_init(game_t *game, const frame_t *pause_menu);
void pause_settings_button_init(game_t *game, const frame_t *pause_menu);
void pause_menu_event(game_t *game, sfEvent *event, frame_t *frame);

#endif //G_ING_210_BDX_2_1_WOLF3D_1_PAUSE_MENU_H
