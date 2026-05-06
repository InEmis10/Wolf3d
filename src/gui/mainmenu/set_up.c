/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** set up main menu
*/
#include <math.h>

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
}

static int render_background(game_t *game)
{
    rotate_menu_camera(game);
    draw_walls(game);
    return EXIT_SUCCESS;
}

static void init_object(game_t *game, frame_t *main_menu)
{
    play_button_init(game, main_menu);
}

frame_t *create_render_main_menu(game_t *game)
{
    frame_t *main_menu = create_frame(BUTTON_COUNT, TEXT_COUNT, SPRITE_COUNT);

    if (!main_menu)
        return NULL;
    main_menu->parent = game;
    init_object(game, main_menu);
    return main_menu;
}

int render_main_menu(game_t *game)
{
    frame_t *main_menu = NULL;

    game->player->lock_camera = 1;
    game->player->lock_move = 1;
    if (!game || !game->guis || !game->guis->frames[GUI_MAIN_MENU])
        return EXIT_ERROR;
    render_background(game);
    game->running = false;
    main_menu = game->guis->frames[GUI_MAIN_MENU];
    for (int i = 0; i < main_menu->button_count; i++) {
        sfRenderWindow_drawRectangleShape(game->window,
            main_menu->buttons[i].rect, NULL);
    }
    for (int i = 0; i < main_menu->text_count; i++) {
        sfRenderWindow_drawText(game->window,
            main_menu->texts[i], NULL);
    }
    for (int i = 0; i < main_menu->sprite_count; i++) {
        sfRenderWindow_drawSprite(game->window,
            main_menu->sprites[i], NULL);
    }
    return EXIT_SUCCESS;
}
