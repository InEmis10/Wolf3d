/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** sprites
*/

#include <SFML/Graphics.h>
#include <stdlib.h>
#include <math.h>
#include "game.h"
#include "render.h"

static void swap_sprites(int *sprite_order, double *sprite_distance, int i, int j)
{
    int temp_order = sprite_order[i];
    double temp_dist = sprite_distance[i];

    sprite_order[i] = sprite_order[j];
    sprite_distance[i] = sprite_distance[j];
    sprite_order[j] = temp_order;
    sprite_distance[j] = temp_dist;
}

void sort_sprites(int *sprite_order, double *sprite_distance, int num_sprites)
{
    int i = 0;
    int j = 0;

    while (i < num_sprites - 1) {
        j = i + 1;
        while (j < num_sprites) {
            if (sprite_distance[i] < sprite_distance[j]) {
                swap_sprites(sprite_order, sprite_distance, i, j);
            }
            j++;
        }
        i++;
    }
}

static void draw_sprite_column(render_ctx_t *ctx, sprite_t sprite,
    int stripe, int sprite_height, int draw_start_y, int draw_end_y,
    int tex_x)
{
    int y = draw_start_y;
    int d = 0;
    sfColor color;

    while (y < draw_end_y) {
        d = y * 256 - SCREEN_HEIGHT * 128 + sprite_height * 128;
        int tex_y = ((d * sfImage_getSize(sprite.texture).y) / sprite_height) / 256;
        color = sfImage_getPixel(sprite.texture, tex_x, tex_y);
        if (color.a > 0) {
            sfImage_setPixel(ctx->buffer, stripe, y, color);
        }
        y++;
    }
}

void draw_sprites(render_ctx_t *ctx, game_t *game, player_pos_t *pos)
{
    int *sprite_order = malloc(sizeof(int) * game->num_sprites);
    double *sprite_distance = malloc(sizeof(double) * game->num_sprites);
    int i = 0;

    while (i < game->num_sprites) {
        sprite_order[i] = i;
        sprite_distance[i] = ((pos->posX - game->sprites[i].x) *
            (pos->posX - game->sprites[i].x) +
            (pos->posY - game->sprites[i].y) *
            (pos->posY - game->sprites[i].y));
        i++;
    }
    sort_sprites(sprite_order, sprite_distance, game->num_sprites);

    i = 0;
    while (i < game->num_sprites) {
        int sprite_index = sprite_order[i];
        sprite_t sprite = game->sprites[sprite_index];
        double sprite_x = sprite.x - pos->posX;
        double sprite_y = sprite.y - pos->posY;

        double inv_det = 1.0 / (pos->planeX * pos->dirY - pos->dirX * pos->planeY);
        double transform_x = inv_det * (pos->dirY * sprite_x - pos->dirX * sprite_y);
        double transform_y = inv_det * (-pos->planeY * sprite_x + pos->planeX * sprite_y);

        int sprite_screen_x = (int)((SCREEN_WIDTH / 2) * (1 + transform_x / transform_y));

        int sprite_height = abs((int)(SCREEN_HEIGHT / transform_y));
        int draw_start_y = -sprite_height / 2 + SCREEN_HEIGHT / 2 + sprite.vMoveScreen;
        int draw_end_y = sprite_height / 2 + SCREEN_HEIGHT / 2 + sprite.vMoveScreen;

        if (draw_start_y < 0) draw_start_y = 0;
        if (draw_end_y >= SCREEN_HEIGHT) draw_end_y = SCREEN_HEIGHT - 1;

        int sprite_width = abs((int)(SCREEN_HEIGHT / transform_y));
        int draw_start_x = -sprite_width / 2 + sprite_screen_x;
        int draw_end_x = sprite_width / 2 + sprite_screen_x;

        if (draw_start_x < 0) draw_start_x = 0;
        if (draw_end_x >= SCREEN_WIDTH) draw_end_x = SCREEN_WIDTH - 1;

        int stripe = draw_start_x;
        while (stripe < draw_end_x) {
            int tex_x = (int)(256 * (stripe - (-sprite_width / 2 + sprite_screen_x)) * sfImage_getSize(sprite.texture).x / sprite_width) / 256;
            if (transform_y > 0 && stripe > 0 && stripe < SCREEN_WIDTH &&
                (ctx->z_buffer[stripe] == 0.0 || transform_y < ctx->z_buffer[stripe])) {
                draw_sprite_column(ctx, sprite, stripe, sprite_height,
                    draw_start_y, draw_end_y, tex_x);
            }
            stripe++;
        }
        i++;
    }
    free(sprite_order);
    free(sprite_distance);
}