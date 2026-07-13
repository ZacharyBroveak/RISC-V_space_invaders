#ifndef LASER_H
#define LASER_H

#include "gl.h"
#include "draw.h"
#include "persistants_rb_queue.h"

typedef struct {
    draw_type_t type; // direction for shield damage is inherent within type as well
    color_t color;
    int dy;
    int x;
    int y;
} laser_obj;

laser_obj* laser_init(draw_type_t type, int x, int y);

void move_laser(laser_obj* laser);
int laser_within_bounds(laser_obj* laser, persistants_rb_queue* persistant_elements);

#endif
