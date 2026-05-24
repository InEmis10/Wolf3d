/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** display_live_score - live score HUD (score, kills, time)
*/

#include <stdio.h>
#include "score_draw.h"

sfFont *get_score_font(game_t *game)
{
    if (!game->font)
        return NULL;
    return game->font->compacta;
}

sfText *make_score_text(game_t *game, unsigned int size, sfColor *color)
{
    sfText *t = sfText_create();

    if (!t || !get_score_font(game))
        return NULL;
    sfText_setFont(t, get_score_font(game));
    sfText_setCharacterSize(t, size);
    sfText_setColor(t, *color);
    return t;
}

float score_right_x(game_t *game, sfText *t)
{
    sfFloatRect b = sfText_getLocalBounds(t);
    int res_x = game->settings->game_resolution.x;

    return res_x - b.width - SB_MARGIN;
}

void score_place_and_draw(game_t *game, sfText *t, float y)
{
    sfText_setPosition(t, (sfVector2f){score_right_x(game, t), y});
    sfRenderWindow_drawText(game->window, t, NULL);
    sfText_destroy(t);
}

static void draw_score_line(game_t *game)
{
    sfColor gold = {255, 210, 50, 255};
    char buf[32];
    sfText *t;

    snprintf(buf, sizeof(buf), "SCORE  %d", game->game_score->score);
    t = make_score_text(game, SB_FONT_BIG, &gold);
    if (!t)
        return;
    sfText_setString(t, buf);
    score_place_and_draw(game, t, 8.0f);
}

static void draw_kills_line(game_t *game)
{
    sfColor gray = {180, 180, 180, 220};
    char buf[32];
    sfText *t;

    snprintf(buf, sizeof(buf), "KILLS  %d", game->game_score->kills);
    t = make_score_text(game, SB_FONT_MED, &gray);
    if (!t)
        return;
    sfText_setString(t, buf);
    score_place_and_draw(game, t, 34.0f);
}

static void draw_time_line(game_t *game)
{
    sfColor gray = {180, 180, 180, 220};
    int total_s = (int)game->game_score->survival_time;
    char buf[32];
    sfText *t;

    snprintf(buf, sizeof(buf), "TIME  %02d:%02d", total_s / 60, total_s % 60);
    t = make_score_text(game, SB_FONT_MED, &gray);
    if (!t)
        return;
    sfText_setString(t, buf);
    score_place_and_draw(game, t, 56.0f);
}

void draw_live_score(game_t *game)
{
    if (!game->game_score)
        return;
    draw_score_line(game);
    draw_kills_line(game);
    draw_time_line(game);
}
