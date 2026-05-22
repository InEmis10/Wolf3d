/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** check_env
*/

#include <stdbool.h>
#include <stddef.h>
#include "include.h"

static bool is_display_var(const char *env_var)
{
    const char display[] = "DISPLAY";

    return my_strncmp(display, env_var, my_strlen(display));
}

static bool is_valid_display_value(const char *env_var)
{
    return (env_var[9] == '0' || env_var[9] == '1');
}

bool check_env(const char **env)
{
    for (int i = 0; env[i] != NULL; i++) {
        if (is_display_var(env[i]) && is_valid_display_value(env[i]))
            return true;
    }
    return false;
}
