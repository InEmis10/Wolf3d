/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** display_hud
*/

#include <SFML/Graphics.h>
#include <stdio.h>
#include "game.h"
#include "render.h"
#include "object/player.h"
#include "weapon_def.h"
#include "score.h"

static sfColor get_health_color(float hp)
{
    static const sfColor green = {80, 220, 80, 255};
    static const sfColor yellow = {220, 200, 40, 255};
    static const sfColor red = {220, 60, 60, 255};

    if (hp > 60.0f)
        return green;
    if (hp > 30.0f)
        return yellow;
    return red;
}

static sfText *create_health_text(game_t *game, float hp)
{
    sfText *text;
    char buf[32];

    snprintf(buf, sizeof(buf), "HP  %d", (int)hp);
    text = sfText_create();
    sfText_setFont(text, game->font->compacta);
    sfText_setString(text, buf);
    sfText_setCharacterSize(text, 28);
    sfText_setPosition(text, (sfVector2f){16.0f,
            game->settings->game_resolution.y - 40});
    sfText_setColor(text, get_health_color(hp));
    return text;
}

static void draw_health(game_t *game)
{
    sfText *text;
    float hp;

    if (!game->font || !game->font->compacta)
        return;
    hp = game->player->stats ? game->player->stats->health : 0.0f;
    text = create_health_text(game, hp);
    sfRenderWindow_drawText(game->window, text, NULL);
    sfText_destroy(text);
}

static void draw_reload_hint(game_t *game)
{
    sfText *text;
    static const sfColor yellow = {255, 220, 40, 255};
    int res_x = game->settings->game_resolution.x;
    int res_y = game->settings->game_resolution.y;
    sfFloatRect bounds;
    sfVector2f pos;

    if (!game->font || !game->font->compacta)
        return;
    text = sfText_create();
    sfText_setFont(text, game->font->compacta);
    sfText_setString(text, "Press R to reload");
    sfText_setCharacterSize(text, 26);
    sfText_setColor(text, yellow);
    bounds = sfText_getLocalBounds(text);
    pos.x = (res_x - bounds.width) / 2.0f;
    pos.y = res_y - 130.0f;
    sfText_setPosition(text, pos);
    sfRenderWindow_drawText(game->window, text, NULL);
    sfText_destroy(text);
}

static void draw_ammo(game_t *game)
{
    player_stat_t *stats;
    const weapon_def_t *wdef;

    if (!game->player || !game->player->stats)
        return;
    stats = game->player->stats;
    wdef = &get_weapon_defs()[game->settings->weapon];
    if (!wdef->needs_reload)
        return;
    draw_bullet_icons(game, stats->mag);
    draw_total_ammo(game, stats->ammo);
    if (stats->mag <= 0)
        draw_reload_hint(game);
}

void display(game_t *game)
{
    game->player->sneak = 0;
    if (sfKeyboard_isKeyPressed(sfKeyLControl))
        game->player->sneak = 30;
    draw_game(game);
    display_weapon(game);
    draw_health(game);
    draw_ammo(game);
    display_score_hud(game);
}
