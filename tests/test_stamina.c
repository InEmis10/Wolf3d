/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** test_stamina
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

int add_stamina(player_t *player, float stamina);
int remove_stamina(player_t *player, float stamina);
int set_stamina(player_t *player, float stamina);
int add_max_stamina(player_t *player, float max_stamina, bool is_set_stamina);
int remove_max_stamina(player_t *player, float max_stamina, bool is_set_stamina);
int set_max_stamina(player_t *player, float max_stamina, bool is_set_stamina);

static player_t *make_player(float stamina, float max_stamina)
{
    player_t *p = malloc(sizeof(player_t));
    p->stats = malloc(sizeof(player_stat_t));
    p->stats->stamina = stamina;
    p->stats->max_stamina = max_stamina;
    return p;
}

static void free_player_test(player_t *p)
{
    free(p->stats);
    free(p);
}

/* add_stamina */
Test(stamina, add_stamina_normal)
{
    player_t *p = make_player(50.0f, 100.0f);
    int ret = add_stamina(p, 20.0f);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->stamina, 70.0f, 0.001f);
    free_player_test(p);
}

Test(stamina, add_stamina_cap)
{
    player_t *p = make_player(90.0f, 100.0f);
    int ret = add_stamina(p, 50.0f);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->stamina, 100.0f, 0.001f);
    free_player_test(p);
}

Test(stamina, add_stamina_null)
{
    int ret = add_stamina(NULL, 10.0f);
    cr_assert_eq(ret, EXIT_ERROR);
}

/* remove_stamina */
Test(stamina, remove_stamina_normal)
{
    player_t *p = make_player(80.0f, 100.0f);
    int ret = remove_stamina(p, 30.0f);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->stamina, 50.0f, 0.001f);
    free_player_test(p);
}

Test(stamina, remove_stamina_floor_zero)
{
    player_t *p = make_player(10.0f, 100.0f);
    int ret = remove_stamina(p, 50.0f);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->stamina, 0.0f, 0.001f);
    free_player_test(p);
}

Test(stamina, remove_stamina_null)
{
    int ret = remove_stamina(NULL, 10.0f);
    cr_assert_eq(ret, EXIT_ERROR);
}

/* set_stamina */
Test(stamina, set_stamina_normal)
{
    player_t *p = make_player(50.0f, 100.0f);
    int ret = set_stamina(p, 42.0f);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->stamina, 42.0f, 0.001f);
    free_player_test(p);
}

Test(stamina, set_stamina_null)
{
    int ret = set_stamina(NULL, 42.0f);
    cr_assert_eq(ret, EXIT_ERROR);
}

/* add_max_stamina */
Test(stamina, add_max_stamina_normal)
{
    player_t *p = make_player(50.0f, 100.0f);
    int ret = add_max_stamina(p, 50.0f, false);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->max_stamina, 150.0f, 0.001f);
    free_player_test(p);
}

Test(stamina, add_max_stamina_null)
{
    int ret = add_max_stamina(NULL, 50.0f, false);
    cr_assert_eq(ret, EXIT_ERROR);
}

/* remove_max_stamina */
Test(stamina, remove_max_stamina_normal)
{
    player_t *p = make_player(50.0f, 100.0f);
    int ret = remove_max_stamina(p, 20.0f, false);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->max_stamina, 80.0f, 0.001f);
    free_player_test(p);
}

Test(stamina, remove_max_stamina_null)
{
    int ret = remove_max_stamina(NULL, 20.0f, false);
    cr_assert_eq(ret, EXIT_ERROR);
}

/* set_max_stamina */
Test(stamina, set_max_stamina_normal)
{
    player_t *p = make_player(50.0f, 100.0f);
    int ret = set_max_stamina(p, 200.0f, false);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->max_stamina, 200.0f, 0.001f);
    free_player_test(p);
}

Test(stamina, set_max_stamina_null)
{
    int ret = set_max_stamina(NULL, 200.0f, false);
    cr_assert_eq(ret, EXIT_ERROR);
}
