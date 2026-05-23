/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** display_ammo
*/

#include <SFML/Graphics.h>
#include <stdio.h>
#include "game.h"
#include "render.h"
#include "object/player.h"

static sfVector2f compute_scale(sfVector2u *ts, float icon_w, float icon_h)
{
    sfVector2f scale;

    scale.x = icon_w / (float)ts->x;
    scale.y = icon_h / (float)ts->y;
    return scale;
}

static sfVector2f compute_position(float base_x, float base_y, float icon_w,
    int i)
{
    sfVector2f pos;

    pos.x = base_x + i * (icon_w + 4.0f);
    pos.y = base_y;
    return pos;
}

static float compute_icon_width(sfVector2u *ts, float icon_h)
{
    if (ts->x > 0)
        return ((float)ts->x / (float)ts->y) * icon_h;
    return icon_h;
}

static void draw_sprites_ammo(sfSprite *sp, sfVector2u *ts, game_t *game,
    int mag)
{
    float icon_h = 24.0f;
    float icon_w = compute_icon_width(ts, icon_h);
    float base_y = game->settings->game_resolution.y - 72.0f;
    float base_x = 16.0f;
    int i = 0;

    while (i < mag) {
        sfSprite_setScale(sp, compute_scale(ts, icon_w, icon_h));
        sfSprite_setPosition(sp, compute_position(base_x, base_y, icon_w, i));
        sfRenderWindow_drawSprite(game->window, sp, NULL);
        i++;
    }
}

static sfSprite *setup_bullet_sprite(sfTexture *tex, sfVector2u *ts)
{
    sfSprite *sp;

    sp = sfSprite_create();
    if (!sp)
        return NULL;
    sfSprite_setTexture(sp, tex, sfTrue);
    *ts = sfTexture_getSize(tex);
    return sp;
}

void draw_bullet_icons(game_t *game, int mag)
{
    sfTexture *tex = sfTexture_createFromFile(
        "assets/sprite/munition.png", NULL);
    sfVector2u ts;
    sfSprite *sp;

    if (!tex)
        return;
    sp = setup_bullet_sprite(tex, &ts);
    if (sp) {
        draw_sprites_ammo(sp, &ts, game, mag);
        sfSprite_destroy(sp);
    }
    sfTexture_destroy(tex);
}

void draw_total_ammo(game_t *game, int ammo)
{
    sfText *text;
    char buf[32];
    static const sfColor gray = {180, 180, 180, 255};

    if (!game->font || !game->font->compacta)
        return;
    snprintf(buf, sizeof(buf), "AMMO  %d", ammo);
    text = sfText_create();
    sfText_setFont(text, game->font->compacta);
    sfText_setString(text, buf);
    sfText_setCharacterSize(text, 20);
    sfText_setPosition(text, (sfVector2f){16.0f,
            game->settings->game_resolution.y - 100.0f});
    sfText_setColor(text, gray);
    sfRenderWindow_drawText(game->window, text, NULL);
    sfText_destroy(text);
}
