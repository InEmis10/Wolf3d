/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** set sprint
*/

#include "game.h"
#include "include.h"
#include "object/player.h"

int set_sprint(player_t *player, bool state)
{
    if (!player || !player->stats)
        return EXIT_ERROR;
    player->attributes->sprint_enable = state;
    return EXIT_SUCCESS;
}
