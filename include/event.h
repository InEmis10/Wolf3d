/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** event.h
*/

#ifndef G_ING_210_BDX_2_1_WOLF3D_1_EVENT_H
    #define G_ING_210_BDX_2_1_WOLF3D_1_EVENT_H

typedef struct game_s game_t;
typedef void (*event_handler_t)(game_t *game, sfEvent *event);
typedef void (*key_handler_t)(game_t *game);


//Event def
void pause_game(game_t *game);
void handle_light(game_t *game);
void close_window(game_t *game, sfEvent *event);

#endif //G_ING_210_BDX_2_1_WOLF3D_1_EVENT_H
