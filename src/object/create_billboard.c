#include <stdlib.h>
#include "../../include/render.h" //Tmp
#include "../../include/include.h"

void destroy_billboard(billboard_t *bill)
{
    if (!bill)
        return ;
    free(bill);
}

int init_position(billboard_t *billboard, float x, float y)
{
    if (!billboard)
        return EXIT_ERROR;
    billboard->x = x;
    billboard->y = y;
    return EXIT_SUCCESS;
}

int init_texture(billboard_t *billboard, sfTexture *tex)
{
    if (!billboard || !tex)
        return EXIT_ERROR;
    billboard->texture = tex;
    return EXIT_SUCCESS;
}

int init_size(billboard_t *billboard, float height, float width)
{
    if (!billboard || height < 0 || width < 0)
        return EXIT_ERROR;
    billboard->width = width;
    billboard->height = height;
    return EXIT_SUCCESS;
}

billboard_t *new_billboard()
{
    billboard_t *new = malloc(sizeof(billboard_t));

    if (!new)
        return NULL;
    new->texture = NULL;
    new->width = 0.0f;
    new->height = 0.0f;
    new->x = 0.0f;
    new->y = 0.0f;
    return new;
}