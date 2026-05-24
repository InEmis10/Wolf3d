/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** init_sprites
*/

#include "game.h"
#include "enemy/enemy_anim.h"
#include "enemy/enemy_def.h"
#include "enemy/enemy.h"
#include "include.h"
#include <stdlib.h>
#include <stdio.h>

static void init_sprite_pos_at(sprite_t *sp, float x, float y)
{
    sp->x = x;
    sp->y = y;
    sp->uDiv = 1;
    sp->vDiv = 1;
    sp->vMove = 0;
    sp->vMoveScreen = 0;
}

static void init_sprite_stats(sprite_t *sp, int type)
{
    const enemy_def_t *def = &get_enemy_defs()[type];

    sp->enemy_type = type;
    sp->state = ENEMY_IDLE;
    sp->shoot_cooldown = 0.0f;
    sp->health = def->max_health;
    sp->max_health = def->max_health;
}

static void init_sprite_anim(sprite_t *sp)
{
    const enemy_def_t *def = &get_enemy_defs()[sp->enemy_type];

    sp->anim.state = ANIM_IDLE;
    sp->anim.frame = 0;
    sp->anim.timer = 0.0f;
    sp->anim.death_done = false;
    sp->anim.shoot_just_ended = false;
    sp->walk_frames = load_walk_frames(def->asset_folder);
    sp->walk_frame_index = 0;
    sp->walk_frame_timer = 0.0f;
    sp->shoot_frames = load_shoot_frames(def->asset_folder);
    sp->death_frames = load_death_frames(def->asset_folder);
    enemy_anim_get_rect(ANIM_IDLE, 0, &sp->sheet_rect);
}

static int init_sprite_texture(sprite_t *sp)
{
    const enemy_def_t *def = &get_enemy_defs()[sp->enemy_type];
    char path[256];

    snprintf(path, sizeof(path), "%s/enemy_walk_0.png", def->asset_folder);
    sp->texture = sfImage_createFromFile(path);
    if (!sp->texture)
        return EXIT_ERROR;
    return EXIT_SUCCESS;
}

static void register_spawn_points(game_t *game)
{
    game->num_spawn_points = 0;
    add_spawn_point(game, 5.5f, 5.5f, 0);
    add_spawn_point(game, 8.0f, 3.0f, 0);
    add_spawn_point(game, 3.0f, 8.0f, 0);
    add_spawn_point(game, 12.0f, 6.0f, 0);
    add_spawn_point(game, 6.0f, 12.0f, 0);
}

static int init_sprite_at(game_t *game, int i)
{
    sprite_t *sp;

    sp = &game->sprites[i];
    init_sprite_pos_at(sp, game->spawn_points[i].x, game->spawn_points[i].y);
    init_sprite_stats(sp, game->spawn_points[i].enemy_type);
    init_sprite_anim(sp);
    return init_sprite_texture(sp);
}

static int init_sprites_loop(game_t *game)
{
    int i;

    i = 0;
    while (i < game->num_sprites) {
        if (init_sprite_at(game, i) == EXIT_ERROR)
            return EXIT_ERROR;
        i++;
    }
    return EXIT_SUCCESS;
}

int init_sprites(game_t *game)
{
    register_spawn_points(game);
    game->num_sprites = game->num_spawn_points;
    game->sprites = malloc(sizeof(sprite_t) * MAX_ENEMIES);
    if (!game->sprites)
        return EXIT_ERROR;
    game->respawn_timer = 0.0f;
    game->respawn_interval = 0.0f;
    return init_sprites_loop(game);
}
