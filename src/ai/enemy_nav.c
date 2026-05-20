/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** enemy_nav
*/

#include "game.h"
#include "enemy.h"
#include "astar.h"
#include <math.h>
#include <stdio.h>

sprite_nav_t g_nav[MAX_ENEMIES];

void init_enemy_nav(void)
{
    for (int i = 0; i < MAX_ENEMIES; i++) {
        g_nav[i].path.len = 0;
        g_nav[i].path.step = 0;
        g_nav[i].repath_timer = 0.0f;
    }
}

static void repath(sprite_t *enemy, sprite_nav_t *nav, game_t *game)
{
    astar_pos_t start;
    astar_pos_t goal;

    printf("repath called\n");
    if (!enemy || !nav || !game || !game->map) {
        printf("repath: null pointer\n");
        return;
    }
    start.x = (int)enemy->x;
    start.y = (int)enemy->y;
    goal.x = (int)game->player->x;
    goal.y = (int)game->player->y;
    nav->path.len = 0;
    nav->path.step = 0;
    printf("repath: calling astar\n");
    astar(&start, &goal, game->map, &nav->path);
    printf("repath: done len=%d\n", nav->path.len);
}

static vec2_t get_waypoint_vec(sprite_t *enemy, sprite_nav_t *nav)
{
    vec2_t v;
    float tx = nav->path.x[nav->path.step] + 0.5f;
    float ty = nav->path.y[nav->path.step] + 0.5f;

    v.dx = tx - enemy->x;
    v.dy = ty - enemy->y;
    v.dist = sqrtf(v.dx * v.dx + v.dy * v.dy);
    return v;
}

static void move_enemy(sprite_t *enemy, char **map, vec2_t v, float speed)
{
    float nx = enemy->x + (v.dx / v.dist) * speed;
    float ny = enemy->y + (v.dy / v.dist) * speed;

    if (!is_wall(nx, enemy->y, map))
        enemy->x = nx;
    if (!is_wall(enemy->x, ny, map))
        enemy->y = ny;
}

void enemy_move_nav(sprite_t *enemy, sprite_nav_t *nav,
    game_t *game, float dt)
{
    vec2_t v;
    float speed = ENEMY_SPEED * dt;

    nav->repath_timer -= dt;
    if (nav->repath_timer <= 0.0f) {
        repath(enemy, nav, game);
        nav->repath_timer = ENEMY_REPATH_INTERVAL;
    }
    if (nav->path.step >= nav->path.len)
        return;
    v = get_waypoint_vec(enemy, nav);
    if (v.dist < WAYPOINT_RADIUS) {
        nav->path.step++;
        return;
    }
    move_enemy(enemy, game->map, v, speed);
}
