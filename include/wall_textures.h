/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** wall_textures - multi-texture wall registry
*/

#ifndef WALL_TEXTURES_H_
    #define WALL_TEXTURES_H_

    #include <SFML/Graphics.h>

    #define MAX_WALL_TYPES 5

typedef struct {
    int wall_type;
    char *path;
    sfImage *image;
    unsigned tex_w;
    unsigned tex_h;
} wall_texture_entry_t;

typedef struct {
    wall_texture_entry_t entries[MAX_WALL_TYPES];
    int count;
    int fallback;
} wall_texture_registry_t;

wall_texture_registry_t *init_wall_textures(void);

void free_wall_textures(wall_texture_registry_t *reg);

sfImage *get_wall_texture(const wall_texture_registry_t *reg, int wall_type);

sfImage *get_wall_texture_ex(const wall_texture_registry_t *reg,
    int wall_type, unsigned *tex_w, unsigned *tex_h);

#endif /* !WALL_TEXTURES_H_ */
