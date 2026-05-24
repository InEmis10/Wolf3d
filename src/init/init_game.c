/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** init_game
*/

#include "game.h"
#include "enemy/enemy.h"
#include <SFML/Graphics.h>
#include <stdlib.h>
#include "include.h"
#include "render.h"
#include "score.h"

static int init_musics(game_t *game)
{
    sfMusic *music = sfMusic_createFromFile(
        "assets/audio/music/background.ogg");

    if (!music)
        return EXIT_FAILURE;
    sfMusic_setLoop(music, sfTrue);
    game->background_music = music;
    return EXIT_SUCCESS;
}

static game_t *init_game_2(game_t *game)
{
    game->render_ctx = malloc(sizeof(render_ctx_t));
    if (!game->render_ctx)
        return NULL;
    init_render_ctx(game->render_ctx, game);
    game->render_ctx->gun = malloc(sizeof(weapon_t));
    if (!game->render_ctx->gun)
        return NULL;
    game->render_ctx->knife = malloc(sizeof(weapon_t));
    if (!game->render_ctx->knife)
        return NULL;
    init_weapons(game);
    load_gui_asset(game);
    game->font = init_game_font();
    if (init_gui(game) == EXIT_ERROR)
        free_game(game);
    if (init_musics(game) == EXIT_ERROR)
        free_game(game);
    set_volume(game, NULL);
    return game;
}

static int init_shoot(game_t *game)
{
    sfClock *clock = sfClock_create();

    game->shoot = malloc(sizeof(shoot_t));
    if (!game->shoot)
        return EXIT_ERROR;
    game->shoot->cooldown = 2;
    game->shoot->dt = 0;
    game->shoot->clock = clock;
    game->shoot->hit_flash = 0;
    game->shoot->gun = sfMusic_createFromFile("assets/audio/fx/gunshot.ogg");
    game->shoot->reload = sfMusic_createFromFile("assets/audio/fx/reload.ogg");
    game->shoot->knife = sfMusic_createFromFile("assets/audio/fx/knife.ogg");
    game->shoot->damage =
        sfMusic_createFromFile("assets/audio/fx/enemy_shoot.ogg");
    return EXIT_SUCCESS;
}

game_t *init_game(const char **argv, sfRenderWindow *window)
{
    game_t *game = malloc(sizeof(game_t));

    if (!game)
        return NULL;
    game->clock = sfClock_create();
    game->settings = init_settings();
    game->running = false;
    game->argv = argv;
    game->map = init_map(game);
    game->player = init_player(game->map);
    game->dt = 0.0f;
    game->earthquake = false;
    game->window = window;
    game->shake = sfClock_create();
    if (init_sprites(game) == EXIT_ERROR || init_shoot(game) == EXIT_ERROR)
        return NULL;
    init_enemy_nav(game);
    game->game_score = calloc(1, sizeof(game_score_t));
    game->scoreboard = scoreboard_load();
    return init_game_2(game);
}
