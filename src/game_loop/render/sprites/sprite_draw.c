/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** sprite_draw
*/

#include <SFML/Graphics.h>
#include "game.h"
#include "render.h"
#include "sprite.h"

static void draw_sprite_pixel(pixel_draw_t *params, game_t *game)
{
    int tex[3];
    int dval;
    sfColor c;
    sfColor *cptr;

    dval = params->y * 256 - game->settings->game_resolution.y *
        128 + params->d->p->height * 128;
    dval += params->sneak * 256.0f;
    tex[0] = dval;
    if (!compute_tex(&(tex_compute_t){tex, params->d->p, params->size,
                params->d->stripe}))
        return;
    c = sfImage_getPixel(params->d->sp.texture, tex[1], tex[2]);
    if (c.a <= 0)
        return;
    cptr = apply_shading(&c, 0, params->d->p->transform_y,
        params->d->game->player->light);
    sfImage_setPixel(params->d->ctx->buffer, params->d->stripe, params->y,
        *cptr);
}

static void draw_column(sprite_draw_params_t *d, float sneak, game_t *game)
{
    int y;
    sfVector2u size;

    if (!is_valid_sprite(&d->sp, d->p))
        return;
    y = d->p->start_y;
    size = sfImage_getSize(d->sp.texture);
    while (y < d->p->end_y) {
        draw_sprite_pixel(&(pixel_draw_t){d, y, size, sneak}, game);
        y++;
    }
}

int can_draw_sprite(render_ctx_t *ctx, sprite_proj_t *p, int x, game_t *game)
{
    if (p->transform_y <= 0 || x <= 0 ||
        x >= game->settings->game_resolution.x)
        return 0;
    if (ctx->z_buffer[x] != 0.0 && p->transform_y >= ctx->z_buffer[x])
        return 0;
    return 1;
}

void draw_sprite(sprite_render_t *params, game_t *game)
{
    int x;
    sprite_draw_params_t d;

    x = params->p->start_x;
    d.ctx = params->ctx;
    d.sp = params->sp;
    d.p = params->p;
    d.game = params->game;
    while (x < params->p->end_x) {
        if (!can_draw_sprite(params->ctx, params->p, x, game)) {
            x++;
            continue;
        }
        d.stripe = x;
        draw_column(&d, params->sneak, game);
        x++;
    }
}
