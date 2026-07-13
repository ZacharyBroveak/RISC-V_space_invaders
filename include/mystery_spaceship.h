#ifndef MYSTERY_SPACESHIP
#define MYSTERY_SPACESHIP

#include "draw.h"
#include "malloc.h"
#include "alien.h"

typedef struct {
    int x;
    int y;
    draw_type_t type;
    int value;
    status_type_t status;
} mystery_spaceship_obj;

mystery_spaceship_obj* mystery_spaceship_init(void);

void move_mystery_spaceship(mystery_spaceship_obj* mystery_spaceship, direction_type_t direction);

#endif
