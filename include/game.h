/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** game
*/

#include <SFML/Graphics/RenderWindow.h>

#ifndef GAME_H_
    #define GAME_H_

void event(sfRenderWindow *window);
void display(sfRenderWindow *window);

typedef struct player_s {
    float x;
    float y;
    float angle;
} player_t;

void game_loop(sfRenderWindow *window, player_t *player);
player_t *init_player(void);
void free_game(player_t *player, sfRenderWindow *window);
void free_player(player_t *player);

#endif /* !GAME_H_ */
