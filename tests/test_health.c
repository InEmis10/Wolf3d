/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** test_health
*/

#include <criterion/criterion.h>
#include <stdlib.h>
#include <stdbool.h>
#include "include.h"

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
    int gui_id;
    float x; float y;
    float dirX; float dirY;
    float planeX; float planeY;
    float sneak; float light;
    float camDirX; float camDirY;
    float camPlaneX; float camPlaneY;
    float head_move_effect;
    float move_effect_phase;
    float move_effect_amount;
    float move_effect_speed;
    float cam_smooth;
    float cam_back;
    float cam_back_target;
    float cam_back_smooth;
    void *currency;
    player_stat_t *stats;
    void *settings;
    void *attributes;
} player_t;

int add_health(player_t *player, float health);
int remove_health(player_t *player, float health);
int set_health(player_t *player, float health);
int add_max_health(player_t *player, float health, bool is_max_health);
int remove_max_health(player_t *player, float health, bool is_max_health);
int set_max_health(player_t *player, float health, bool is_max_health);

static player_t *make_player(float health, float max_health)
{
    player_t *p = malloc(sizeof(player_t));
    p->stats = malloc(sizeof(player_stat_t));
    p->stats->health = health;
    p->stats->max_health = max_health;
    return p;
}

static void free_player_test(player_t *p)
{
    free(p->stats);
    free(p);
}

/* add_health */
Test(health, add_health_normal)
{
    player_t *p = make_player(50.0f, 100.0f);
    int ret = add_health(p, 20.0f);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->health, 70.0f, 0.001f);
    free_player_test(p);
}

Test(health, add_health_cap_at_max)
{
    player_t *p = make_player(90.0f, 100.0f);
    int ret = add_health(p, 50.0f);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->health, 100.0f, 0.001f);
    free_player_test(p);
}

Test(health, add_health_null_player)
{
    int ret = add_health(NULL, 10.0f);
    cr_assert_eq(ret, EXIT_ERROR);
}

/* remove_health */
Test(health, remove_health_normal)
{
    player_t *p = make_player(80.0f, 100.0f);
    int ret = remove_health(p, 30.0f);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->health, 50.0f, 0.001f);
    free_player_test(p);
}

Test(health, remove_health_floor_at_zero)
{
    player_t *p = make_player(10.0f, 100.0f);
    int ret = remove_health(p, 50.0f);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->health, 0.0f, 0.001f);
    free_player_test(p);
}

Test(health, remove_health_null)
{
    int ret = remove_health(NULL, 10.0f);
    cr_assert_eq(ret, EXIT_ERROR);
}

/* set_health */
Test(health, set_health_normal)
{
    player_t *p = make_player(50.0f, 100.0f);
    int ret = set_health(p, 42.0f);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->health, 42.0f, 0.001f);
    free_player_test(p);
}

Test(health, set_health_null)
{
    int ret = set_health(NULL, 42.0f);
    cr_assert_eq(ret, EXIT_ERROR);
}

/* add_max_health */
Test(health, add_max_health_no_set)
{
    player_t *p = make_player(50.0f, 100.0f);
    int ret = add_max_health(p, 50.0f, false);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->max_health, 150.0f, 0.001f);
    free_player_test(p);
}

Test(health, add_max_health_null)
{
    int ret = add_max_health(NULL, 10.0f, false);
    cr_assert_eq(ret, EXIT_ERROR);
}

/* remove_max_health */
Test(health, remove_max_health_normal)
{
    player_t *p = make_player(100.0f, 100.0f);
    int ret = remove_max_health(p, 20.0f, false);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->max_health, 80.0f, 0.001f);
    free_player_test(p);
}

Test(health, remove_max_health_null)
{
    int ret = remove_max_health(NULL, 20.0f, false);
    cr_assert_eq(ret, EXIT_ERROR);
}

/* set_max_health */
Test(health, set_max_health_normal)
{
    player_t *p = make_player(100.0f, 100.0f);
    int ret = set_max_health(p, 200.0f, false);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->max_health, 200.0f, 0.001f);
    free_player_test(p);
}

Test(health, set_max_health_null)
{
    int ret = set_max_health(NULL, 200.0f, false);
    cr_assert_eq(ret, EXIT_ERROR);
}