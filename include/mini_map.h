/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** mini_map
*/

#include "game.h"

#ifndef MINI_MAP_H_
    #define MINI_MAP_H_
    #include <SFML/Graphics.h>
    #define MINIMAP_CELL_SIZE 6
    #define MINIMAP_MARGIN 8

typedef struct {
    sfImage *buffer;
    int x;
    int y;
    int w;
    int h;
    sfColor color;
} rect_params_t;

typedef struct {
    sfImage *buffer;
    int cx;
    int cy;
    int radius;
    sfColor color;
} circle_params_t;

typedef struct {
    int minx;
    int maxx;
    int miny;
    int maxy;
} bounds_t;

typedef struct {
    float vx;
    float vy;
    float d2;
    float d;
    float dot;
} cone_check_t;

typedef struct {
    sfImage *buffer;
    float cx;
    float cy;
    float dirX;
    float dirY;
    float length;
    float cos_thresh;
    sfColor color;
} cone_params_t;

typedef struct cone_bounds_params_s {
    float cx;
    float cy;
    float length;
} cone_bounds_params_t;

int is_pixel_in_bounds(sfVector2u *size, int px, int py);
void draw_player_circle(game_t *game, float cx, float cy);
void draw_case_cell(draw_cell_params_t *p);
void draw_player_cone(game_t *game, float cx, float cy);

#endif /* !MINI_MAP_H_ */
