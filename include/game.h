/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** game
*/

#ifndef GAME_H_
    #define GAME_H_

    #include <SFML/Graphics/Image.h>
    #include <SFML/System/Clock.h>
    #include <SFML/Audio.h>
    #include <SFML/Graphics/RenderWindow.h>
    #include <stdbool.h>
    #include "gui.h"
    #include "object/player.h"
    #include "default_values.h"
    #include "event.h"
    #include "enemy/enemy_anim.h"
    #include "enemy/enemy_def.h"
    #include "wall_textures.h"

    #define MAX_MAP_WIDTH 200
    #define MAX_MAP_HEIGHT 200
    #define DEFAULT_MAP_WIDTH 20
    #define DEFAULT_MAP_HEIGHT 20
    #define PLAYER_STEP 2
    #define CAMERA_ROT_SPEED 3
    #define BORDER_SIZE 1.4
    #define SHADOW_DIST 2.0
    #define A_BUTTON 0
    #define B_BUTTON 1
    #define X_BUTTON 2
    #define Y_BUTTON 3
    #define LB_BUTTON 4
    #define RB_BUTTON 5
    #define BACK_BUTTON 6
    #define START_BUTTON 7
    #define LS_BUTTON 8
    #define RS_BUTTON 9
    #define HOME_BUTTON 10
    #define JOY_MAX 10
    #define MAX_STRING_LEN 256
    #define STDIN 0
    #define SETTINGS_SET_PATH "./.save/settings.wlf"
    #define PLAYER_SAVE_PATH "./.save/player/"
    #define FLASH_VISOR_TIME 20
    #define MAX_SPAWN_POINTS 16
    #define MAX_ENEMIES 5
    #define ASTAR_MAX_PATH 256

/* Forward: astar_path_t defined fully in astar.h, but we only need it here
   as a struct member - declare it inline to avoid circular include */
typedef struct {
    int x[ASTAR_MAX_PATH];
    int y[ASTAR_MAX_PATH];
    int len;
    int step;
} astar_path_t;

typedef struct sprite_nav_s {
    astar_path_t path;
    float repath_timer;
} sprite_nav_t;

typedef enum {
    ENEMY_DEAD,
    ENEMY_IDLE,
    ENEMY_CHASE,
    ENEMY_ATTACK,
} enemy_state_t;

typedef struct spawn_point_s {
    float x;
    float y;
    int enemy_type;
} spawn_point_t;

typedef struct sprite_s {
    float x;
    float y;
    sfImage *texture;
    int uDiv;
    int vDiv;
    int vMove;
    int vMoveScreen;
    enemy_state_t state;
    float shoot_cooldown;
    float health;
    float max_health;
    walk_frames_t *walk_frames;
    int walk_frame_index;
    float walk_frame_timer;
    shoot_frames_t *shoot_frames;
    death_frames_t *death_frames;
    int enemy_type;
    enemy_anim_t anim;
    sfIntRect sheet_rect;
} sprite_t;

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

typedef struct weapon_s {
    sfSprite *sprite;
    sfVector2f pos;
    sfIntRect area;
    sfClock *anim_clock;
} weapon_t;

typedef struct {
    sfImage *buffer;
    wall_texture_registry_t *wall_textures;
    sfImage *floor_tex;
    sfImage *ceil_tex;
    sfTexture *tex;
    sfSprite *sprite;
    weapon_t *gun;
    weapon_t *knife;
    double *z_buffer;
} render_ctx_t;

typedef struct draw_cell_params_s {
    render_ctx_t *ctx;
    int ox;
    int oy;
    int cell;
    sfColor color;
} draw_cell_params_t;

typedef struct shoot_s {
    bool shooting;
    float dt;
    float cooldown;
    sfClock *clock;
    int hit_flash;
    sfMusic *gun;
    sfMusic *reload;
    sfMusic *knife;
    sfMusic *damage;
} shoot_t;

typedef struct map_s {
    size_t cols;
    size_t rows;
    char **map;
    size_t player_pos[2];
} map_t;

typedef struct game_s {
    player_t *player;
    map_t *map;
    sfClock *clock;
    sfClock *shake;
    const char **argv;
    bool earthquake;
    sprite_t *sprites;
    int num_sprites;
    sfRenderWindow *window;
    gui_t *guis;
    render_ctx_t *render_ctx;
    float dt;
    bool running;
    player_settings_t *settings;
    font_t *font;
    texture_t *gui_tex;
    shoot_t *shoot;
    sfMusic *background_music;
    sfView *game_view;
    spawn_point_t spawn_points[MAX_SPAWN_POINTS];
    int num_spawn_points;
    float respawn_timer;
    float respawn_interval;
    sprite_nav_t nav[MAX_ENEMIES];
} game_t;

//core
void update(game_t *game, float dt);
void display(game_t *game);
void event(game_t *game);
void game_loop(game_t *game);
game_t *init_game(const char **argv, sfRenderWindow *window);
void free_game(game_t *game);
void free_gui_texture(texture_t *texture);
void cleanup_render_ctx(render_ctx_t *ctx);
float get_delta_time(game_t *game);
void init_player_position(player_t *player, map_t *map);
void fix_pos(game_t *game);
void change_res(game_t *game);
void set_volume(game_t *game, sfEvent *event);

//Map
map_t *init_map(game_t *game);
void free_map(map_t *map);
bool is_wall(float x, float y, map_t *map);

//Sprites
int init_sprites(game_t *game);
void add_spawn_point(game_t *game, float x, float y, int type);
void update_respawn(game_t *game, float dt);

//Control
void switch_weapon(game_t *game, sfEvent *event);
void select_weapon_0(game_t *game);
void select_weapon_1(game_t *game);
void controller_move(game_t *game, float dt);
int mouse_move(game_t *game, int old);
void handle_player_controls(game_t *game, float moveSpeed,
    float rotSpeed);
void update_move_effect(game_t *game, float dt);
void handle_idle_state(game_t *game, float dt);
void smooth_cam_dir(game_t *game, float lerp);
void update_cam_back(game_t *game, float dt);
void smooth_cam_plane(game_t *game, float lerp);
void handle_key_pressed(game_t *game, sfEvent *event);
void handle_joystick_button_pressed(game_t *game, sfEvent *event);
void animate_shoot(game_t *game);
void earthquake(game_t *game);

void stop_music(sfMusic *music);
void play_music(sfMusic *music);

void player_shoot_hitscan(game_t *game);
void remove_health_enemy(game_t *game, sprite_t *enemy, float dmg);
void set_fullscreen(game_t *game);

#endif /* !GAME_H_ */
