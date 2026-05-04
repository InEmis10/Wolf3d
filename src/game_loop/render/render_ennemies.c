/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** render_ennemies.c
*/

#include <math.h>
#include <stdlib.h>
#include "render.h"

static void get_sprite_transfo(sfVector2f *buff_transfo, billboard_t *bill,
    player_t *plr)
{
    float inv_det = 0;
    float transfoX = 0;
    float transfoY = 0;
    float dx = 0;
    float dy = 0;

    if (!buff_transfo || !bill || !plr)
        return;
    dx = bill->x - plr->x;
    dy = bill->y - plr->y;
    inv_det = 1.0f / (plr->planeX * plr->dirY - plr->dirX * plr->planeY);
    transfoX = inv_det * (plr->dirY * dx - plr->dirX * dy);
    transfoY = inv_det * (-plr->planeY * dx + plr->planeX * dy);
    buff_transfo->x = transfoX;
    buff_transfo->y = transfoY;
}

static void get_sprite_size(sfVector2i *buff_size, const sfVector2f *transfo)
{
    int spriteScreenX = 0;
    int spriteHeight = 0;

    if (!buff_size || !transfo)
        return;
    spriteHeight = fabsf((int) SCREEN_HEIGHT / (transfo->y));
    spriteScreenX = (int) (SCREEN_WIDTH / 2) * (1.0f + transfo->x / transfo->y);
    buff_size->x = spriteScreenX;
    buff_size->y = spriteHeight;
}

int draw_billboard(billboard_t *bill, player_t *plr)
{
    sfVector2f transfo = {0, 0};
    sfVector2i size = {0, 0};

    if (!bill || !plr)
        return 84;
    get_sprite_transfo(&transfo, bill, plr);
    get_sprite_size(&size, &transfo);
    return EXIT_SUCCESS;
}
