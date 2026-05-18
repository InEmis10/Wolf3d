/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** Enemy AI
*/

#include "game.h"
#include "enemy.h"
#include <math.h>

static void request_path(sprite_nav_t *nav, sprite_t *sp, game_t *game)
{
    astar_pos_t start;
    astar_pos_t goal;

    start.x = (int)sp->x;
    start.y = (int)sp->y;
    goal.x = (int)game->player->x;
    goal.y = (int)game->player->y;
    nav->repath_timer = 0.0f;
    if (start.x == goal.x && start.y == goal.y) {
        nav->path.len = 0;
        return;
    }
    astar(&start, &goal, game->map, &nav->path);
}

static float vec2_len(float dx, float dy)
{
    return sqrtf(dx * dx + dy * dy);
}

static int advance_waypoint(sprite_nav_t *nav, sprite_t *sp, float dt)
{
    float tx = (float)nav->path.x[nav->path.step] + 0.5f;
    float ty = (float)nav->path.y[nav->path.step] + 0.5f;
    float dx = tx - sp->x;
    float dy = ty - sp->y;
    float dist = vec2_len(dx, dy);
    float speed;

    if (dist < WAYPOINT_RADIUS) {
        nav->path.step++;
        return nav->path.step < nav->path.len;
    }
    speed = ENEMY_SPEED * dt;
    if (speed > dist)
        speed = dist;
    sp->x += (dx / dist) * speed;
    sp->y += (dy / dist) * speed;
    return 1;
}

static int follow_path(sprite_nav_t *nav, sprite_t *sp, float dt)
{
    if (!nav->path.len || nav->path.step >= nav->path.len)
        return 0;
    return advance_waypoint(nav, sp, dt);
}

static int needs_repath(sprite_nav_t *nav)
{
    return nav->repath_timer >= ENEMY_REPATH_INTERVAL
        || nav->path.step >= nav->path.len;
}

void update_enemy(sprite_t *sp, sprite_nav_t *nav, game_t *game, float dt)
{
    if (!sp || !nav || !game || !game->player || !game->map)
        return;
    nav->repath_timer += dt;
    if (needs_repath(nav))
        request_path(nav, sp, game);
    follow_path(nav, sp, dt);
}
