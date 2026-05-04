/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** render_context
*/

#include <SFML/Graphics.h>
#include "game.h"
#include "render.h"

static void clear_buffer(sfImage *buffer)
{
    sfColor clear;
    int i;
    int j;

    clear = (sfColor){0, 0, 0, 0};
    i = 0;
    while (i < SCREEN_WIDTH) {
        j = 0;
        while (j < SCREEN_HEIGHT) {
            sfImage_setPixel(buffer, i, j, clear);
            j++;
        }
        i++;
    }
}

void init_render_ctx(render_ctx_t *ctx)
{
    ctx->buffer = sfImage_create(SCREEN_WIDTH, SCREEN_HEIGHT);
    ctx->wall_tex = sfImage_createFromFile("assets/greystone.png");
    ctx->floor_tex = sfImage_createFromFile("assets/colorstone.png");
    ctx->ceil_tex = sfImage_createFromFile("assets/wood.png");
    ctx->tex_w = sfImage_getSize(ctx->wall_tex).x;
    ctx->tex_h = sfImage_getSize(ctx->wall_tex).y;
    clear_buffer(ctx->buffer);
    for (int x = 0; x < SCREEN_WIDTH; x++)
        ctx->z_buffer[x] = 0.0;
}

void cleanup_render_ctx(render_ctx_t *ctx)
{
    sfImage_destroy(ctx->wall_tex);
    sfImage_destroy(ctx->floor_tex);
    sfImage_destroy(ctx->ceil_tex);
    sfImage_destroy(ctx->buffer);
}

void render_to_window(sfRenderWindow *window, render_ctx_t *ctx)
{
    sfTexture *tex;
    sfSprite *sprite;

    tex = sfTexture_create(SCREEN_WIDTH, SCREEN_HEIGHT);
    sprite = sfSprite_create();
    sfTexture_updateFromImage(tex, ctx->buffer, 0, 0);
    sfSprite_setTexture(sprite, tex, sfTrue);
    sfRenderWindow_drawSprite(window, sprite, NULL);
    sfTexture_destroy(tex);
    sfSprite_destroy(sprite);
}

void draw_walls(sfRenderWindow *window, game_t *game)
{
    render_ctx_t ctx;
    player_pos_t pos;
    int x;

    init_player_pos(&pos, game);
    init_render_ctx(&ctx);
    draw_floor_and_ceiling(&ctx, game);
    x = 0;
    while (x < SCREEN_WIDTH) {
        process_column((column_params_t){&ctx, game, x, &pos,
            game->player->sneak}, game->player->light, game->player->sneak);
        x++;
    }
    draw_sprites(&ctx, game, &pos);
    render_to_window(window, &ctx);
    cleanup_render_ctx(&ctx);
}
