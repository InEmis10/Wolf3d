/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** rounded_rect
*/

#ifndef G_ING_210_BDX_2_1_WOLF3D_1_ROUNDED_RECT_H
    #define G_ING_210_BDX_2_1_WOLF3D_1_ROUNDED_RECT_H
    #include <SFML/Graphics.h>

typedef struct switch_background_s switch_background_t;
typedef struct button_s button_t;

typedef struct rounded_params_s {
    float radius;
    float quality;
} rounded_params_t;

sfConvexShape *new_rounded_rect(const sfVector2f pos, const sfVector2f size,
    const float radius, const int quality);
void rr_rebuild(button_t *button, const sfVector2f *size);
void rr_rebuild_sw(switch_background_t *bg, const sfVector2f *size);

#endif //G_ING_210_BDX_2_1_WOLF3D_1_ROUNDED_RECT_H
