/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** sprite
*/

#ifndef SPRITE_H_
    #define SPRITE_H_

    #include "game.h"
    #include "render.h"

// sprite_compute.c
int compute_tex(tex_compute_t *params);
void compute_proj(sprite_proj_t *p, player_pos_t *pos,
    sprite_t *sp, game_t *game);
void compute_size(sprite_proj_t *p, sprite_t *sp, float sneak, game_t *game);

// sprite_draw.c
int can_draw_sprite(render_ctx_t *ctx, sprite_proj_t *p, int x, game_t *game);
void draw_sprite(sprite_render_t *params, game_t *game);

// sprite_manager.c
void draw_sprites(render_ctx_t *ctx, game_t *game, player_pos_t *pos);

// animate
void shoot(game_t *game, sfEvent *event);
void shoot_with_shift(game_t *game);


#endif /* !SPRITE_H_ */
