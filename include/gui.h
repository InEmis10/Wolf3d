/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** gui header
*/
#ifndef G_ING_210_BDX_2_1_WOLF3D_1_GUI_H
    #define G_ING_210_BDX_2_1_WOLF3D_1_GUI_H
    #define GUI_COUNT 3
    #define TEXTURE_1 "assets/gui/button/play_button.png"
    #define TEXTURE_2 "assets/gui/button/settings_button.png"
    #include "widgets/button.h"
    #include "widgets/frame.h"

typedef struct game_s game_t;

enum gui_id {
    GUI_NONE = 0,
    GUI_MAIN_MENU = 1,
    GUI_PAUSE = 2,
};

typedef int (*gui_call_t)(game_t *);
typedef void (*gui_event_t)(game_t *game, sfEvent *event, frame_t *frame);

typedef struct gui_s {
    frame_t *frames[GUI_COUNT];
} gui_t;

typedef struct font_s {
    sfFont *compacta;
} font_t;

typedef struct texture_s {
    sfTexture *play_btn;
    sfTexture *settings_btn;
} texture_t;

//Pause
int render_pause(game_t *game);

//Globals
int draw_gui(game_t *game);
int init_gui(game_t *game);
void handle_button_event(frame_t *frame, const sfEvent evt, game_t *game);
void gui_events_handle(game_t *game, sfEvent event);
font_t *init_game_font(void);
void free_game_font(font_t *font);

//TEXT
void center_text_from_rect(sfText *text, sfRectangleShape *rect);
void set_text(sfText *text, char *str, sfColor *color);

//Render gui core
void get_child_size(sfVector2f *parent_size, sfVector2f *child_scale,
    sfVector2f *child_offset, sfVector2f *dest);
void get_child_pos_scale(sfVector2f *parent_size,
    sfVector2f *child_scale, sfVector2f *dest);
void get_child_pos_offset(sfVector2f *parent_pos,
    sfVector2f *scaled_pos, sfVector2f *child_offset, sfVector2f *dest);
void set_origin_from_size(sfVector2f *size, sfVector2f *factor,
    sfVector2f *dest);
sfVector2f button_get_absolute_size(const button_t *btn, sfVector2u *win_s);
sfVector2f button_get_absolute_position(const button_t *btn,
    sfVector2i *win_s);
void load_gui_asset(game_t *game);
void scale_texture(sfTexture *tex, sfRectangleShape *rect, sfSprite *sprite);

#endif //G_ING_210_BDX_2_1_WOLF3D_1_GUI_H
