/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** switch_button
*/

#include "game.h"

#ifndef G_ING_210_BDX_2_1_WOLF3D_1_SWITCH_BUTTON_H
    #define G_ING_210_BDX_2_1_WOLF3D_1_SWITCH_BUTTON_H
    #include "SFML/Graphics.h"
    #include "rounded_rect.h"
    #include <stdbool.h>

typedef struct switch_s switch_t;
typedef struct frame_s frame_t;

typedef struct switch_circle_s {
    sfVector2f pscale;
    sfVector2f poffset;
    sfVector2f sscale;
    sfVector2f soffset;
    sfVector2f origin;
    sfColor color;
    sfCircleShape *shape;
    sfTexture *texture;
    sfSprite *sprite;
} switch_circle_t;

typedef struct switch_background_s {
    float radius;
    int quality;
    int rounded;
    sfConvexShape *rrect;
    sfVector2f pscale;
    sfVector2f poffset;
    sfVector2f sscale;
    sfVector2f soffset;
    sfVector2f origin;
    sfColor color;
    sfTexture *texture;
    sfSprite *sprite;
    void (*on_toggle) (game_t *game, switch_t *switches);
    void (*on_enter) (game_t *game, switch_t *switches);
    void (*on_leave) (game_t *game, switch_t *switches);
} switch_background_t;

typedef struct switch_s {
    sfRenderWindow *window;
    int hovered;
    int nav_hovered;
    bool visible;
    int btn_id;
    bool state;
    switch_circle_t *circle;
    switch_background_t *background;
} switch_t;

void switch_update(switch_t *sw, sfVector2f *parent_size,
    sfVector2f *parent_pos);
void handle_switch_event(frame_t *frame, const sfEvent evt, game_t *game);

#endif //G_ING_210_BDX_2_1_WOLF3D_1_SWITCH_BUTTON_H
