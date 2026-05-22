/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** enemy_shoot_frames
*/

#include "enemy/enemy_anim.h"
#include <stdlib.h>
#include <stdio.h>

static float get_frame_duration(int frame)
{
    if (frame == 1)
        return SHOOT_FRAME_DURATION_1;
    return SHOOT_FRAME_DURATION_0;
}

static shoot_frames_t *init_shoot_frames(void)
{
    shoot_frames_t *sf;
    int i;

    sf = malloc(sizeof(shoot_frames_t));
    if (!sf)
        return NULL;
    sf->count = 0;
    sf->current = 0;
    sf->timer = 0.0f;
    for (i = 0; i < ENEMY_MAX_SHOOT_IMAGES; i++)
        sf->images[i] = NULL;
    return sf;
}

static int fill_shoot_frames(shoot_frames_t *sf, const char *folder)
{
    char path[256];
    sfImage *img;
    int i;

    i = 0;
    while (i < ENEMY_MAX_SHOOT_IMAGES) {
        snprintf(path, sizeof(path), "%s/enemy_shoot_%d.png", folder, i);
        img = sfImage_createFromFile(path);
        if (!img)
            break;
        sf->images[i] = img;
        sf->count++;
        i++;
    }
    return sf->count;
}

shoot_frames_t *load_shoot_frames(const char *folder)
{
    shoot_frames_t *sf;

    sf = init_shoot_frames();
    if (!sf)
        return NULL;
    if (fill_shoot_frames(sf, folder) == 0) {
        free(sf);
        printf("Warning: no shoot frames found in %s\n", folder);
        return NULL;
    }
    printf("Loaded %d shoot frames from %s\n", sf->count, folder);
    return sf;
}

void free_shoot_frames(shoot_frames_t *sf)
{
    int i;

    if (!sf)
        return;
    for (i = 0; i < sf->count; i++)
        if (sf->images[i])
            sfImage_destroy(sf->images[i]);
    free(sf);
}

sfImage *get_shoot_frame(shoot_frames_t *sf)
{
    if (!sf || sf->count == 0)
        return NULL;
    return sf->images[sf->current % sf->count];
}

int update_shoot_frames(shoot_frames_t *sf, float dt)
{
    int fired = 0;

    if (!sf || sf->count == 0)
        return 0;
    sf->timer += dt;
    if (sf->timer >= get_frame_duration(sf->current)) {
        sf->timer = 0.0f;
        sf->current = (sf->current + 1) % sf->count;
        if (sf->current == 1)
            fired = 1;
    }
    return fired;
}
