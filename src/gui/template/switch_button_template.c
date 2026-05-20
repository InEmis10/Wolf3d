/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** template switch init
*/
#include <stdbool.h>
#include <stdlib.h>

#include "game.h"
#include "gui.h"
#include "widgets/switch.h"

static void on_toggle(game_t *game, switch_t *sw)
{
    if (!game || !sw)
        return;
}

static void on_enter(game_t *game, switch_t *sw)
{
    if (!game || !sw)
        return;
}

static void on_leave(game_t *game, switch_t *sw)
{
    if (!game || !sw)
        return;
}

static void init_background(switch_background_t *bg)
{
    bg->pscale = (sfVector2f){0.5f, 0.5f};
    bg->poffset = (sfVector2f){0.f, 0.f};
    bg->sscale = (sfVector2f){0.2f, 0.1f};
    bg->soffset = (sfVector2f){0.f, 0.f};
    bg->color = (sfColor){100, 100, 100, 255};
    bg->radius = 20.f;
    bg->quality = 8;
    bg->on_toggle = on_toggle;
    bg->on_enter = on_enter;
    bg->on_leave = on_leave;
    bg->rrect = new_rounded_rect_sw(bg);
}

static void init_circle(switch_circle_t *circle)
{
    circle->pscale = (sfVector2f){0.25f, 0.5f};
    circle->poffset = (sfVector2f){0.f, 0.f};
    circle->sscale = (sfVector2f){0.1f, 0.1f};
    circle->soffset = (sfVector2f){0.f, 0.f};
    circle->color = sfWhite;
    circle->shape = sfCircleShape_create();
    sfCircleShape_setFillColor(circle->shape, circle->color);
}

void template_switch_init(game_t *game, frame_t *frame)
{
    switch_t *sw = &frame->switches[0];

    if (!game || !sw)
        return;
    sw->visible = true;
    sw->state = false;
    sw->hovered = false;
    sw->nav_hovered = false;
    sw->window = game->window;
    sw->background = malloc(sizeof(switch_background_t));
    sw->circle = malloc(sizeof(switch_circle_t));
    if (!sw->background || !sw->circle)
        return;
    init_background(sw->background);
    init_circle(sw->circle);
}