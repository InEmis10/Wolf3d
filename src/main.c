/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** main
*/

#include "include.h"

int main(const int argc, const char **argv, const char **env)
{
    if (check_env(env))
        return wolf3d(argc, argv);
    return EXIT_ERROR;
}
