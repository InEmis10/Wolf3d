/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** display_scoreboard
*/

#include <stdio.h>
#include "score_draw.h"

static float get_sb_col_x(game_t *game)
{
    sfColor none = {0, 0, 0, 0};
    sfText *tmp;
    float col_x;

    tmp = make_score_text(game, SB_FONT_SM, &none);
    if (!tmp)
        return SB_MARGIN;
    sfText_setString(tmp, "#5  88888 pts  88K  8888s");
    col_x = score_right_x(game, tmp);
    sfText_destroy(tmp);
    return col_x;
}

static void draw_sb_header(game_t *game, float col_x)
{
    sfColor white = {255, 255, 255, 200};
    sfText *t;

    t = make_score_text(game, SB_FONT_SM, &white);
    if (!t)
        return;
    sfText_setString(t, "-- TOP 5 --");
    sfText_setPosition(t, (sfVector2f){col_x, SB_TOP_Y});
    sfRenderWindow_drawText(game->window, t, NULL);
    sfText_destroy(t);
}

static void draw_sb_entry(game_t *game, int i, score_entry_t *e, float col_x)
{
    sfColor gold = {255, 210, 50, 255};
    sfColor silver = {200, 200, 200, 200};
    sfColor color = (i == 0) ? gold : silver;
    float y = SB_TOP_Y + SB_LINE_H + i * SB_LINE_H;
    char buf[64];
    sfText *t;

    snprintf(buf, sizeof(buf), "#%d  %d pts  %dK  %ds",
        i + 1, e->score, e->kills, e->survival_seconds);
    t = make_score_text(game, SB_FONT_SM, &color);
    if (!t)
        return;
    sfText_setString(t, buf);
    sfText_setPosition(t, (sfVector2f){col_x, y});
    sfRenderWindow_drawText(game->window, t, NULL);
    sfText_destroy(t);
}

void draw_scoreboard(game_t *game)
{
    float col_x;
    int i;

    if (!game->scoreboard)
        return;
    col_x = get_sb_col_x(game);
    draw_sb_header(game, col_x);
    for (i = 0; i < SCOREBOARD_SIZE; i++) {
        if (!game->scoreboard->entries[i].valid)
            break;
        draw_sb_entry(game, i, &game->scoreboard->entries[i], col_x);
    }
}

void display_score_hud(game_t *game)
{
    if (!game || !game->running)
        return;
    draw_live_score(game);
    draw_scoreboard(game);
}
