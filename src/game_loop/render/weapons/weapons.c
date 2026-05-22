/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** weappons
*/

#include "game.h"
#include "render.h"

static int is_display_valid(game_t *game)
{
    return game && game->render_ctx && game->window
        && game->render_ctx->gun && game->render_ctx->gun->sprite;
}

static sfColor get_dot_color(game_t *game)
{
    if (game->shoot->hit_flash <= 0)
        return sfWhite;
    game->shoot->hit_flash--;
    return sfRed;
}

static sfRectangleShape *create_dot(game_t *game)
{
    sfRectangleShape *dot;
    sfColor color;

    dot = sfRectangleShape_create();
    color = get_dot_color(game);
    sfRectangleShape_setSize(dot, (sfVector2f){5, 5});
    sfRectangleShape_setPosition(dot, (sfVector2f)
        {game->settings->game_resolution.x / 2,
            game->settings->game_resolution.y / 2});
    sfRectangleShape_setFillColor(dot, color);
    sfRectangleShape_setOutlineColor(dot, color);
    return dot;
}

static void draw_weapon_sprite(game_t *game)
{
    render_ctx_t *ctx;

    ctx = game->render_ctx;
    if (game->settings->weapon == 0)
        sfRenderWindow_drawSprite(game->window, ctx->knife->sprite, NULL);
    if (game->settings->weapon == 1)
        sfRenderWindow_drawSprite(game->window, ctx->gun->sprite, NULL);
}

void display_weapon(game_t *game)
{
    sfRectangleShape *dot;

    if (!is_display_valid(game))
        return;
    dot = create_dot(game);
    if (game->running) {
        sfRenderWindow_drawRectangleShape(game->window, dot, NULL);
        draw_weapon_sprite(game);
    }
    sfRectangleShape_destroy(dot);
}
