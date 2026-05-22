/*
** EPITECH PROJECT, 2025
** G-MUL-100-BDX-1-1-myradar-1
** File description:
** my_strncmp
*/

#include <stdbool.h>

int my_strncmp(char const *s1, char const *s2, int n)
{
    int i = 0;
    unsigned char c1 = '\0';
    unsigned char c2 = '\0';

    if (!s1 || !s2 || n <= 0)
        return false;
    while (i < n) {
        c1 = (unsigned char)s1[i];
        c2 = (unsigned char)s2[i];
        if (c1 == '\0' || c1 != c2)
            return false;
        i++;
    }
    return true;
}
