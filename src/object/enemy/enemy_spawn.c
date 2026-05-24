/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** enemy_spawn
*/

#include "game.h"
#include "enemy/enemy.h"
#include "enemy/enemy_anim.h"
#include "enemy/enemy_def.h"
#include <stdlib.h>

void add_spawn_point(game_t *game, float x, float y, int type)
{
    int i = game->num_spawn_points;

    if (i >= MAX_SPAWN_POINTS)
        return;
    game->spawn_points[i].x = x;
    game->spawn_points[i].y = y;
    game->spawn_points[i].enemy_type = type;
    game->num_spawn_points++;
}

static void reset_sprite_anim(sprite_t *sp)
{
    sp->anim.state = ANIM_IDLE;
    sp->anim.frame = 0;
    sp->anim.timer = 0.0f;
    sp->anim.death_done = false;
    sp->anim.shoot_just_ended = false;
    sp->walk_frame_index = 0;
    sp->walk_frame_timer = 0.0f;
    if (sp->shoot_frames) {
        sp->shoot_frames->current = 0;
        sp->shoot_frames->timer = 0.0f;
    }
    if (sp->death_frames)
        reset_death_frames(sp->death_frames);
    enemy_anim_get_rect(ANIM_IDLE, 0, &sp->sheet_rect);
}

static void reset_sprite_nav(game_t *game, int idx)
{
    game->nav[idx].path.len = 0;
    game->nav[idx].path.step = 0;
    game->nav[idx].repath_timer = 0.0f;
}

static void respawn_enemy(game_t *game, int sprite_idx)
{
    sprite_t *sp = &game->sprites[sprite_idx];
    spawn_point_t *pt = &game->spawn_points[sprite_idx];
    const enemy_def_t *def = &get_enemy_defs()[pt->enemy_type];

    sp->x = pt->x;
    sp->y = pt->y;
    sp->health = def->max_health;
    sp->max_health = def->max_health;
    sp->state = ENEMY_IDLE;
    sp->shoot_cooldown = 0.0f;
    sp->enemy_type = pt->enemy_type;
    reset_sprite_anim(sp);
    reset_sprite_nav(game, sprite_idx);
}

static int is_ready_to_respawn(sprite_t *sp)
{
    if (sp->state != ENEMY_DEAD)
        return 0;
    if (!sp->death_frames)
        return 1;
    return sp->death_frames->done;
}

void update_respawn(game_t *game, float dt)
{
    (void)dt;
    for (int i = 0; i < game->num_sprites; i++) {
        if (is_ready_to_respawn(&game->sprites[i]))
            respawn_enemy(game, i);
    }
}
