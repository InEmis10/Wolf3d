/*
** EPITECH PROJECT, 2026
** BS_Wolf3d
** File description:
** button event handler
*/
#include <math.h>

#include "gui.h"
#include "widgets/button.h"
#include "widgets/rounded_rect.h"

sfConvexShape *new_rounded_rect(const sfVector2f pos, const sfVector2f size,
    const float radius, const int quality)
{
    sfConvexShape *shape = sfConvexShape_create();
    const float cx[4] = {pos.x + radius, pos.x + size.x - radius,
        pos.x + size.x - radius, pos.x + radius};
    const float cy[4] = {pos.y + radius, pos.y + radius,
        pos.y + size.y - radius, pos.y + size.y - radius};
    const float starts[4] = {180.f, 270.f, 0.f, 90.f};
    float angle;
    int idx = 0;

    sfConvexShape_setPointCount(shape, quality * 4);
    for (int c = 0; c < 4; c++) {
        for (int i = 0; i < quality; i++) {
            angle = (starts[c] + (90.f / (float) (quality - 1)) * (float) i)
                * (float) M_PI / 180.f;
            sfConvexShape_setPoint(shape, idx++, (sfVector2f){
                cx[c] + cosf(angle) * radius,
                cy[c] + sinf(angle) * radius
            });
        }
    }
    return shape;
}

void rr_rebuild(button_t *button, const sfVector2f *size) {
    float cx[4] = {button->radius, size->x - button->radius,
        size->x - button->radius, button->radius};
    float cy[4] = {button->radius, button->radius,
        size->y - button->radius, size->y - button->radius};
    float starts[4] = {180.f, 270.f, 0.f, 90.f};
    float angle;
    int idx = 0;

    for (int c = 0; c < 4; c++) {
        for (int i = 0; i < button->quality; i++) {
            angle = (starts[c] + (90.f / (float)(button->quality - 1))
                * (float)i) * (float)M_PI / 180.f;
            sfConvexShape_setPoint(button->rrect, idx++, (sfVector2f){
                cx[c] + cosf(angle) * button->radius,
                cy[c] + sinf(angle) * button->radius
            });
        }
    }
}


void rr_rebuild_sw(switch_background_t *bg, const sfVector2f *size)
{
    float cx[4] = {bg->radius, size->x - bg->radius,
        size->x - bg->radius, bg->radius};
    float cy[4] = {bg->radius, bg->radius,
        size->y - bg->radius, size->y - bg->radius};
    float starts[4] = {180.f, 270.f, 0.f, 90.f};
    float angle;
    int idx = 0;

    for (int c = 0; c < 4; c++) {
        for (int i = 0; i < (int)bg->quality; i++) {
            angle = (starts[c] + (90.f / (float) (bg->quality - 1))
                * (float)i) * (float)M_PI / 180.f;
            sfConvexShape_setPoint(bg->rrect, idx++, (sfVector2f){
                cx[c] + cosf(angle) * bg->radius,
                cy[c] + sinf(angle) * bg->radius
            });
        }
    }
}