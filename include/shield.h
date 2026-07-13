#ifndef SHIELD_H
#define SHIELD_H

#include "draw.h"

typedef struct {
    draw_type_t type; // direction for shield damage is inherent within type as well
    int x;
    int y;
} shield_obj;

shield_obj* shield_init(int x, int y);

#endif
