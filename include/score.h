/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** score
*/

#ifndef SCORE_H_
    #define SCORE_H_

    #define SCORE_KILL_PTS 100
    #define SCORE_TIME_PTS 10
    #define SCOREBOARD_SIZE 5
    #define SCOREBOARD_PATH "./.save/scoreboard.wlf"
    #define SB_TOP_Y 90.0f
    #define SB_LINE_H 20.0f
    #define SB_FONT_BIG 22
    #define SB_FONT_MED 18
    #define SB_FONT_SM 16
    #define SB_MARGIN 8.0f

typedef struct score_entry_s {
    int score;
    int kills;
    int survival_seconds;
    char valid;
} score_entry_t;

typedef struct scoreboard_s {
    score_entry_t entries[SCOREBOARD_SIZE];
} scoreboard_t;

typedef struct game_score_s {
    int kills;
    float survival_time;
    int score;
} game_score_t;

typedef struct game_s game_t;

void score_add_kill(game_t *game);
void score_update_time(game_t *game, float dt);
int score_compute(game_score_t *gs);
scoreboard_t *scoreboard_load(void);
void scoreboard_save(scoreboard_t *sb);
void scoreboard_insert(scoreboard_t *sb, game_score_t *gs);
void scoreboard_free(scoreboard_t *sb);
void display_score_hud(game_t *game);

#endif /* !SCORE_H_ */
