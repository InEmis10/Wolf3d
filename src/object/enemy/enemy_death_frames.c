/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** enemy_death_frames
*/

#include "enemy/enemy_anim.h"
#include <stdlib.h>
#include <stdio.h>

static death_frames_t *init_death_frames(void)
{
    death_frames_t *df;
    int i;

    df = malloc(sizeof(death_frames_t));
    if (!df)
        return NULL;
    df->count = 0;
    df->current = 0;
    df->timer = 0.0f;
    df->freeze_timer = 0.0f;
    df->anim_done = false;
    df->done = false;
    for (i = 0; i < ENEMY_MAX_DEATH_IMAGES; i++)
        df->images[i] = NULL;
    return df;
}

static int fill_death_frames(death_frames_t *df, const char *folder)
{
    char path[256];
    sfImage *img;
    int i;

    i = 0;
    while (i < ENEMY_MAX_DEATH_IMAGES) {
        snprintf(path, sizeof(path), "%s/enemy_death_%d.png", folder, i);
        img = sfImage_createFromFile(path);
        if (!img)
            break;
        df->images[i] = img;
        df->count++;
        i++;
    }
    return df->count;
}

death_frames_t *load_death_frames(const char *folder)
{
    death_frames_t *df;

    df = init_death_frames();
    if (!df)
        return NULL;
    if (fill_death_frames(df, folder) == 0) {
        free(df);
        printf("Warning: no death frames found in %s\n", folder);
        return NULL;
    }
    printf("Loaded %d death frames from %s\n", df->count, folder);
    return df;
}

void free_death_frames(death_frames_t *df)
{
    int i;

    if (!df)
        return;
    for (i = 0; i < df->count; i++)
        if (df->images[i])
            sfImage_destroy(df->images[i]);
    free(df);
}

sfImage *get_death_frame(death_frames_t *df)
{
    if (!df || df->count == 0)
        return NULL;
    if (df->current >= df->count)
        return df->images[df->count - 1];
    return df->images[df->current];
}

void reset_death_frames(death_frames_t *df)
{
    if (!df)
        return;
    df->current = 0;
    df->timer = 0.0f;
    df->freeze_timer = 0.0f;
    df->anim_done = false;
    df->done = false;
}

static int update_freeze(death_frames_t *df, float dt)
{
    df->freeze_timer += dt;
    if (df->freeze_timer >= DEATH_FREEZE_DURATION)
        df->done = true;
    return df->done ? EXIT_ERROR : EXIT_SUCCESS;
}

static void advance_frame(death_frames_t *df)
{
    df->current++;
    if (df->current < df->count)
        return;
    df->current = df->count - 1;
    df->anim_done = true;
    df->freeze_timer = 0.0f;
}

static int update_anim(death_frames_t *df, float dt)
{
    float frame_duration;

    frame_duration = 1.0f / DEATH_FPS;
    df->timer += dt;
    if (df->timer >= frame_duration) {
        df->timer -= frame_duration;
        advance_frame(df);
    }
    return EXIT_SUCCESS;
}

int update_death_frames(death_frames_t *df, float dt)
{
    if (!df || df->count == 0)
        return EXIT_ERROR;
    if (df->done)
        return EXIT_ERROR;
    if (df->anim_done)
        return update_freeze(df, dt);
    return update_anim(df, dt);
}
