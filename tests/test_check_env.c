/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** test_check_env
*/

#include <criterion/criterion.h>
#include <stdbool.h>

bool check_env(const char **env);

Test(check_env, valid_display)
{
    const char *env[] = {"DISPLAY=:0", NULL};
    cr_assert(check_env(env));
}

Test(check_env, valid_display_1)
{
    const char *env[] = {"DISPLAY=:1", NULL};
    cr_assert(check_env(env));
}

Test(check_env, no_display)
{
    const char *env[] = {"HOME=/home/user", "PATH=/usr/bin", NULL};
    cr_assert_not(check_env(env));
}
