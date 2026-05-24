/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** score_draw - shared drawing helpers
*/

#ifndef SCORE_DRAW_H_
    #define SCORE_DRAW_H_

    #include <SFML/Graphics.h>
    #include "game.h"
    #include "score.h"

sfFont *get_score_font(game_t *game);
sfText *make_score_text(game_t *game, unsigned int size, sfColor *color);
float score_right_x(game_t *game, sfText *t);
void score_place_and_draw(game_t *game, sfText *t, float y);
void draw_scoreboard(game_t *game);
void draw_live_score(game_t *game);

#endif /* !SCORE_DRAW_H_ */
