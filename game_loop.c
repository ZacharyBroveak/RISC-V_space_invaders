// Primary Author: Zachary Broveak
// The game_loop file handles the logic of the pi invaders game. It keeps track of several handy
// global variables that are used in other files to streamline the flow of the game. There are 
// quite a few intricacies that are incorporated into the original Space Invaders, so the extra
// variables are used to pick up as many of those as possible.

/*
 * Kuzey contributions:
 * - Integrated PWM to provide dynamic visual/audio feedback
 * - Implemented audio streaming to offload processing from the CPU, ensuring smooth music playback.
 * - Enhanced I2S audio handling to support real-time music speed-up and responsive audio effects during gameplay.
 * - Incorporated I2C for additional peripheral communication, paving the way for future interactive features.
 * - Added precise timing mechanisms to control laser shooting delays, improving game responsiveness.
 * - Integrated microphone input to enable shooting through sound.
 * - Debugging inputs, outputs, hardware integration and game logic, contributing to overall game stability.
 */

#include "alien.h"
#include "shield.h"
#include "alien_armada.h"
#include "draw.h"
#include "spaceship.h"
#include "laser.h"
#include "game_loop.h"
#include "timer.h"
#include "printf.h"
#include "accel_gyro.h"
#include "uart.h"
#include "assert.h"
#include "i2c.h"
#include "printf.h"
#include "timer.h"
#include "uart.h"
#include "accel_gyro.h"
#include "draw.h"
#include "i2c.h"
#include "music.h"
#include "haptic.h"
#include "i2s.h"
#include "mystery_spaceship.h"
#include "persistants_rb_queue.h"
#include "collisions.h"
#include "mic_clap_shoot.h"
#include "claps.h"
#include "screens.h"
#include "claps.h"

#define START_MOVE_MYSTERY 300
#define COME_BACK_MOVE_MYSTERY 500
#define FINISH_MOVE_MYSTERY 700

int alien_move_delay = 0;
static int frames = 0; //keep track of the number of "frames"
static int current_row = 4;
static int current_col = 0;
static int alien_armada_drawn = 0;
static int cooldown = 0;

// these variables are used to facilitate multiple games among
// multiple players
int score1 = 0;
int score2 = 0;
int high_score = 0;
int game = 0;
int level = 0;

// to determine win condition
int num_aliens_alive = 55;
// only bottom-most alien in each column shoots
int eligible_aliens[11] = { 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4 };

// global with the intention of freeing them and reinitializing upon
// each new call to game_loop
spaceship_obj* game_spaceship;
alien_obj*** alien_armada;
laser_rb_queue* alien_lasers;
laser_obj* game_spaceship_laser;
shield_obj* shield_LL;
shield_obj* shield_LM;
shield_obj* shield_RM;
shield_obj* shield_RR;
mystery_spaceship_obj* mystery_spaceship;
persistants_rb_queue* persistant_elements;

