/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** enemy_move
*/

#include "game.h"
#include "enemy/enemy.h"
#include "enemy/enemy_def.h"
#include <math.h>

float get_dist(sprite_t *enemy, player_t *player)
{
    float dx;
    float dy;

    dx = player->x - enemy->x;
    dy = player->y - enemy->y;
    return sqrtf(dx * dx + dy * dy);
}

void update_walk_frames(sprite_t *enemy, float dt)
{
    if (!enemy->walk_frames || enemy->walk_frames->count == 0)
        return;
    enemy->walk_frame_timer += dt;
    if (enemy->walk_frame_timer < 1.0f / ENEMY_WALK_FPS)
        return;
    enemy->walk_frame_timer -= 1.0f / ENEMY_WALK_FPS;
    enemy->walk_frame_index =
        (enemy->walk_frame_index + 1) % enemy->walk_frames->count;
    enemy->texture =
        get_walk_frame(enemy->walk_frames, enemy->walk_frame_index);
}

void reset_walk_frame(sprite_t *enemy)
{
    enemy->walk_frame_index = 0;
    enemy->walk_frame_timer = 0.0f;
    if (enemy->walk_frames && enemy->walk_frames->count > 0)
        enemy->texture = enemy->walk_frames->images[0];
}

static void handle_player_death(game_t *game)
{
    game->running = false;
    game->player->gui_id = GUI_MAIN_MENU;
    if (game->player->stats)
        game->player->stats->health = game->player->stats->max_health;
}

void enemy_shoot(sprite_t *enemy, game_t *game, float dt)
{
    const enemy_def_t *def = &get_enemy_defs()[enemy->enemy_type];
    int fired;

    if (!enemy->shoot_frames || enemy->shoot_frames->count == 0)
        return;
    fired = update_shoot_frames(enemy->shoot_frames, dt);
    enemy->texture = get_shoot_frame(enemy->shoot_frames);
    if (!fired)
        return;
    remove_health(game->player, def->shoot_damage);
    sfMusic_play(game->shoot->damage);
    if (game->player->stats && game->player->stats->health <= 0.0f)
        handle_player_death(game);
}
