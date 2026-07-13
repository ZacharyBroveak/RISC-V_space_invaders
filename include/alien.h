#ifndef ALIEN_H
#define ALIEN_H

#include "draw.h"
#include "rand.h"

#define MOVEMENT_LEFT_RIGHT 2
#define MOVEMENT_DOWN_UP 20

#define TOP_ALIEN_VALUE 30
#define MIDDLE_ALIEN_VALUE 20
#define BOTTOM_ALIEN_VALUE 10

typedef struct {
    int type;
    int status;
    int x;
    int y;
    int value;
} alien_obj;

typedef enum {
    ALIVE,
    DEAD
} status_type_t;

alien_obj* alien_init(draw_type_t type, status_type_t status, int x, int y);

//functions
void kill_alien(alien_obj* alien);
void move_alien(alien_obj* alien, direction_type_t direction);

#endif
