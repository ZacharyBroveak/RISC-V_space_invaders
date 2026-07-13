#include "laser.h"
#include "fb.h"
#include "gl.h"
#include "draw.h"
#include "malloc.h"
#include "laser_rb_queue.h"
#include "printf.h"
#include "spaceship.h"
#include "persistants.h"
#include "persistants_rb_queue.h"

laser_obj* laser_init(draw_type_t type, int x, int y) {
    laser_obj* laser = (laser_obj *) malloc(sizeof(laser_obj));
    
    laser->type = type;
    if (type == SPACESHIP_LASER) {
        laser->color = GL_GREEN;
        laser->dy = -8;
    } else if (type == ALIEN_LASER) {
        laser->color = GL_WHITE;
        laser->dy = 2;
    }
    laser->x = x;
    laser->y = y;

    return laser;
}

void move_laser(laser_obj* laser) {
    laser->y += laser->dy;
}

int laser_within_bounds(laser_obj* laser, persistants_rb_queue* persistant_elements) {
    if (laser->type == ALIEN_LASER) {
        if (laser != NULL) {
            if (laser->y > 476) {
		//draw(laser->x - 10, laser->y, ALIEN_LASER_OFFSCREEN, GL_GREEN);
		persistants_obj* persistant_element = persistants_init(ALIEN_LASER_OFFSCREEN, GL_GREEN, 5, laser->x - 10, laser->y);
                persistants_enqueue(persistant_elements, persistant_element);
	        free(laser);
                return 0;
            }
        }
        return 1;
    }
    return 0;
}
