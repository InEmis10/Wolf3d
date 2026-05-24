/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** test_walkspeed_utils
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

int set_walkspeed(player_t *player, float walkspeed);
int add_walkspeed(player_t *player, float walkspeed);
int remove_walkspeed(player_t *player, float walkspeed);

static player_t *make_player(float walk_speed)
{
    player_t *p = malloc(sizeof(player_t));
    p->stats = malloc(sizeof(player_stat_t));
    p->stats->walk_speed = walk_speed;
    return p;
}

static void free_player_test(player_t *p)
{
    free(p->stats);
    free(p);
}

/* set_walkspeed */
Test(walkspeed, set_walkspeed_normal)
{
    player_t *p = make_player(5.0f);
    int ret = set_walkspeed(p, 10.0f);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->walk_speed, 10.0f, 0.001f);
    free_player_test(p);
}

Test(walkspeed, set_walkspeed_null)
{
    int ret = set_walkspeed(NULL, 10.0f);
    cr_assert_eq(ret, EXIT_ERROR);
}

/* add_walkspeed */
Test(walkspeed, add_walkspeed_normal)
{
    player_t *p = make_player(5.0f);
    int ret = add_walkspeed(p, 3.0f);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->walk_speed, 8.0f, 0.001f);
    free_player_test(p);
}

Test(walkspeed, add_walkspeed_null)
{
    int ret = add_walkspeed(NULL, 3.0f);
    cr_assert_eq(ret, EXIT_ERROR);
}

/* remove_walkspeed */
Test(walkspeed, remove_walkspeed_normal)
{
    player_t *p = make_player(10.0f);
    int ret = remove_walkspeed(p, 3.0f);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->walk_speed, 7.0f, 0.001f);
    free_player_test(p);
}

Test(walkspeed, remove_walkspeed_floor_zero)
{
    player_t *p = make_player(2.0f);
    int ret = remove_walkspeed(p, 10.0f);
    cr_assert_eq(ret, EXIT_SUCCESS);
    cr_assert_float_eq(p->stats->walk_speed, 0.0f, 0.001f);
    free_player_test(p);
}

Test(walkspeed, remove_walkspeed_null)
{
    int ret = remove_walkspeed(NULL, 3.0f);
    cr_assert_eq(ret, EXIT_ERROR);
}

/* my_strlen */
Test(utils, my_strlen_normal)
{
    cr_assert_eq(my_strlen("hello"), 5);
}

Test(utils, my_strlen_empty)
{
    cr_assert_eq(my_strlen(""), 0);
}

Test(utils, my_strlen_single)
{
    cr_assert_eq(my_strlen("a"), 1);
}

/* my_strncmp */
Test(utils, my_strncmp_equal)
{
    cr_assert(my_strncmp("hello", "hello", 5));
}

Test(utils, my_strncmp_different)
{
    cr_assert_not(my_strncmp("hello", "world", 5));
}

Test(utils, my_strncmp_null)
{
    cr_assert_not(my_strncmp(NULL, "hello", 5));
}
