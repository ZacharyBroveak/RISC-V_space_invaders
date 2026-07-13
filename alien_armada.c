#include "alien_armada.h"
#include "draw.h"
#include "alien.h"
#include "malloc.h"
#include "printf.h"
#include "game_loop.h"

alien_obj*** alien_armada_init(void) {
    
    alien_obj*** alien_armada = malloc(ALIEN_NUM_ROWS * sizeof(alien_obj **));

    /*** memory allocation for columns ***/
    for (int r = 0; r < ALIEN_NUM_ROWS; r++) {
        alien_armada[r] = malloc(ALIEN_NUM_COLS * sizeof(alien_obj *));

        // all pointers are set to NULL
        for (int c = 0; c < ALIEN_NUM_COLS; c++) {
            alien_armada[r][c] = NULL;
        }
    }

    /*** memory allocation for alien objs ***/
    for (int r = 0; r < ALIEN_NUM_ROWS; r++) {
        for (int c = 0; c < ALIEN_NUM_COLS; c++) {

            /*** adding values to the obj pointer ***/
            if (r == 0) {
                // top alien
                alien_armada[r][c] = alien_init(TOP_ALIEN_ONE, ALIVE, 268 + c * (TOP_ALIEN_WIDTH + PADDING), 174);
            }
            else if (r == 1 || r == 2) {
                // next two rows of aliens
                alien_armada[r][c] = alien_init(MIDDLE_ALIEN_ONE, ALIVE, 268 + c * (MIDDLE_ALIEN_WIDTH + PADDING), 174 + r * 32);
            }
            else if (r == 3 || r == 4) {
                // next two rows of aliens
                alien_armada[r][c] = alien_init(BOTTOM_ALIEN_ONE, ALIVE, 268 + c * (BOTTOM_ALIEN_WIDTH + PADDING), 174 + r * 32);
            }
        }
    }

    // let user have the armada
    return alien_armada;
}

void free_alien_armada(alien_obj*** alien_armada) {
    if (alien_armada == NULL) {
        return;
    }

    for (int r = 0; r < ALIEN_NUM_ROWS; r++) {
        if (alien_armada[r] == NULL) {
            continue;
        }

        for (int c = 0; c < ALIEN_NUM_COLS; c++) {
            if (alien_armada[r][c] != NULL) {
                free(alien_armada[r][c]);
            }
        }
        free(alien_armada[r]);
    }
    free(alien_armada);
}

void alien_shoot(alien_obj*** alien_armada, laser_rb_queue* alien_lasers) {
    //unsigned int random_row_number = rand() % ALIEN_NUM_ROWS;
    unsigned int random_col_number = rand() % ALIEN_NUM_COLS;
    unsigned int row_number = eligible_aliens[random_col_number];

    if (alien_armada[row_number][random_col_number] != NULL && 
        alien_armada[row_number][random_col_number]->status == ALIVE) {
        laser_obj* laser = laser_init(ALIEN_LASER, alien_armada[row_number][random_col_number]->x + 10, alien_armada[row_number][random_col_number]->y + TOP_ALIEN_HEIGHT);
        enqueue(alien_lasers, laser);
    }
}

void draw_alien_lasers(laser_rb_queue* alien_lasers, persistants_rb_queue* persistant_elements) {
    int i = 0;
    int queue_len = alien_lasers->length;
    while (i < queue_len) {
        laser_obj* alien_laser = (laser_obj*) dequeue(alien_lasers);

        if (alien_laser != NULL && laser_within_bounds(alien_laser, persistant_elements)) {
            draw(alien_laser->x, alien_laser->y, alien_laser->type, alien_laser->color);
            // move the laser
            move_laser(alien_laser);
	    enqueue(alien_lasers, alien_laser);
        }
	i++;
    }  
}

void draw_alien_armada_row(alien_obj*** alien_armada, row_number row, color_t color) {
    for (int c = 0; c < ALIEN_NUM_COLS; c++) {
        if (alien_armada[row][c]->status == ALIVE) {
            draw(alien_armada[row][c]->x, alien_armada[row][c]->y, alien_armada[row][c]->type, color);
        }
    }
}


