#include "mystery_spaceship.h"

#define MYSTERY_SHIP_X_START 250
#define MYSTERY_SHIP_X_END 550
#define MYSTERY_SHIP_Y 142
#define MYSTERY_SHIP_SPEED 2

mystery_spaceship_obj* mystery_spaceship_init(void) {
    mystery_spaceship_obj* mystery_spaceship = (mystery_spaceship_obj*) malloc(sizeof(mystery_spaceship_obj));

    mystery_spaceship->type = MYSTERY_SHIP;
    mystery_spaceship->x = MYSTERY_SHIP_X_START;
    mystery_spaceship->y = MYSTERY_SHIP_Y;
    mystery_spaceship->value = 100;
    mystery_spaceship->status = ALIVE;

    return mystery_spaceship;
}

void move_mystery_spaceship(mystery_spaceship_obj* mystery_spaceship, direction_type_t direction) {
    if (direction == LEFT) {
        mystery_spaceship->x -= MYSTERY_SHIP_SPEED;
    }
    else if (direction == RIGHT) {
        mystery_spaceship->x += MYSTERY_SHIP_SPEED;
    }
}

