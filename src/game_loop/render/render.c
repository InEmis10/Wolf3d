/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** render_context  (multi-texture wall support)
*/

#include <SFML/Graphics.h>
#include "game.h"
#include "render.h"
#include "wall_textures.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "sprite.h"

static void clear_buffer(sfImage *buffer)
{
    const sfVector2u size = sfImage_getSize(buffer);
    sfUint8 *pixels = (sfUint8 *) sfImage_getPixelsPtr(buffer);

    memset(pixels, 0, size.x * size.y * 4);
}

static void init_render_assets(render_ctx_t *ctx, game_t *game)
{
    ctx->wall_textures = init_wall_textures();
    if (!ctx->wall_textures)
        printf("[render] Warning: wall texture registry init failed\n");
    ctx->buffer = sfImage_create(game->settings->game_resolution.x,
        game->settings->game_resolution.y);
    ctx->floor_tex = sfImage_createFromFile("assets/sprite/colorstone.png");
    ctx->ceil_tex = sfImage_createFromFile("assets/sprite/wood.png");
    ctx->tex = sfTexture_create(game->settings->game_resolution.x,
        game->settings->game_resolution.y);
    ctx->sprite = sfSprite_create();
    sfSprite_setTexture(ctx->sprite, ctx->tex, sfTrue);
    clear_buffer(ctx->buffer);
}

static int init_zbuffer(render_ctx_t *ctx, game_t *game)
{
    int x;

    ctx->z_buffer = malloc(sizeof(double) * game->settings->game_resolution.x);
    if (!ctx->z_buffer) {
        printf("[render] Failed to allocate z_buffer\n");
        return 0;
    }
    x = 0;
    while (x < game->settings->game_resolution.x) {
        ctx->z_buffer[x] = 0.0;
        x++;
    }
    return 1;
}

void init_render_ctx(render_ctx_t *ctx, game_t *game)
{
    init_render_assets(ctx, game);
    init_zbuffer(ctx, game);
}

void cleanup_render_ctx(render_ctx_t *ctx)
{
    free_wall_textures(ctx->wall_textures);
    ctx->wall_textures = NULL;
    sfImage_destroy(ctx->floor_tex);
    sfImage_destroy(ctx->ceil_tex);
    sfImage_destroy(ctx->buffer);
    sfTexture_destroy(ctx->tex);
    sfSprite_destroy(ctx->sprite);
    sfSprite_destroy(ctx->gun->sprite);
    sfSprite_destroy(ctx->knife->sprite);
    free(ctx->z_buffer);
    ctx->z_buffer = NULL;
}

void render_to_window(sfRenderWindow *window, render_ctx_t *ctx)
{
    sfTexture_updateFromImage(ctx->tex, ctx->buffer, 0, 0);
    sfRenderWindow_drawSprite(window, ctx->sprite, NULL);
}

static void render_columns(render_ctx_t *ctx, game_t *game,
    player_pos_t *pos)
{
    column_params_t params;
    int x = 0;
    float camera_sneak = 0;

    while (x < game->settings->game_resolution.x) {
        params.ctx = ctx;
        params.game = game;
        params.x = x;
        params.pos = pos;
        camera_sneak = game->player->sneak + game->player->head_move_effect;
        params.sneak = camera_sneak;
        process_column(&params,
            game->player->light,
            camera_sneak, game);
        x++;
    }
}

void draw_game(game_t *game)
{
    render_ctx_t *ctx = game->render_ctx;
    player_pos_t pos;
    int x;

    x = 0;
    while (x < game->settings->game_resolution.x) {
        ctx->z_buffer[x] = 0.0;
        x++;
    }
    init_player_pos(&pos, game);
    draw_floor_and_ceiling(ctx, game);
    render_columns(ctx, game, &pos);
    draw_sprites(ctx, game, &pos);
    display_mini_map(game);
    render_to_window(game->window, ctx);
    display_weapon(game);
}
