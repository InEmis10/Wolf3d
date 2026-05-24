/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** render  (multi-texture wall support)
*/

#include "game.h"

#ifndef RENDER_H_
    #define RENDER_H_

    #include <SFML/Graphics.h>

typedef struct {
    render_ctx_t *ctx;
    game_t *game;
    int x;
    player_pos_t *pos;
    float sneak;
} column_params_t;

typedef struct {
    render_ctx_t *ctx;
    int x;
    int drawStart;
    int drawEnd;
    int texX;
    int lineHeight;
    dda_t *dda;
    double perpWallDist;
    int wall_type;
    float sneak;
} wall_col_params_t;

typedef struct {
    dda_t *dda;
    ray_t *ray;
    double wallX;
    unsigned int tex_w;
} texx_params_t;

typedef struct {
    dda_t *dda;
    player_pos_t *pos;
    ray_t *ray;
    double perpWallDist;
} wallx_params_t;

typedef struct {
    int lineHeight;
    float sneak;
} draw_limits_params_t;

typedef struct {
    float dirX;
    float dirY;
    float planeX;
    float planeY;
    float posX;
    float posY;
} player_dir_t;

typedef struct {
    float rayDirX0;
    float rayDirY0;
    float rayDirX1;
    float rayDirY1;
    float rowDist;
} ray_dirs_t;

typedef struct {
    float stepX;
    float stepY;
    float floorX;
    float floorY;
    float rowDist;
} floor_step_t;

typedef struct {
    render_ctx_t *ctx;
    game_t *game;
    int y;
    player_dir_t *dir;
    ray_dirs_t *rays;
    int tex_w;
    int tex_h;
} scanline_params_t;

typedef struct {
    render_ctx_t *ctx;
    floor_step_t *step;
    int tex_w;
    int tex_h;
    int y;
    int is_floor;
    float shade;
} row_render_t;

typedef struct draw_col_s {
    column_params_t *p;
    ray_t *r;
    dda_t *d;
    int *draw;
    float light;
    float sneak;
} draw_col_t;

typedef struct sprite_proj_s {
    int start_x;
    int end_x;
    int start_y;
    int end_y;
    int width;
    int height;
    int screen_x;
    double transform_y;
} sprite_proj_t;

typedef struct sprite_draw_params_s {
    render_ctx_t *ctx;
    sprite_t sp;
    sprite_proj_t *p;
    int stripe;
    game_t *game;
} sprite_draw_params_t;

typedef struct {
    render_ctx_t *ctx;
    sprite_t sp;
    sprite_proj_t *p;
    game_t *game;
    float sneak;
} sprite_render_t;

typedef struct {
    int *tex;
    sprite_proj_t *p;
    sfVector2u size;
    int stripe;
} tex_compute_t;

typedef struct {
    sprite_draw_params_t *d;
    int y;
    sfVector2u size;
    float sneak;
} pixel_draw_t;

typedef struct {
    render_ctx_t *ctx;
    game_t *game;
    player_pos_t *pos;
    int *order;
} render_sprites_t;

typedef struct tex_pos_s {
    double step;
    double texPos;
    unsigned tex_h;
} tex_pos_t;

int is_valid_sprite(sprite_t *sp, sprite_proj_t *p);

void init_ray(ray_t *ray, player_pos_t *pos, float cameraX);
void init_dda(dda_t *dda, ray_t *ray, player_pos_t *pos);
void perform_dda(dda_t *dda, ray_t *ray, game_t *game);

double calc_perp_dist(dda_t *dda, ray_t *ray);
void calc_draw_limits(draw_limits_params_t *params, int *drawStart,
    int *drawEnd, game_t *game);
double calc_wallx(wallx_params_t *params);
int calc_texx(texx_params_t *params);
sfColor *apply_shading(sfColor *color, int side, double perpWallDist,
    float light);
void init_player_pos(player_pos_t *pos, game_t *game);

void init_render_ctx(render_ctx_t *ctx, game_t *game);
void cleanup_render_ctx(render_ctx_t *ctx);
void render_to_window(sfRenderWindow *window, render_ctx_t *ctx);
void process_column(column_params_t *p, float light,
    float sneak, game_t *game);
void draw_game(game_t *game);
void draw_floor_and_ceiling(render_ctx_t *ctx, game_t *game);
void sort_sprites(int *sprite_order, double *sprite_distance, int num_sprites);
void sort_sprites(int *order, double *dist, int n);

void display_mini_map(game_t *game);
int init_weapons(game_t *game);
void display_weapon(game_t *game);

void draw_bullet_icons(game_t *game, int mag);
void draw_total_ammo(game_t *game, int ammo);

#endif /* !RENDER_H_ */
