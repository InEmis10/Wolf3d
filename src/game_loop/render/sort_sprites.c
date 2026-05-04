/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** sort_sprites
*/

static void swap(int *order, double *dist, int i, int j)
{
    int tmp_o = order[i];
    double tmp_d = dist[i];

    order[i] = order[j];
    dist[i] = dist[j];
    order[j] = tmp_o;
    dist[j] = tmp_d;
}

static void sort_inner(int *order, double *dist, int i, int n)
{
    int j = i + 1;
    
    while (j < n) {
        if (dist[i] < dist[j])
            swap(order, dist, i, j);
        j++;
    }
}

void sort_sprites(int *order, double *dist, int n)
{
    int i = 0;

    while (i < n - 1) {
        sort_inner(order, dist, i, n);
        i++;
    }
}
