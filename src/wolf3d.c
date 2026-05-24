/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** wolf3d
*/

#include "include.h"
#include "game.h"
#include "score.h"
#include <SFML/Graphics/RenderWindow.h>

static void fix_res(game_t *game)
{
    sfVideoMode mode = {SCREEN_WIDTH, SCREEN_HEIGHT, 32};
    sfRenderWindow *window = NULL;
    int type = sfClose;

    if (game->settings->fullscreen == true) {
        mode = sfVideoMode_getDesktopMode();
        type = sfFullscreen;
    }
    sfRenderWindow_destroy(game->window);
    window = sfRenderWindow_create(mode, "Wolf3d", type, NULL);
    game->settings->game_resolution.x = mode.width;
    game->settings->game_resolution.y = mode.height;
    game->window = window;
    fix_pos(game);
}

static void save_all(game_t *game)
{
    if (game->game_score && game->scoreboard) {
        scoreboard_insert(game->scoreboard, game->game_score);
        scoreboard_save(game->scoreboard);
    }
    save_settings(game);
    save_player(game);
}

int wolf3d(const int argc, const char **argv)
{
    sfVideoMode mode = {SCREEN_WIDTH, SCREEN_HEIGHT, 32};
    sfRenderWindow *window = sfRenderWindow_create(mode, "Wolf3d",
        sfClose, NULL);
    game_t *game = init_game(argv, window);

    (void)argc;
    fix_res(game);
    if (!game || !game->player || !game->map || !game->settings || !window) {
        free_game(game);
        return EXIT_ERROR;
    }
    play_music(game->background_music);
    game_loop(game);
    stop_music(game->background_music);
    save_all(game);
    free_game(game);
    return EXIT_SUCCESS;
}
