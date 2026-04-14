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
    #define PLAYER_START_X (float)2.5
    #define PLAYER_START_Y (float)2.5
    #define MAP_WIDTH 10
    #define MAP_HEIGHT 10
    #define SCREEN_WIDTH 800
    #define SCREEN_HEIGHT 600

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

void display(sfRenderWindow *window, game_t *game);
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
