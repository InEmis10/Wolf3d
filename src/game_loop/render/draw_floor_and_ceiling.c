/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** draw_floor_and_ceiling
*/

#include "game.h"
#include "render.h"

void draw_floor_and_ceiling(render_ctx_t *ctx, game_t *game)
{
    float dirX  = game->player->dirX;
    float dirY  = game->player->dirY;
    float planeX = game->player->planeX;
    float planeY = game->player->planeY;
    float posX  = game->player->x;
    float posY  = game->player->y;
    int   tex_w = (int)sfImage_getSize(ctx->floor_tex).x;
    int   tex_h = (int)sfImage_getSize(ctx->floor_tex).y;
    int   offset = (int)(game->player->sneak);  // décalage vertical comme les murs

    for (int y = 0; y < SCREEN_HEIGHT; y++) {
        // Horizon décalé par jump/sneak
        int horizon = SCREEN_HEIGHT / 2 + offset;

        // Est-ce une ligne de sol ou de plafond ?
        bool is_floor = y > horizon;

        // Direction des rayons à gauche et à droite pour cette ligne
        float rayDirX0 = dirX - planeX;
        float rayDirY0 = dirY - planeY;
        float rayDirX1 = dirX + planeX;
        float rayDirY1 = dirY + planeY;

        // Distance à cette ligne depuis la caméra
        int p = y - horizon;  // positif = sol, négatif = plafond
        if (p == 0) p = 1;    // évite division par zéro
        float rowDist = (SCREEN_HEIGHT / 2.0f) / (float)p;
        if (rowDist < 0) rowDist = -rowDist;

        // Pas de texture par pixel sur cette ligne
        float stepX = rowDist * (rayDirX1 - rayDirX0) / SCREEN_WIDTH;
        float stepY = rowDist * (rayDirY1 - rayDirY0) / SCREEN_WIDTH;

        // Point de départ dans le monde (pixel x=0)
        float floorX = posX + rowDist * rayDirX0;
        float floorY = posY + rowDist * rayDirY0;

        for (int x = 0; x < SCREEN_WIDTH; x++) {
            // Coordonnées texture
            int tx = (int)(floorX * tex_w) & (tex_w - 1);
            int ty = (int)(floorY * tex_h) & (tex_h - 1);

            floorX += stepX;
            floorY += stepY;

            // Shading par distance
            float shade = 1.0f - (rowDist / MAX_RENDER_DISTANCE);
            if (shade < 0) shade = 0;

            sfColor col;
            if (is_floor)
                col = sfImage_getPixel(ctx->floor_tex, tx, ty);
            else
                col = sfImage_getPixel(ctx->ceil_tex, tx, ty);

            col.r = (sfUint8)(col.r * shade);
            col.g = (sfUint8)(col.g * shade);
            col.b = (sfUint8)(col.b * shade);

            sfImage_setPixel(ctx->buffer, x, y, col);
        }
    }
}
