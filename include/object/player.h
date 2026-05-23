/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** player.h
*/
#include "stdbool.h"
#include <SFML/Graphics.h>

#ifndef G_ING_210_BDX_2_1_WOLF3D_1_PLAYER_H
    #define G_ING_210_BDX_2_1_WOLF3D_1_PLAYER_H
    #define DEFAULT_MAX_ARMOR 0.0f
    #define DEFAULT_MAX_HEALTH 100.0f
    #define DEFAULT_MAX_STAMINA 100.0f
    #define DEFAULT_WALK_SPEED 14.0f
    #define DEFAULT_MAX_AMMO 60
    #define DEFAULT_MAG_SIZE 4

typedef struct gui_s gui_t;
typedef struct game_s game_t;
typedef enum gui_id gui_id_t;

typedef struct {
    float posX;
    float posY;
    float dirX;
    float dirY;
    float planeX;
    float planeY;
} player_pos_t;

typedef struct vect_s {
    int x;
    int y;
} vect_t;


typedef struct settings_s {
    bool fullscreen;
    float sens;
    vect_t game_resolution;
    int fps;
    float fov;
    size_t volume;
    size_t brightness;
    bool cam_smooth;
    size_t weapon;
} player_settings_t;

typedef struct player_attribute_s {
    bool lock_camera;
    bool lock_move;
    bool damage_enable;
    bool friendly_fire;
    bool fire_enable;
    bool light_enable;
    bool sprint_enable;
    bool map_enable;
    bool gun_enable;
} player_attribute_t;

typedef struct currency_s {
    int money;
    int score;
} currency_t;

typedef struct player_stat_s {
    float health;
    float max_health;
    float stamina;
    float max_stamina;
    float armor;
    float max_armor;
    float walk_speed;
    int ammo;
    int mag;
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
    currency_t *currency;
    player_stat_t *stats;
    player_settings_t *settings;
    player_attribute_t *attributes;
} player_t;

typedef struct map_s map_t;

//Init
void free_player(player_t *player);
player_t *init_player(map_t *map);
player_stat_t *init_stats(player_t *player);

//Mouvement
void rotate_player(game_t *game, float rotSpeed);

//Settings
player_settings_t *init_settings(void);
void save_settings(game_t *game);
void save_player(game_t *game);
player_t *restore_player(void);
player_settings_t *restore_settings(void);
int is_player_moving(void);

//Ammo
void reload_weapon(game_t *game);

//stats
int add_health(player_t *player, float health);
int remove_health(player_t *player, float health);
int set_health(player_t *player, float health);
int add_max_health(player_t *player, float health, bool is_max_health);
int remove_max_health(player_t *player, float health, bool is_max_health);
int set_max_health(player_t *player, float health, bool is_max_health);

int add_armor(player_t *player, float armor);
int set_armor(player_t *player, float armor);
int remove_armor(player_t *player, float armor);
int add_max_armor(player_t *player, float max_armor, bool is_set_armor);
int remove_max_armor(player_t *player, float max_armor, bool is_set_armor);
int set_max_armor(player_t *player, float max_armor, bool is_set_armor);

int add_walkspeed(player_t *player, float stamina);
int set_stamina(player_t *player, float stamina);
int remove_stamina(player_t *player, float stamina);
int add_max_stamina(player_t *player, float max_stamina, bool is_set_stamina);
int remove_max_stamina(player_t *, float, bool);
int set_max_stamina(player_t *player, float max_stamina, bool is_set_stamina);

int add_walkspeed(player_t *player, float walkspeed);
int set_walkspeed(player_t *player, float walkspeed);
int remove_walkspeed(player_t *player, float walkspeed);

#endif //G_ING_210_BDX_2_1_WOLF3D_1_PLAYER_H
