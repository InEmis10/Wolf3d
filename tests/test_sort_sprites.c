/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** test_sort_sprites
*/

#include <criterion/criterion.h>
#include <stdlib.h>

void sort_sprites(int *order, double *dist, int n);

Test(sort_sprites, already_sorted)
{
    int order[] = {0, 1, 2};
    double dist[] = {9.0, 4.0, 1.0};

    sort_sprites(order, dist, 3);
    cr_assert_eq(order[0], 0);
    cr_assert_float_eq(dist[0], 9.0, 0.001);
}

Test(sort_sprites, reverse_order)
{
    int order[] = {0, 1, 2};
    double dist[] = {1.0, 4.0, 9.0};

    sort_sprites(order, dist, 3);
    cr_assert_float_eq(dist[0], 9.0, 0.001);
    cr_assert_float_eq(dist[1], 4.0, 0.001);
    cr_assert_float_eq(dist[2], 1.0, 0.001);
}

Test(sort_sprites, single_element)
{
    int order[] = {0};
    double dist[] = {5.0};

    sort_sprites(order, dist, 1);
    cr_assert_eq(order[0], 0);
}
