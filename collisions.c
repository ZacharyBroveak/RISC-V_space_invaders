// Primary Author: Zachary Broveak
// This file handles the hit box logic for the game_loop and utilizes pointers to change the
// structs appropriately so as to successfully construct the next frame of the game based on
// the info from the current frame.

#include "collisions.h"
#include "alien.h"
#include "alien_armada.h"
#include "spaceship.h"
#include "shield.h"
#include "laser.h"
#include "laser_rb_queue.h"
#include "malloc.h"
#include "printf.h"
#include "timer.h"
#include "haptic.h"
#include "mystery_spaceship.h"
#include "game_loop.h"
#include "persistants.h"
#include "persistants_rb_queue.h"
#include "screens.h"

static int haptic_initialized = 0; // Ensure we initialize only once

// More useful to have laser_within_bounds here in order to store in the persistant elements rb_queue
int collisions_laser_within_bounds(laser_obj* laser, persistants_rb_queue* persistant_elements) {
    if (laser->type == ALIEN_LASER) {
        if (laser != NULL) {
            if (laser->y > 476) {
                //draw(laser->x - 10, laser->y, ALIEN_LASER_OFFSCREEN, GL_GREEN);
                persistants_obj* persistant_element = persistants_init(ALIEN_LASER_OFFSCREEN, GL_GREEN, 8, laser->x - 10, laser->y);
                persistants_enqueue(persistant_elements, persistant_element);
                free(laser);
                return 0;
            }
        }
        return 1;
    }
    return 0;
}

