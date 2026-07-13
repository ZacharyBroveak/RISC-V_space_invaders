#ifndef SPACESHIP_H
#define SPACESHIP_H

#include "draw.h"
#include "alien.h"
#include "laser.h"
#include "laser_rb_queue.h"

#define SPACESHIP_Y_POSITION 426
#define SPACESHIP_X_POSITION 400
#define SPACESHIP_MOVE 2
#define SPACESHIP_LIVES 3
#define LOADED 1
#define FIRED 0

typedef struct {
    int x;
    int y;
    int lives;
    int status;
    int gun_status;
} spaceship_obj;

spaceship_obj* spaceship_init(void);

//helper functions
void spaceship_move(spaceship_obj* spaceship, direction_type_t direction);
void revive_spaceship(spaceship_obj* spaceship);
void spaceship_shoot(spaceship_obj* spaceship, laser_obj* laser);
void draw_spaceship_laser(spaceship_obj* spaceship, laser_obj* laser);

#endif