void game_loop_init(void) {
    draw_start_screen();

    /* INPUT / OUTPUT DEVICES INITIALIATION */
    i2c_device_t *gy = gy521_init();
    axes_t accelerometer;

    /* INITIALIZING THE SCREEN */
    sound_sensor_init();
    gl_init(800, 600, GL_DOUBLEBUFFER);
    //console_init(25, 25, GL_WHITE, GL_BLACK);

    // draw(0, 0, MYSTERY_SHIP, GL_RED);
    // gl_swap_buffer();
    // while (1) {}

    // Initalize music  
    music_init();
    mic_init();  // initialize microphone + ADS1115

    //initialize game objects
    game_spaceship = spaceship_init();
    alien_armada = alien_armada_init();
    alien_lasers = rb_queue_init();
    game_spaceship_laser = laser_init(SPACESHIP_LASER, game_spaceship->x, game_spaceship->y);
    shield_LL = shield_init(294, 366);
    shield_LM = shield_init(354, 366);
    shield_RM = shield_init(414, 366);
    shield_RR = shield_init(474, 366);
    shield_obj* shields[] = { shield_LL, shield_LM, shield_RM, shield_RR };
    mystery_spaceship = mystery_spaceship_init();

    // queue for persistant elements
    persistant_elements = persistants_rb_queue_init();

    int past_time = timer_get_ticks();
    int animate_aliens = 110;
    int note_index= 0;
    int note_duration = 20;
    int new_note_duration = note_duration;
    int lowest_alien_row = 4;
    int lowest_alien_col = 0;
    int mystery_ship_toggle = 0;
   
    int cooldown = 0;
    while (game_spaceship->status == ALIVE) {
	if (cooldown > 0) {
             cooldown--;
        }
	// VICTORY
        haptic_update();
        if (num_aliens_alive == 0) {
            reset_game_loop();
        }
        if (note_index % 4 == 0) {
            note_duration = new_note_duration;
        }
        // When the frame count reaches the start of a new note period...
        if (frames % note_duration == 0) {
            // Play the current note (this function plays the tone; defined elsewhere)
            play_music_loop(note_index);
            // Advance note index (wrap around)
            note_index = (note_index + 1);
        }

        // When the frame count reaches a fraction of the note duration (e.g., 30% "on" time), stop the tone.
        if (frames % note_duration == note_duration / 3) {
            stop_tone();
        }

        /* DRAWING THE SCORE AND LIVES TO THE MONITOR */
        
	/* ALIENS DRAWN condition:
        When the alien_armada_drawn condition is met and at the start of a note period,
        decrease the note_duration to speed up the music.
        */
        if (((alien_armada_drawn % 18 == 8) || (alien_armada_drawn % 18 == 17)) && (current_row == 4 && current_col == 10)) {
            if (note_duration > 5) { // Lower limit to avoid too fast playback
                new_note_duration = note_duration - 3;
                printf("Speeding up: new note_duration = %d\n", note_duration);
            }
        }
        if (alien_armada[current_row][current_col]->status == ALIVE) {
            draw(alien_armada[current_row][current_col]->x, alien_armada[current_row][current_col]->y, alien_armada[current_row][current_col]->type, GL_GREEN);
            /** moving alien's attributes **/
            // cycles 0 - 7 should have aliens moving right
            if (alien_armada_drawn % 18 < 8) {
                move_alien(alien_armada[current_row][current_col], RIGHT);
            }
            // cycle 8 should have aliens moving down
            else if (alien_armada_drawn % 18 == 8) {
                move_alien(alien_armada[current_row][current_col], DOWN);
            }
            // cycles 9 - 16 should have aliens moving left
            else if (alien_armada_drawn % 18 > 8 && alien_armada_drawn % 18 < 17) {
                move_alien(alien_armada[current_row][current_col], LEFT);
            }
            // cycle 17 should have aliens moving down
            else if (alien_armada_drawn % 18 == 17) {
                move_alien(alien_armada[current_row][current_col], DOWN);
	    }
        }
        // speed up

        /** SPACESHIP DRAWN **/
        draw(game_spaceship->x, game_spaceship->y, SPACESHIP, GL_WHITE);
        //draw all the aliens
        for (int c = 0; c < ALIEN_NUM_COLS; c++) {
            for (int r = 0; r < ALIEN_NUM_ROWS; r++) {
                if (alien_armada[r][c]->status == ALIVE && animate_aliens > 55 && animate_aliens <= 110) {
                    draw(alien_armada[r][c]->x, alien_armada[r][c]->y, alien_armada[r][c]->type, GL_GREEN);
                } else if (alien_armada[r][c]->status == ALIVE && animate_aliens >= 0 && animate_aliens <= 55) {
                    draw(alien_armada[r][c]->x, alien_armada[r][c]->y, alien_armada[r][c]->type + 1, GL_GREEN);
                    if (animate_aliens == 0) {
                        animate_aliens = 110;
                    }
                }
                if (alien_armada[r][c]->status == ALIVE) {
                    eligible_aliens[c] = r;
                }
            }
        }
	for (int i = 0; i < 11; i++) {
            int max = 0;
	    if (eligible_aliens[i] > max) {
                lowest_alien_row = max = eligible_aliens[i];
		lowest_alien_col = i;
            }
	}
	// ALIENS WIN
	if ((alien_armada[lowest_alien_row][lowest_alien_col]->y + TOP_ALIEN_HEIGHT) > 426) {
            draw_end_screen();
	}
        printf("lowest_alien_row: %d\n", lowest_alien_row);
	animate_aliens--;
	// draw the shields
        for (int i = 0; i < 4; i++) {
            if (alien_armada[lowest_alien_row][0]->y + TOP_ALIEN_HEIGHT < 366) {
                draw(shields[i]->x, shields[i]->y, shields[i]->type, GL_GREEN);
            } else {
                for (int i = 0; i < 4; i++) {
                    shields[i] = NULL;
                }
            }
        }

        /** MYSTERY SPACESHIP DRAWN ONLY SOMETIMES **/
        if (frames % 1000 >= START_MOVE_MYSTERY && frames % 1000 <= FINISH_MOVE_MYSTERY) {
            if (mystery_spaceship->status == ALIVE) {
                draw(mystery_spaceship->x, mystery_spaceship->y, mystery_spaceship->type, GL_RED);
	    }
	}

        /** ALIEN_LASERS / SPACESHIP_LASERS **/
        if (frames % 200 == 100 && alien_lasers->length < MAX_SIZE) {
            alien_shoot(alien_armada, alien_lasers);
            alien_shoot(alien_armada, alien_lasers);
            //alien_shoot(alien_armada, alien_lasers);
            //alien_shoot(alien_armada, alien_lasers);	    
	}
        /* SPACESHIP SHOOTING */ 
        if (check_clap() && cooldown == 0) {
            spaceship_shoot(game_spaceship, game_spaceship_laser);
            cooldown = 50;
	}
	// draw the lasers
        draw_alien_lasers(alien_lasers, persistant_elements);
        draw_spaceship_laser(game_spaceship, game_spaceship_laser);
	/*** editing the placements of current row / current col ***/
        //if the top right corner, done drawing all the alive aliens --> reset drawing pattern
        if (current_row == 0 && current_col == ALIEN_NUM_COLS - 1) {
            current_row = ALIEN_NUM_ROWS - 1;
            current_col = 0;
            alien_armada_drawn++;
            alien_move_delay -= 3;
        }
        //keep moving through the row
        else if (current_col < ALIEN_NUM_COLS - 1) {
            current_col++;
        }
        //last column --> move up a row and reset current column
        else if (current_col == ALIEN_NUM_COLS - 1) {
            current_col = 0;
            current_row--;
        }

        //move spaceship based on accelerometer
        direction_type_t direction = give_direction(gy, accelerometer);
        spaceship_move(game_spaceship, direction);

        /* MOVE MYSTERY SPACESHIP */

        if (frames % 1000 > START_MOVE_MYSTERY && frames % 1000 <= COME_BACK_MOVE_MYSTERY) {
            if (mystery_ship_toggle == 0) {
		mystery_spaceship->type = MYSTERY_SHIP;
		mystery_spaceship->value = 100;
            } else {
                mystery_spaceship->type = HYPE_107E;
		mystery_spaceship->value = 107;
	    }
	    move_mystery_spaceship(mystery_spaceship, RIGHT);
	}
        else if (frames % 1000 > COME_BACK_MOVE_MYSTERY && frames % 1000 <= FINISH_MOVE_MYSTERY) {
            move_mystery_spaceship(mystery_spaceship, LEFT);
	}
        else {
            mystery_spaceship->status = ALIVE;
        }	
        if (frames % 1000 == START_MOVE_MYSTERY) {
            if (mystery_ship_toggle == 0) {
                mystery_ship_toggle = 1;
	    } else {
                mystery_ship_toggle = 0;
	    } 
	}

        for (int i = 0; i < persistant_elements->length; i++) {
             persistants_obj* persistant_element = persistants_dequeue(persistant_elements);
	     draw(persistant_element->x, persistant_element->y, persistant_element->type, persistant_element->color);
	     if (persistant_element->frames > 0) {
                 persistants_enqueue(persistant_elements, persistant_element);
	     }
	     persistant_element->frames--;
	}

	/* CHECKING COLLISIONS */
        check_collision(game_spaceship_laser, game_spaceship, alien_lasers, alien_armada, shields, mystery_spaceship, persistant_elements);
        // VICTORY
	if (num_aliens_alive == 0) { 
	    reset_game_loop();
	}
	//changes to lasers done in the draw_alien_lasers function
        gl_swap_buffer();
        //rewrite to empty draw buffer
        gl_clear(GL_BLACK);
        //gl_clear_game(GL_BLACK);
        
	printf("eligible aliens: {%d, %d, %d, %d, %d, %d, %d, %d, %d, %d, %d}\n", eligible_aliens[0], eligible_aliens[1], eligible_aliens[2], 
		eligible_aliens[3], eligible_aliens[4], eligible_aliens[5], eligible_aliens[6], eligible_aliens[7], eligible_aliens[8], eligible_aliens[9], eligible_aliens[10]);
        
	//adding to frames
        frames++;
        //printf("frames: %d\n", frames);
    }

}

void reset_game_loop(void) {
    free(game_spaceship);
    free(alien_armada);
    for (int i = 0; i < alien_lasers->length; i++) {
        laser_obj* temp_laser = dequeue(alien_lasers);
	free(temp_laser);
    }
    free(alien_lasers);
    free(game_spaceship_laser);
    free(shield_LL);
    free(shield_LM);
    free(shield_RM);
    free(shield_RR);
    free(mystery_spaceship);
    for (int i = 0; i < persistant_elements->length; i++) {
        persistants_obj* temp_persistant = persistants_dequeue(persistant_elements);
        free(temp_persistant);
    }
    free(persistant_elements);
    game_loop_init();
}
