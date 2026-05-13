/*
** EPITECH PROJECT, 2026
** wolf3d-1
** File description:
** animate_shoot
*/

#include "game.h"


void move_rect(sfIntRect *rect, int offset, int max_value)
{
    rect->left += offset;
    if (rect->left >= max_value)
        rect->left = 0;
}

void animate_shoot(game_t *game)
{
    sfIntRect rect = sfSprite_getTextureRect(game->render_ctx->weapon_sprite);

    move_rect(&rect, rect.width, 70000);
}
