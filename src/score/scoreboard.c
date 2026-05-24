/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** scoreboard - save / load top 5
*/

#include "score.h"
#include <stdlib.h>
#include <stdio.h>
#include <sys/stat.h>

scoreboard_t *scoreboard_load(void)
{
    scoreboard_t *sb = calloc(1, sizeof(scoreboard_t));
    FILE *f;

    if (!sb)
        return NULL;
    f = fopen(SCOREBOARD_PATH, "rb");
    if (!f)
        return sb;
    fread(sb, sizeof(scoreboard_t), 1, f);
    fclose(f);
    return sb;
}

void scoreboard_save(scoreboard_t *sb)
{
    FILE *f;

    if (!sb)
        return;
    mkdir("./.save", 0775);
    f = fopen(SCOREBOARD_PATH, "wb");
    if (!f)
        return;
    fwrite(sb, sizeof(scoreboard_t), 1, f);
    fclose(f);
}

void scoreboard_free(scoreboard_t *sb)
{
    free(sb);
}

static score_entry_t make_entry(game_score_t *gs)
{
    score_entry_t e;

    e.score = gs->score;
    e.kills = gs->kills;
    e.survival_seconds = (int)gs->survival_time;
    e.valid = 1;
    return e;
}

static void shift_down(scoreboard_t *sb, int from)
{
    int j = SCOREBOARD_SIZE - 1;

    while (j > from) {
        sb->entries[j] = sb->entries[j - 1];
        j--;
    }
}

void scoreboard_insert(scoreboard_t *sb, game_score_t *gs)
{
    score_entry_t candidate;
    int i;

    if (!sb || !gs)
        return;
    candidate = make_entry(gs);
    for (i = 0; i < SCOREBOARD_SIZE; i++) {
        if (!sb->entries[i].valid
            || candidate.score > sb->entries[i].score) {
            shift_down(sb, i);
            sb->entries[i] = candidate;
            return;
        }
    }
}
