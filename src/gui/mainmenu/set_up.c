/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** set up main menu
*/
#include <math.h>
#include <stdio.h>

#include "game.h"
#include "include.h"
#include "render.h"
#include "gui/main_menu.h"

static void rotate_menu_camera(const game_t *game)
{
    float angle = MENU_ROT_SPEED * game->dt;
    float cos_a = cosf(angle);
    float sin_a = sinf(angle);
    float old_dir_x = game->player->dirX;
    float old_plane_x = game->player->planeX;

    game->player->dirX = old_dir_x * cos_a - game->player->dirY * sin_a;
    game->player->dirY = old_dir_x * sin_a + game->player->dirY * cos_a;
    game->player->planeX = old_plane_x * cos_a - game->player->planeY * sin_a;
    game->player->planeY = old_plane_x * sin_a + game->player->planeY * cos_a;
    game->player->camDirX = game->player->dirX;
    game->player->camDirY = game->player->dirY;
    game->player->camPlaneX = game->player->planeX;
    game->player->camPlaneY = game->player->planeY;
}

static int render_background(game_t *game)
{
    rotate_menu_camera(game);
    draw_game(game);
    return EXIT_SUCCESS;
}

static void init_object(game_t *game, frame_t *main_menu)
{
    play_button_init(game, main_menu);
    settings_button_init(game, main_menu);
    left_button_init(game, main_menu);
}

frame_t *create_render_main_menu(game_t *game)
{
    frame_t *main_menu = create_frame(game, BUTTON_COUNT, TEXT_COUNT,
        SPRITE_COUNT);

    if (!main_menu)
        return NULL;
    main_menu->color = sfTransparent;
    main_menu->size = (sfVector2f)
    {game->settings->game_resolution.x, game->settings->game_resolution.y};
    main_menu->pos = (sfVector2f) {0, 0};
    main_menu->rect = sfRectangleShape_create();
    init_object(game, main_menu);
    return main_menu;
}

int render_main_menu(game_t *game)
{
    frame_t *main_menu = NULL;

    if (!game || !game->guis || !game->guis->frames[GUI_MAIN_MENU])
        return EXIT_ERROR;
    render_background(game);
    game->running = false;
    main_menu = game->guis->frames[GUI_MAIN_MENU];
    main_menu->size = (sfVector2f)
    {game->settings->game_resolution.x, game->settings->game_resolution.y};
    frame_update(game, main_menu);
    return EXIT_SUCCESS;
}