void check_collision(laser_obj* spaceship_laser, spaceship_obj* spaceship, laser_rb_queue* alien_lasers, alien_obj*** alien_armada, shield_obj* shields[], mystery_spaceship_obj* mystery_spaceship, persistants_rb_queue* persistant_elements) {
    if (!haptic_initialized) {  
        haptic_init();  // Initialize PWM before first use
        haptic_initialized = 1;
    }

    int i = 0;
    int queue_len = alien_lasers->length;
    // iterate through alien_laser queue
    while (i < queue_len) {
        laser_obj* alien_laser = (laser_obj*) dequeue(alien_lasers);
	if (alien_laser != NULL && collisions_laser_within_bounds(alien_laser, persistant_elements)) {
            // spaceship hit
            if (alien_laser->x < (spaceship->x + SPACESHIP_WIDTH) &&
                (alien_laser->x + ALIEN_LASER_WIDTH) > spaceship->x &&
	        alien_laser->y + 16 < (spaceship->y + SPACESHIP_HEIGHT) &&
	        (alien_laser->y + ALIEN_LASER_HEIGHT) > spaceship->y) {
		// erase the spaceship
                gl_draw_rect(spaceship->x - 1, spaceship->y, SPACESHIP_WIDTH + 2, SPACESHIP_HEIGHT, GL_BLACK);
                draw(spaceship->x, spaceship->y, SPACESHIP_EXPLOSION, GL_MAGENTA);
		gl_swap_buffer();
		timer_delay(1);
		printf("spaceship hit");
		// updates spaceship status based on number of lives
		revive_spaceship(spaceship);
		free(alien_laser);
		// ALIENS WIN
		if (spaceship->status == DEAD) {
                    int highest_score = 0;
                    if (score1 > score2) {
                        highest_score = score1;
                    }
                    else {
                        highest_score = score2;
                    }
                    // setting the high score to the highest score
                    if (high_score < highest_score) {
                        high_score = highest_score;
                    }
                draw_end_screen();
		}
	      // shield hit
            } else if (alien_laser->y + 16 >= shields[0]->y && alien_laser->y + 16 <= (shields[0]->y + SHIELD_HEIGHT)) {
                // hit LL shield
		if (alien_laser->x >= shields[0]->x && alien_laser->x <= shields[0]->x + SHIELD_WIDTH) {
		    persistants_obj* persistant_element = persistants_init(ALIEN_LASER_OFFSCREEN, GL_GREEN, 8, alien_laser->x - 10, alien_laser->y);
                    persistants_enqueue(persistant_elements, persistant_element);
		    if (shields[0] == NULL || shields[0]->type == SHIELD_THIRD_DAMAGE) {
                        shields[0] = NULL;
                    } else {
                        shields[0]->type++;
                    }
		    free(alien_laser);
		    //haptic sensor
                    haptic_vibrate(500, 80);  // Non-blocking vibration
		  // hit LM shield
	        } else if (alien_laser->x >= shields[1]->x && alien_laser->x <= shields[1]->x + SHIELD_WIDTH) {
		    persistants_obj* persistant_element = persistants_init(ALIEN_LASER_OFFSCREEN, GL_GREEN, 8, alien_laser->x - 10, alien_laser->y);
                    persistants_enqueue(persistant_elements, persistant_element);
		    if (shields[1] == NULL || shields[1]->type == SHIELD_THIRD_DAMAGE) {
                        shields[1] = NULL;
                    } else {
                        shields[1]->type++;
                    }
		    free(alien_laser);
		    //haptic sensor
                    haptic_vibrate(500, 80);  // Non-blocking vibration
		  // hit RM shield
		} else if (alien_laser->x >= shields[2]->x && alien_laser->x <= shields[2]->x + SHIELD_WIDTH) { 
		    persistants_obj* persistant_element = persistants_init(ALIEN_LASER_OFFSCREEN, GL_GREEN, 8, alien_laser->x - 10, alien_laser->y);
                    persistants_enqueue(persistant_elements, persistant_element);
		    if (shields[2] == NULL || shields[2]->type == SHIELD_THIRD_DAMAGE) {
                        shields[2] = NULL;
                    } else {
                        shields[2]->type++;
                    }
		    free(alien_laser);
		    //haptic sensor
                    haptic_vibrate(500, 80);  // Non-blocking vibration
		  // hit RR shield
		} else if (alien_laser->x >= shields[3]->x && alien_laser->x <= shields[3]->x + SHIELD_WIDTH) {
                    persistants_obj* persistant_element = persistants_init(ALIEN_LASER_OFFSCREEN, GL_GREEN, 8, alien_laser->x - 10, alien_laser->y);
                    persistants_enqueue(persistant_elements, persistant_element);
		    if (shields[3] == NULL || shields[3]->type == SHIELD_THIRD_DAMAGE) {
			shields[3] = NULL;
		    } else {
		        shields[3]->type++;
		    }
		    free(alien_laser);
		    //haptic sensor
                    haptic_vibrate(500, 80);  // Non-blocking vibration
		  // did not hit the shield		   
		} else {
                    enqueue(alien_lasers, alien_laser);
		}
	      // laser to laser collision (only have to check here)
	    } else if (alien_laser->y >= spaceship_laser->y && 
		       alien_laser->y <= (spaceship_laser->y + SPACESHIP_LASER_HEIGHT) &&
		       alien_laser->x >= spaceship_laser->x &&
		       alien_laser->x <= (spaceship_laser->x + SPACESHIP_LASER_WIDTH)) {
	        free(alien_laser);
		//draw(alien_laser->x, alien_laser->y, LASER_COLLISION, GL_MAGENTA);
		persistants_obj* persistant_element = persistants_init(LASER_COLLISION, GL_MAGENTA, 8, alien_laser->x - 1, alien_laser->y);
		persistants_enqueue(persistant_elements, persistant_element);
		reset_spaceship_laser(spaceship_laser, spaceship);
		//gl_swap_buffer();
	        //haptic sensor
                haptic_vibrate(500, 80);  // Non-blocking vibration
              // nothing hit	    
	    } else {
               enqueue(alien_lasers, alien_laser);
            }
        }
        i++;
    }  

    // spaceship laser
    if (spaceship_laser != NULL && spaceship->gun_status == FIRED) {
	// check bounds and reset to spaceship if out of bounds
        if (spaceship_laser->y < 131) {
            // reset laser
	    //draw(spaceship_laser->x - 10, 122, SPACESHIP_LASER_OFFSCREEN, GL_RED);    
            //gl_swap_buffer();
	    persistants_obj* persistant_element = persistants_init(SPACESHIP_LASER_OFFSCREEN, GL_RED, 8, spaceship_laser->x - 10, spaceship_laser->y);
	    persistants_enqueue(persistant_elements, persistant_element);
	    reset_spaceship_laser(spaceship_laser, spaceship);
	} else {
            /* conditions for collision / explosion */
            for (int r = 0; r < ALIEN_NUM_ROWS; r++) {
                for (int c = 0; c < ALIEN_NUM_COLS; c++) {
                    // spaceship laser hit alien
                    if (alien_armada[r][c]->status == ALIVE &&
                        spaceship_laser->x < (alien_armada[r][c]->x + TOP_ALIEN_WIDTH) &&
               	        (spaceship_laser->x + SPACESHIP_LASER_WIDTH) > alien_armada[r][c]->x &&
                    	(spaceship_laser->y) < (alien_armada[r][c]->y + TOP_ALIEN_HEIGHT) &&
                    	(spaceship_laser->y + SPACESHIP_LASER_HEIGHT) > alien_armada[r][c]->y) {
                    	//erase the alien
                    	gl_draw_rect(alien_armada[r][c]->x - 1, alien_armada[r][c]->y - 1, TOP_ALIEN_WIDTH + 1, TOP_ALIEN_HEIGHT + 1, GL_BLACK);
                    	//change alien to dead
                    	alien_armada[r][c]->status = DEAD;
			num_aliens_alive--;
			//accumulate score
			if (game % 2 == 0) {
			    score1 += alien_armada[r][c]->value;
                    	    printf("score: %d\n", score1);
			} else {
                            score2 += alien_armada[r][c]->value;
			}
			//draw the explosion bitmap
                      	persistants_obj* persistant_element = persistants_init(ALIEN_EXPLOSION, GL_YELLOW, 8, alien_armada[r][c]->x, alien_armada[r][c]->y);
                        persistants_enqueue(persistant_elements, persistant_element);
			haptic_vibrate(500, 80);  // Non-blocking vibration
			// reset spaceship laser
			reset_spaceship_laser(spaceship_laser, spaceship);
			return;
                    }
		}
            }
	    /* spaceship laser to shield collision */
	    if (spaceship_laser->y >= shields[0]->y && spaceship_laser->y <= (shields[0]->y + SHIELD_HEIGHT)) {
                // hit LL shield
                if (spaceship_laser->x >= shields[0]->x && spaceship_laser->x <= shields[0]->x + SHIELD_WIDTH) {
                    persistants_obj* persistant_element = persistants_init(SPACESHIP_LASER_OFFSCREEN, GL_GREEN, 8, spaceship_laser->x - 10, spaceship_laser->y);
                    persistants_enqueue(persistant_elements, persistant_element);
		    if (shields[0] == NULL || shields[0]->type == SHIELD_THIRD_DAMAGE) {
                        shields[0] = NULL;
                    } else {
                        shields[0]->type++;
                    }
		    reset_spaceship_laser(spaceship_laser, spaceship);
		    haptic_vibrate(500, 80);  // Non-blocking vibration
		  // hit LM shield
                } else if (spaceship_laser->x >= shields[1]->x && spaceship_laser->x <= shields[1]->x + SHIELD_WIDTH) {
                    persistants_obj* persistant_element = persistants_init(SPACESHIP_LASER_OFFSCREEN, GL_GREEN, 8, spaceship_laser->x - 10, spaceship_laser->y);
                    persistants_enqueue(persistant_elements, persistant_element);
		    if (shields[1] == NULL || shields[1]->type == SHIELD_THIRD_DAMAGE) {
                        shields[1] = NULL;
                    } else {
                        shields[1]->type++;
                    }
                    reset_spaceship_laser(spaceship_laser, spaceship);
		    haptic_vibrate(500, 80);  // Non-blocking vibration
		  // hit RM shield
                } else if (spaceship_laser->x >= shields[2]->x && spaceship_laser->x <= shields[2]->x + SHIELD_WIDTH) {
                    persistants_obj* persistant_element = persistants_init(SPACESHIP_LASER_OFFSCREEN, GL_GREEN, 8, spaceship_laser->x - 10, spaceship_laser->y);
                    persistants_enqueue(persistant_elements, persistant_element);
		    if (shields[2] == NULL || shields[2]->type == SHIELD_THIRD_DAMAGE) {
                        shields[2] = NULL;
                    } else {
                        shields[2]->type++;
                    }
                    reset_spaceship_laser(spaceship_laser, spaceship);
		    haptic_vibrate(500, 80);  // Non-blocking vibration
		  // hit RR shield
                } else if (spaceship_laser->x >= shields[3]->x && spaceship_laser->x <= shields[3]->x + SHIELD_WIDTH) {
                    persistants_obj* persistant_element = persistants_init(SPACESHIP_LASER_OFFSCREEN, GL_GREEN, 8, spaceship_laser->x - 10, spaceship_laser->y);
                    persistants_enqueue(persistant_elements, persistant_element);
		    if (shields[3] == NULL || shields[3]->type == SHIELD_THIRD_DAMAGE) {
                        shields[3] = NULL;
                    } else {
                        shields[3]->type++;
                    }
                    reset_spaceship_laser(spaceship_laser, spaceship);
		    haptic_vibrate(500, 80);  // Non-blocking vibration
		} else {
                    return;
		}
	    }

        /* SPACESHIP HITS MYSTERY SPACESHIP */
        if (spaceship_laser->y >= mystery_spaceship->y && spaceship_laser->y <= (mystery_spaceship->y + MYSTERY_SHIP_HEIGHT)) {
            if (spaceship_laser->x >= mystery_spaceship->x && spaceship_laser->x <= mystery_spaceship->x + MYSTERY_SHIP_WIDTH) {
                gl_draw_rect(mystery_spaceship->x - 1, mystery_spaceship->y, MYSTERY_SHIP_WIDTH + 2, MYSTERY_SHIP_HEIGHT, GL_BLACK);
		if (mystery_spaceship->type == MYSTERY_SHIP) {
                    persistants_obj* persistant_element = persistants_init(PLUS_100, GL_RED, 8, mystery_spaceship->x - 10, mystery_spaceship->y);
                    persistants_enqueue(persistant_elements, persistant_element);
		} else {
                    persistants_obj* persistant_element = persistants_init(PLUS_107, GL_RED, 8, mystery_spaceship->x - 10, mystery_spaceship->y);
                    persistants_enqueue(persistant_elements, persistant_element);
		}
                mystery_spaceship->status = DEAD;
		//accumulate score
                if (game % 2 == 0) {
                    score1 += mystery_spaceship->value;
                    printf("score: %d\n", score1);
                } else {
                    score2 += mystery_spaceship->value;
                }
		// reset spaceship laser
                reset_spaceship_laser(spaceship_laser, spaceship);
                haptic_vibrate(500, 80);  // Non-blocking vibration
		return;
            }
	}
    }
}
}

// helper function to make the collisions function more concise
void reset_spaceship_laser(laser_obj* spaceship_laser, spaceship_obj* spaceship) {
    spaceship_laser->x = spaceship->x;
    spaceship_laser->y = spaceship->y;
    spaceship->gun_status = LOADED;
    return;
}

