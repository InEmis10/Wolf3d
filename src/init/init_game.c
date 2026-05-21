/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** init_game
*/

#include "game.h"
#include "enemy.h"
#include <SFML/Graphics.h>
#include <stdlib.h>
#include "include.h"
#include "render.h"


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
    init_render_ctx(game->render_ctx);
    game->render_ctx->gun = malloc(sizeof(*game->render_ctx->gun));
    if (!game->render_ctx->gun)
        return NULL;
    game->render_ctx->knife = malloc(sizeof(*game->render_ctx->knife));
    if (!game->render_ctx->knife)
        return NULL;
    init_weapons(game);
    load_gui_asset(game);
    game->font = init_game_font();
    if (init_gui(game) == EXIT_ERROR)
        free_game(game);
    if (init_musics(game) == EXIT_ERROR)
        free_game(game);
    return game;
}

static int init_sprites(game_t *game)
{
    game->num_sprites = 1;
    game->sprites = malloc(sizeof(sprite_t) * game->num_sprites);
    if (!game->sprites)
        return EXIT_ERROR;
    game->sprites[0] = (sprite_t){
        .x = 5.5f, .y = 5.5f,
        .texture = sfImage_createFromFile("assets/sprite/Officer1.png"),
        .uDiv = 1, .vDiv = 1, .vMove = 0, .vMoveScreen = 0,
        .state = ENEMY_IDLE,
        .shoot_cooldown = 0.0f,
        .health = 100.0f,
        .max_health = 100.0f,
    };
    return EXIT_SUCCESS;
}

static int init_shoot(game_t *game)
{
    game->shoot = malloc(sizeof(shoot_t));
    if (!game->shoot)
        return EXIT_ERROR;
    game->shoot->cooldown = 2;
    game->shoot->hit_flash = 0;
    return EXIT_SUCCESS;
}

game_t *init_game(void)
{
    game_t *game = malloc(sizeof(game_t));

    if (!game)
        return NULL;
    game->clock = sfClock_create();
    game->settings = init_settings();
    game->running = false;
    game->map = init_map();
    game->player = init_player();
    game->dt = 0.0f;
    game->earthquake = false;
    game->shake = sfClock_create();
    if (init_sprites(game) == EXIT_ERROR || init_shoot(game) == EXIT_ERROR)
        return NULL;
    init_enemy_nav();
    return init_game_2(game);
}
