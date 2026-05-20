/*
** EPITECH PROJECT, 2026
** G-ING-210-BDX-2-1-wolf3d-1
** File description:
** play_music
*/

#include "game.h"

void play_music(sfMusic *music)
{
    if (music)
        sfMusic_play(music);
}

void stop_music(sfMusic *music)
{
    if (music)
        sfMusic_stop(music);
}
