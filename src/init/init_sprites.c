/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** init_sprites
*/

#include "game.h"
#include "enemy/enemy_anim.h"
#include "enemy/enemy_def.h"
#include "include.h"
#include <stdlib.h>
#include <stdio.h>

static void init_sprite_pos(sprite_t *sp)
{
    sp->x = 5.5f;
    sp->y = 5.5f;
    sp->uDiv = 1;
    sp->vDiv = 1;
    sp->vMove = 0;
    sp->vMoveScreen = 0;
}

static void init_sprite_stats(sprite_t *sp, int type)
{
    const enemy_def_t *def = &ENEMY_DEFS[type];

    sp->enemy_type = type;
    sp->state = ENEMY_IDLE;
    sp->shoot_cooldown = 0.0f;
    sp->health = def->max_health;
    sp->max_health = def->max_health;
}

static void init_sprite_anim(sprite_t *sp)
{
    const enemy_def_t *def = &ENEMY_DEFS[sp->enemy_type];

    sp->anim.state = ANIM_IDLE;
    sp->anim.frame = 0;
    sp->anim.timer = 0.0f;
    sp->anim.death_done = false;
    sp->anim.shoot_just_ended = false;
    sp->walk_frames = load_walk_frames(def->asset_folder);
    sp->walk_frame_index = 0;
    sp->walk_frame_timer = 0.0f;
    sp->shoot_frames = load_shoot_frames(def->asset_folder);
    enemy_anim_get_rect(ANIM_IDLE, 0, &sp->sheet_rect);
}

static int init_sprite_texture(sprite_t *sp)
{
    const enemy_def_t *def = &ENEMY_DEFS[sp->enemy_type];
    char path[256];

    snprintf(path, sizeof(path), "%s/enemy_walk_0.png", def->asset_folder);
    sp->texture = sfImage_createFromFile(path);
    if (!sp->texture)
        return EXIT_ERROR;
    return EXIT_SUCCESS;
}

int init_sprites(game_t *game)
{
    sprite_t *sp;

    game->num_sprites = 1;
    game->sprites = malloc(sizeof(sprite_t) * game->num_sprites);
    if (!game->sprites)
        return EXIT_ERROR;
    sp = &game->sprites[0];
    init_sprite_pos(sp);
    init_sprite_stats(sp, 0);
    init_sprite_anim(sp);
    return init_sprite_texture(sp);
}
