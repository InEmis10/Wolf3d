/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** game
*/

#include <SFML/Graphics/RenderWindow.h>
#include <SFML/System/Clock.h>
#include <stdbool.h>
#include "gui.h"
#include "default_values.h"

#ifndef GAME_H_
    #define GAME_H_
    #define MAP_WIDTH 20
    #define MAP_HEIGHT 20
    #define PLAYER_STEP 2
    #define CAMERA_ROT_SPEED 1
    #define BORDER_SIZE 1.4
    #define SHADOW_DIST 2.0
    #define A_BUTTON 0
    #define B_BUTTON 1
    #define X_BUTTON 2
    #define Y_BUTTON 3
    #define LB_BUTTON 4
    #define RB_BUTTON 5
    #define START_BUTTON 7
    #define BACK_BUTTON 6
    #define SETTINGS_SET_PATH "save/settings.wlf"


typedef struct settings_s {
    bool fullscreen;
    float sens;
    sfVector2i game_resolution;
    int fps;
    float fov;
    size_t volume;
    size_t brightness;
    bool cam_smooth;
} player_settings_t;

typedef struct currency_s {
    int money;
    int score;
} currency_t;

typedef struct player_params_s {
    int lock_camera;
    int lock_move;
    int damage_enable;
    int friendly_fire;
    int fire_enable;
    int light_enable;
    int camera_smooth_enable;
    int sprint_enable;
} player_params_t;

typedef struct player_stat_s {
    int health;
    int max_health;
    int stamina;
    int max_stamina;
    int armor;
    int armor_max;
} player_stat_t;

typedef struct player_s {
    enum gui_id gui_id;
    float x;
    float y;
    float dirX;
    float dirY;
    float planeX;
    float planeY;
    float sneak;
    float light;
    float camDirX;
    float camDirY;
    float camPlaneX;
    float camPlaneY;
    float head_move_effect;
    float move_effect_phase;
    float move_effect_amount;
    float move_effect_speed;
    float cam_smooth;
    float cam_back;
    float cam_back_target;
    float cam_back_smooth;
    player_params_t *params;
    currency_t *currency;
    player_stat_t *stats;
} player_t;

typedef struct sprite_s {
    float x;
    float y;
    sfImage *texture;
    int uDiv;
    int vDiv;
    int vMove;
    int vMoveScreen;
} sprite_t;

typedef struct {
    float posX;
    float posY;
    float dirX;
    float dirY;
    float planeX;
    float planeY;
} player_pos_t;

typedef struct {
    float rayDirX;
    float rayDirY;
    double deltaDistX;
    double deltaDistY;
    double sideDistX;
    double sideDistY;
} ray_t;

typedef struct {
    int mapX;
    int mapY;
    int stepX;
    int stepY;
    int hit;
    int side;
} dda_t;

typedef struct {
    sfImage *buffer;
    sfImage *wall_tex;
    sfImage *floor_tex;
    sfImage *ceil_tex;
    sfTexture *tex;
    sfSprite *sprite;
    unsigned int tex_w;
    unsigned int tex_h;
    double z_buffer[SCREEN_WIDTH];
} render_ctx_t;

typedef struct draw_cell_params_s {
    render_ctx_t *ctx;
    int ox;
    int oy;
    int cell;
    sfColor color;
} draw_cell_params_t;

typedef struct game_s {
    player_t *player;
    int **map;
    sfClock *clock;
    sprite_t *sprites;
    int num_sprites;
    sfRenderWindow *window;
    gui_t *guis;
    render_ctx_t *render_ctx;
    float dt;
    bool running;
    player_settings_t *settings;
    font_t *font;
} game_t;

void update(game_t *game, float dt);
void display(game_t *game);
void event(game_t *game);
void game_loop(game_t *game);
player_t *init_player(void);
int **init_map(void);
game_t *init_game(void);
void free_game(game_t *game);
void free_player(player_t *player);
void free_map(int **map);
void controller_move(game_t *game, float dt);
float get_delta_time(game_t *game);
bool is_wall(float x, float y, int **map);
void rotate_player(game_t *game, float rotSpeed);
int mouse_move(game_t *game, int old);
player_settings_t *init_settings(void);
void save_settings(game_t *game);
player_settings_t *restore_settings(void);
int is_player_moving(void);
void handle_player_controls(game_t *game, float moveSpeed,
    float rotSpeed);
void update_move_effect(game_t *game, float dt);
void handle_idle_state(game_t *game, float dt);
void smooth_cam_dir(game_t *game, float lerp);
void update_cam_back(game_t *game, float dt);
void smooth_cam_plane(game_t *game, float lerp);

#endif /* !GAME_H_ */
