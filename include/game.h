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
    #define PLAYER_START_X 2.5
    #define PLAYER_START_Y 2.5
    #define MAP_WIDTH 20
    #define MAP_HEIGHT 20
    #define SCREEN_WIDTH 800
    #define SCREEN_HEIGHT 600
    #define PLAYER_STEP 0.1
    #define BORDER_SIZE 1
    #define FOV 0.90
    #define CAMERA_ROT_SPEED 0.05
    #define MAX_RENDER_DISTANCE 10.0

typedef struct player_s {
    float x;
    float y;
    float dirX;
    float dirY;
    float planeX;
    float planeY;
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

bool is_wall(float x, float y, int **map);

#endif /* !GAME_H_ */
