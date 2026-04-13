/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** game
*/

#include <SFML/Graphics/RenderWindow.h>
#include <SFML/System/Clock.h>
#include <stdbool.h>

#ifndef GAME_H_
    #define GAME_H_
    #define PLAYER_START_X 1
    #define PLAYER_START_Y 1
    #define MAP_ROWS (size_t)10
    #define MAP_COLS (size_t)10

void display(sfRenderWindow *window);

typedef struct player_s {
    float x;
    float y;
    float angle;
} player_t;

typedef struct game_s {
    player_t *player;
    int **map;
    sfClock *clock;
} game_t;

void event(sfRenderWindow *window, game_t *game);
void game_loop(sfRenderWindow *window, game_t *game);
player_t *init_player(void);
int **init_map(void);
game_t *init_game(void);
void free_game(sfRenderWindow *window, game_t *game);
void free_player(player_t *player);
void free_map(int **map);

bool is_wall(int x, int y, int **map);

#endif /* !GAME_H_ */
