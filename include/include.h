/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** include
*/

#include <stdbool.h>
#include <SFML/Graphics/RenderWindow.h>

#ifndef INCLUDE_H_
    #define INCLUDE_H_
    #define EXIT_ERROR 84
    #define EXIT_SUCCESS 0

int my_strlen(const char *str);
int my_strncmp(char const *s1, char const *s2, int n);
bool check_env(const char **env);
int wolf3d(const int argc, const char **argv);

#endif /* !INCLUDE_H_ */
