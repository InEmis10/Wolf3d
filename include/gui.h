/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** gui header
*/
#ifndef G_ING_210_BDX_2_1_WOLF3D_1_GUI_H
    #define G_ING_210_BDX_2_1_WOLF3D_1_GUI_H
    #define GUI_COUNT 3
    #include "widgets/button.h"
    #include "widgets/frame.h"

typedef struct game_s game_t;

enum gui_id {
    GUI_NONE = 0,
    GUI_MAIN_MENU = 1,
    GUI_PAUSE = 2,
};

typedef int (*gui_call_t)(game_t *);

typedef struct gui_s {
    frame_t *frames[GUI_COUNT];
} gui_t;

typedef struct font_s {
    sfFont *compacta;
} font_t;

//Pause
int render_pause(game_t *game);

//Globals
int draw_gui(game_t *game);
int init_gui(game_t *game);
void handle_button_event(const frame_t *frame, sfEvent evt, game_t *game);
void gui_events(game_t *game, sfEvent event);
font_t *init_game_font(void);
void free_game_font(font_t *font);

//TEXT
void center_text_from_rect(sfText *text, sfRectangleShape *rect);
void set_text(sfText *text, char *str, sfColor *color);

#endif //G_ING_210_BDX_2_1_WOLF3D_1_GUI_H
