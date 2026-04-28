/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** render
*/

#ifndef RENDER_H_
    #define RENDER_H_

    #include <SFML/Graphics.h>
    #include "game.h"

typedef struct {
    render_ctx_t *ctx;
    game_t *game;
    int x;
    player_pos_t *pos;
    float jump;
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
    float jump;
    float sneak;
} draw_limits_params_t;

typedef struct billboard_s {
    float x;
    float y;
    sfTexture *texture;
    float height;
    float width;
} billboard_t;


// raycasting.c
void init_ray(ray_t *ray, player_pos_t *pos, float cameraX);
void init_dda(dda_t *dda, ray_t *ray, player_pos_t *pos);
void perform_dda(dda_t *dda, ray_t *ray, game_t *game);

// render_utils.c
double calc_perp_dist(dda_t *dda, ray_t *ray);
void calc_draw_limits(draw_limits_params_t params, int *drawStart,
    int *drawEnd);
double calc_wallx(wallx_params_t params);
int calc_texx(texx_params_t params);
sfColor apply_shading(sfColor color, int side, double perpWallDist);
void init_player_pos(player_pos_t *pos, game_t *game);

// render_context.c
void init_render_ctx(render_ctx_t *ctx);
void cleanup_render_ctx(render_ctx_t *ctx);
void render_to_window(sfRenderWindow *window, render_ctx_t *ctx);
void process_column(column_params_t params);
void draw_walls(sfRenderWindow *window, game_t *game, float jump,
    float sneak);

#endif /* !RENDER_H_ */
