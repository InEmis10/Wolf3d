/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** enemy_walk_frames
*/

#include "enemy/enemy_anim.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static walk_frames_t *init_walk_frames(void)
{
    walk_frames_t *wf;
    int i;

    wf = malloc(sizeof(walk_frames_t));
    if (!wf)
        return NULL;
    wf->count = 0;
    for (i = 0; i < ENEMY_MAX_WALK_IMAGES; i++)
        wf->images[i] = NULL;
    return wf;
}

static int fill_walk_frames(walk_frames_t *wf, const char *folder)
{
    char path[256];
    sfImage *img;
    int i;

    i = 0;
    while (i < ENEMY_MAX_WALK_IMAGES) {
        snprintf(path, sizeof(path), "%s/enemy_walk_%d.png", folder, i);
        img = sfImage_createFromFile(path);
        if (!img)
            break;
        wf->images[i] = img;
        wf->count++;
        i++;
    }
    return wf->count;
}

walk_frames_t *load_walk_frames(const char *folder)
{
    walk_frames_t *wf;

    wf = init_walk_frames();
    if (!wf)
        return NULL;
    if (fill_walk_frames(wf, folder) == 0) {
        free(wf);
        printf("Warning: no walk frames found in %s\n", folder);
        return NULL;
    }
    printf("Loaded %d walk frames from %s\n", wf->count, folder);
    return wf;
}

void free_walk_frames(walk_frames_t *wf)
{
    int i;

    if (!wf)
        return;
    for (i = 0; i < wf->count; i++)
        if (wf->images[i])
            sfImage_destroy(wf->images[i]);
    free(wf);
}

sfImage *get_walk_frame(walk_frames_t *wf, int frame_index)
{
    if (!wf || wf->count == 0)
        return NULL;
    return wf->images[frame_index % wf->count];
}
