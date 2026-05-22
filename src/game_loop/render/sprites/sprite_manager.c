/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** sprite_manager
*/

#include <stdlib.h>
#include "game.h"
#include "render.h"
#include "sprite.h"

static void init_sprites_pos(int *order, double *dist, game_t *game,
    player_pos_t *pos)
{
    int i;
    double dx;
    double dy;

    if (!game || game->num_sprites <= 0 || !game->sprites)
        return;
    i = 0;
    while (i < game->num_sprites) {
        order[i] = i;
        dx = pos->posX - game->sprites[i].x;
        dy = pos->posY - game->sprites[i].y;
        dist[i] = dx * dx + dy * dy;
        i++;
    }
}

static void render_sprites(render_sprites_t *params, game_t *game)
{
    int i;
    sprite_proj_t p;
    sprite_t sp;
    float camera_sneak;

    i = 0;
    while (i < params->game->num_sprites) {
        camera_sneak = params->game->player->sneak +
            params->game->player->head_move_effect;
        sp = params->game->sprites[params->order[i]];
        compute_proj(&p, params->pos, &sp, game);
        compute_size(&p, &sp, camera_sneak, game);
        draw_sprite(&(sprite_render_t){params->ctx, sp, &p, params->game,
                camera_sneak}, game);
        i++;
    }
}

void draw_sprites(render_ctx_t *ctx, game_t *game, player_pos_t *pos)
{
    int n;
    int *order;
    double *dist;

    if (!ctx || !game || !pos || game->num_sprites <= 0 || !game->sprites)
        return;
    n = game->num_sprites;
    order = malloc(sizeof(int) * n);
    dist = malloc(sizeof(double) * n);
    init_sprites_pos(order, dist, game, pos);
    sort_sprites(order, dist, n);
    render_sprites(&(render_sprites_t){ctx, game, pos, order}, game);
    free(order);
    free(dist);
}
