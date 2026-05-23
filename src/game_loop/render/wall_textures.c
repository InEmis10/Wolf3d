/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** wall_textures - multi-texture wall registry
*/

#include "wall_textures.h"
#include "include.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

static const struct {
    int wall_type;
    const char *path;
} WALL_TEXTURE_PATHS[] = {
    {1, "assets/sprite/unknow_texture.png"},
    {2, "assets/sprite/greystone.png"},
    {3, "assets/sprite/bluestone.png"},
    {4, "assets/sprite/mossy.png"},
    {5, "assets/sprite/redbrick.png"},
};

static const int ENTRY_COUNT = (int)(sizeof(WALL_TEXTURE_PATHS) /
    sizeof(WALL_TEXTURE_PATHS[0]));

static int check_entry_count(void)
{
    if (ENTRY_COUNT <= MAX_WALL_TYPES)
        return 1;
    printf("[wall_textures] Too many entries – raise MAX_WALL_TYPES\n");
    return 0;
}

static void load_entry(wall_texture_registry_t *reg, int i)
{
    reg->entries[i].wall_type = WALL_TEXTURE_PATHS[i].wall_type;
    reg->entries[i].path = (char *)WALL_TEXTURE_PATHS[i].path;
    reg->entries[i].image = sfImage_createFromFile(WALL_TEXTURE_PATHS[i].path);
    if (!reg->entries[i].image) {
        printf("[wall_textures] Failed to load: %s\n",
            WALL_TEXTURE_PATHS[i].path);
        return;
    }
    reg->entries[i].tex_w =
        (unsigned)sfImage_getSize(reg->entries[i].image).x;
    reg->entries[i].tex_h =
        (unsigned)sfImage_getSize(reg->entries[i].image).y;
    printf("[wall_textures] wall type %d: %s (%ux%u)\n",
        reg->entries[i].wall_type, reg->entries[i].path,
        reg->entries[i].tex_w, reg->entries[i].tex_h);
}

static wall_texture_registry_t *alloc_registry(void)
{
    wall_texture_registry_t *reg = malloc(sizeof(wall_texture_registry_t));
    int i;

    if (!reg)
        return NULL;
    reg->fallback = 0;
    reg->count = ENTRY_COUNT;
    i = 0;
    while (i < MAX_WALL_TYPES) {
        reg->entries[i].image = NULL;
        i++;
    }
    return reg;
}

wall_texture_registry_t *init_wall_textures(void)
{
    wall_texture_registry_t *reg;
    int i;

    if (!check_entry_count())
        return NULL;
    reg = alloc_registry();
    if (!reg)
        return NULL;
    i = 0;
    while (i < reg->count) {
        load_entry(reg, i);
        i++;
    }
    if (!reg->entries[reg->fallback].image) {
        printf("[wall_textures] FATAL: fallback texture missing\n");
        free(reg);
        return NULL;
    }
    return reg;
}

void free_wall_textures(wall_texture_registry_t *reg)
{
    int i;

    if (!reg)
        return;
    for (i = 0; i < reg->count; i++)
        if (reg->entries[i].image)
            sfImage_destroy(reg->entries[i].image);
    free(reg);
}

sfImage *get_wall_texture(const wall_texture_registry_t *reg, int wall_type)
{
    int i;

    if (!reg)
        return NULL;
    for (i = 0; i < reg->count; i++)
        if (reg->entries[i].wall_type == wall_type && reg->entries[i].image)
            return reg->entries[i].image;
    return reg->entries[reg->fallback].image;
}

static void fill_tex_size(const wall_texture_registry_t *reg,
    int i, unsigned *tex_w, unsigned *tex_h)
{
    if (tex_w)
        *tex_w = reg->entries[i].tex_w;
    if (tex_h)
        *tex_h = reg->entries[i].tex_h;
}

sfImage *get_wall_texture_ex(const wall_texture_registry_t *reg,
    int wall_type, unsigned *tex_w, unsigned *tex_h)
{
    int i = 0;

    if (!reg)
        return NULL;
    while (i < reg->count) {
        if (reg->entries[i].wall_type == wall_type && reg->entries[i].image) {
            fill_tex_size(reg, i, tex_w, tex_h);
            return reg->entries[i].image;
        }
        i++;
    }
    fill_tex_size(reg, reg->fallback, tex_w, tex_h);
    return reg->entries[reg->fallback].image;
}
