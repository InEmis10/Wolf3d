/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** events
*/
#include <SFML/Graphics/RenderWindow.h>
#include <SFML/Window/Cursor.h>
#include <math.h>
#include "game.h"
#include "sprite.h"
#include "object/player.h"

#include <stdio.h>
//Key bind def
static const key_handler_t key_handlers[sfKeyCount] = {
    [sfKeyC] = handle_light,
    [sfKeyEscape] = pause_game,
    [sfKeyNum1] = select_weapon_0,
    [sfKeyNum2] = select_weapon_1,
    [sfKeyNumpad1] = select_weapon_0,
    [sfKeyNumpad2] = select_weapon_1,
    [sfKeyRShift] = shoot_with_shift,
    [sfKeyR] = reload_weapon,
};

static const event_handler_t event_handlers[] = {
    [sfEvtMouseWheelScrolled] = switch_weapon,
    [sfEvtKeyPressed] = handle_key_pressed,
    [sfEvtKeyReleased] = NULL,
    [sfEvtMouseButtonPressed] = shoot,
    [sfEvtMouseButtonReleased] = NULL,
    [sfEvtJoystickButtonPressed] = handle_joystick_button_pressed,
    [sfEvtClosed] = close_window,
};

//Button bind def
static const key_handler_t joy_handlers[JOY_MAX] = {
    [X_BUTTON] = handle_light,
};


//Handle key event bind
void handle_key_pressed(game_t *game, sfEvent *event)
{
    key_handler_t key_func = key_handlers[event->key.code];

    if (key_func && game->running)
        key_func(game);
}

//Handle button event bind
void handle_joystick_button_pressed(game_t *game, sfEvent *event)
{
    key_handler_t key_func = joy_handlers[event->joystickButton.button];

    if (key_func)
        key_func(game);
}

void set_volume(game_t *game, sfEvent *event)
{
    if (event) {
        if (event->key.code == sfKeyF2)
            game->settings->volume -= 10;
        if (event->key.code == sfKeyF3)
            game->settings->volume += 10;
    }
    if (game->settings->volume >= 100)
        game->settings->volume = 100;
    if (game->settings->volume <= 0)
        game->settings->volume = 0;
    sfMusic_setVolume(game->background_music, game->settings->volume);
    sfMusic_setVolume(game->shoot->gun, game->settings->volume);
    sfMusic_setVolume(game->shoot->knife, game->settings->volume);
    sfMusic_setVolume(game->shoot->damage, game->settings->volume);
    sfMusic_setVolume(game->shoot->reload, game->settings->volume);
}

void event(game_t *game)
{
    sfEvent event;
    event_handler_t evt_func = NULL;

    while (sfRenderWindow_pollEvent(game->window, &event)) {
        if (event.key.code == sfKeyF11 && event.type == sfEvtKeyPressed)
            set_fullscreen(game);
        if (event.key.code == sfKeyEqual && event.type == sfEvtKeyPressed)
            change_res(game);
        if ((event.key.code == sfKeyF2 ||
                event.key.code == sfKeyF3) && event.type == sfEvtKeyPressed)
            set_volume(game, &event);
        if (event.type == sfEvtClosed)
            close_window(game, NULL);
        evt_func = event_handlers[event.type];
        if (evt_func && game->running) {
            evt_func(game, &event);
            return;
        }
        gui_events_handle(game, &event);
    }
}
