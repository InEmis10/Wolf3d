/*
** EPITECH PROJECT, 2025
** G-MUL-100-BDX-1-1-myradar-1
** File description:
** my_strlen
*/

int my_strlen(const char *str)
{
    int len = 0;

    for (; str[len] != '\0'; len++);
    return len;
}
