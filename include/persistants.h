#ifndef PERSISTANTS_H
#define PERSISTANTS_H

#include "gl.h"
#include "draw.h"

typedef struct {
    int x;
    int y;
    draw_type_t type;
    int frames;
    color_t color;
} persistants_obj;

persistants_obj* persistants_init(draw_type_t type, color_t color, int frames, int x, int y);

#endif
