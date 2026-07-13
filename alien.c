#include "uart.h"
#include "mymodule.h"
#include "gpio.h"
#include "gpio_extra.h"
#include "timer.h"
#include "hall.h"
#include "haptic.h"
#include "accel_gyro.h"
#include "alien.h"
#include "draw.h"
#include "gl.h"
#include "malloc.h"
#include "laser.h"
#include "rand.h"

alien_obj* alien_init(draw_type_t type, status_type_t status, int x, int y) {
    alien_obj* alien = (alien_obj *) malloc(sizeof(alien_obj));

    alien->type = type;
    alien->status = status;
    alien->x = x;
    alien->y = y;

    //value
    if (type == TOP_ALIEN_ONE || type == TOP_ALIEN_TWO) {
        alien->value = TOP_ALIEN_VALUE;
    }
    else if (type == MIDDLE_ALIEN_ONE || type == MIDDLE_ALIEN_TWO) {
        alien->value = MIDDLE_ALIEN_VALUE;
    }
    else if (type == BOTTOM_ALIEN_ONE || type == BOTTOM_ALIEN_ONE) {
        alien->value = BOTTOM_ALIEN_VALUE;
    }

    return alien;
}

/*** helper functions ***/

void kill_alien(alien_obj* alien) {
    alien->status = DEAD;
}

void move_alien(alien_obj* alien, direction_type_t direction) {
    if (direction == DOWN) {
        alien->y += MOVEMENT_DOWN_UP;
    }
    else if (direction == UP) {
        alien->y -= MOVEMENT_DOWN_UP;
    }
    else if (direction == RIGHT) {
        alien->x += MOVEMENT_LEFT_RIGHT;
    }
    else if (direction == LEFT) {
        alien->x -= MOVEMENT_LEFT_RIGHT;
    }
}

