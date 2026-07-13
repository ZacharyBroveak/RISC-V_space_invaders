#include "draw.h"
#include "alien.h"
#include "malloc.h"
#include "laser.h"
#include "laser_rb_queue.h"
#include "spaceship.h"

spaceship_obj* spaceship_init(void) {
    spaceship_obj* spaceship = (spaceship_obj*) malloc(sizeof(spaceship_obj));


    spaceship->lives = SPACESHIP_LIVES;
    spaceship->status = ALIVE;
    spaceship->gun_status = LOADED;
    spaceship->x = SPACESHIP_X_POSITION;
    spaceship->y = SPACESHIP_Y_POSITION;

    return spaceship;
}

void spaceship_move(spaceship_obj* spaceship, direction_type_t direction) {
    if (direction == LEFT) {
        if ((spaceship->x - SPACESHIP_MOVE) > 250) {
	    spaceship->x -= SPACESHIP_MOVE;
	}
    }
    else if (direction == RIGHT) {
        if ((spaceship->x + SPACESHIP_MOVE) < 550) {
	    spaceship->x += SPACESHIP_MOVE;
	}
    }
}

void revive_spaceship(spaceship_obj* spaceship) {
    if (spaceship->lives > 0) {
        spaceship->lives -= 1;
    }

    //case that the spaceship is dead
    if (spaceship->lives == 0) {
        spaceship->status = DEAD;
    }
    else { //still alive
        spaceship->status = ALIVE;
    }
}

void spaceship_shoot(spaceship_obj* spaceship, laser_obj* laser) {
    if (spaceship->gun_status == LOADED) {	
	laser->x = spaceship->x + SPACESHIP_WIDTH / 2;
        laser->y = spaceship->y + SPACESHIP_HEIGHT / 2;
        spaceship->gun_status = FIRED;
    }
}

void draw_spaceship_laser(spaceship_obj* spaceship, laser_obj* laser) {
    if (laser != NULL) {
        if (spaceship->gun_status == FIRED) {
            draw(laser->x, laser->y, SPACESHIP_LASER, laser->color);
            //move the laser
	    move_laser(laser);  
        }
    }
}
