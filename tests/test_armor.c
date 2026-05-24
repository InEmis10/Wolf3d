/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** test_armor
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

int add_armor(player_t *player, float armor);
int remove_armor(player_t *player, float armor);
int set_armor(player_t *player, float armor);
int add_max_armor(player_t *player, float max_armor, bool is_set_armor);
int remove_max_armor(player_t *player, float max_armor, bool is_set_armor);
int set_max_armor(player_t *player, float max_armor, bool is_set_armor);

static player_t *make_player(float armor, float max_armor)
{
    player_t *p = malloc(sizeof(player_t));
    p->stats = malloc(sizeof(player_stat_t));
    p->stats->armor = armor;
    p->stats->max_armor = max_armor;
    return p;
}

static void free_player_test(player_t *p)
{
    free(p->stats);
    free(p);
}

/* add_armor */
Test(armor, add_armor_normal)
{
    player_t *p = make_player(20.0f, 100.0f);
    int ret = add_armor(p, 30.0f);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->armor, 50.0f, 0.001f);
    free_player_test(p);
}

Test(armor, add_armor_cap_at_max)
{
    player_t *p = make_player(90.0f, 100.0f);
    int ret = add_armor(p, 50.0f);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->armor, 100.0f, 0.001f);
    free_player_test(p);
}

Test(armor, add_armor_null)
{
    int ret = add_armor(NULL, 10.0f);
    cr_assert_eq(ret, EXIT_ERROR);
}

/* remove_armor */
Test(armor, remove_armor_normal)
{
    player_t *p = make_player(80.0f, 100.0f);
    int ret = remove_armor(p, 30.0f);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->armor, 50.0f, 0.001f);
    free_player_test(p);
}

Test(armor, remove_armor_floor_zero)
{
    player_t *p = make_player(10.0f, 100.0f);
    int ret = remove_armor(p, 50.0f);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->armor, 0.0f, 0.001f);
    free_player_test(p);
}

Test(armor, remove_armor_null)
{
    int ret = remove_armor(NULL, 10.0f);
    cr_assert_eq(ret, EXIT_ERROR);
}

/* set_armor */
Test(armor, set_armor_normal)
{
    player_t *p = make_player(50.0f, 100.0f);
    int ret = set_armor(p, 75.0f);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->armor, 75.0f, 0.001f);
    free_player_test(p);
}

Test(armor, set_armor_null)
{
    int ret = set_armor(NULL, 75.0f);
    cr_assert_eq(ret, EXIT_ERROR);
}

/* add_max_armor */
Test(armor, add_max_armor_normal)
{
    player_t *p = make_player(50.0f, 100.0f);
    int ret = add_max_armor(p, 50.0f, false);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->max_armor, 150.0f, 0.001f);
    free_player_test(p);
}

Test(armor, add_max_armor_null)
{
    int ret = add_max_armor(NULL, 50.0f, false);
    cr_assert_eq(ret, EXIT_ERROR);
}

/* remove_max_armor */
Test(armor, remove_max_armor_normal)
{
    player_t *p = make_player(50.0f, 100.0f);
    int ret = remove_max_armor(p, 20.0f, false);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->max_armor, 80.0f, 0.001f);
    free_player_test(p);
}

Test(armor, remove_max_armor_null)
{
    int ret = remove_max_armor(NULL, 20.0f, false);
    cr_assert_eq(ret, EXIT_ERROR);
}

/* set_max_armor */
Test(armor, set_max_armor_normal)
{
    player_t *p = make_player(50.0f, 100.0f);
    int ret = set_max_armor(p, 200.0f, false);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->max_armor, 200.0f, 0.001f);
    free_player_test(p);
}

Test(armor, set_max_armor_null)
{
    int ret = set_max_armor(NULL, 200.0f, false);
    cr_assert_eq(ret, EXIT_ERROR);
}