#ifndef COLLISIONS_H
#define COLLISIONS_H

#include "alien.h"
#include "spaceship.h"
#include "shield.h"
#include "laser.h"
#include "laser_rb_queue.h"
#include "malloc.h"
#include "mystery_spaceship.h"
#include "console.h"
#include "persistants_rb_queue.h"

void check_collision(laser_obj* spaceship_laser, spaceship_obj* spaceship, laser_rb_queue* alien_lasers, alien_obj*** alien_armada, shield_obj* shields[], mystery_spaceship_obj* mystery_spaceship, persistants_rb_queue* persistant_elements);

void reset_spaceship_laser(laser_obj* spaceship_laser, spaceship_obj* spaceship);

int collisions_laser_within_bounds(laser_obj* laser, persistants_rb_queue* persistant_elements);

#endif
