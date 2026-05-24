/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** free_game
*/

#include <stdio.h>

#include "game.h"
#include <SFML/Graphics.h>
#include <SFML/Graphics/RenderWindow.h>
#include <stdlib.h>
#include "gui.h"
#include "render.h"
#include "enemy/enemy_anim.h"
#include "score.h"

static void destroy_images(game_t *game)
{
    int i = 0;

    if (!game || game->num_sprites <= 0 || !game->sprites)
        return;
    while (i < game->num_sprites) {
        if (game->sprites[i].walk_frames)
            free_walk_frames(game->sprites[i].walk_frames);
        if (game->sprites[i].shoot_frames)
            free_shoot_frames(game->sprites[i].shoot_frames);
        if (game->sprites[i].death_frames)
            free_death_frames(game->sprites[i].death_frames);
        i++;
    }
    free(game->sprites);
}

static void free_frame_list(gui_t *gui)
{
    if (!gui)
        return;
    printf("Free frame\n");
    free_frame(gui->frames[GUI_MAIN_MENU]);
    printf("Free gui endend\n");
    free(gui);
    printf("Free gui ended\n");
}

static void free_musics(game_t *game)
{
    if (game){
        if (game->background_music)
            sfMusic_destroy(game->background_music);
        if (game->shoot->gun)
            sfMusic_destroy(game->shoot->gun);
        if (game->shoot->knife)
            sfMusic_destroy(game->shoot->knife);
        if (game->shoot->damage)
            sfMusic_destroy(game->shoot->damage);
        if (game->shoot->reload)
            sfMusic_destroy(game->shoot->reload);
    }
}

static void free_game_2(game_t *game)
{
    if (game) {
        free_gui_texture(game->gui_tex);
        free_game_font(game->font);
        cleanup_render_ctx(game->render_ctx);
        free(game->render_ctx);
        free_musics(game);
        free(game);
    }
}

void free_game(game_t *game)
{
    if (game && game->player)
        free_player(game->player);
    if (game && game->settings)
        free(game->settings);
    if (game && game->map)
        free_map(game->map);
    if (game && game->clock)
        sfClock_destroy(game->clock);
    if (game && game->window)
        sfRenderWindow_destroy(game->window);
    if (game && game->guis)
        free_frame_list(game->guis);
    if (game && game->sprites)
        destroy_images(game);
    if (game && game->game_score)
        free(game->game_score);
    if (game && game->scoreboard)
        scoreboard_free(game->scoreboard);
    free_game_2(game);
}
