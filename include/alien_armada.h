#ifndef ALIEN_ARMADA_H
#define ALIEN_ARMADA_H

#include "draw.h"
#include "alien.h"
#include "persistants_rb_queue.h"
#include "laser_rb_queue.h"

#define PADDING 4

#define ALIEN_NUM_ROWS 5
#define ALIEN_NUM_COLS 11

typedef enum {
    ROW_ONE,
    ROW_TWO,
    ROW_THREE,
    ROW_FOUR,
    ROW_FIVE
} row_number;

/*
if init() is called twice, should free the second time? todo
*/

alien_obj*** alien_armada_init(void);

void free_alien_armada(alien_obj*** alien_armada);

void draw_alien_armada_row(alien_obj*** alien_armada, row_number row, color_t color);

void alien_armada_move_row(alien_obj*** alien_armada, direction_type_t direction, row_number row);

void alien_shoot(alien_obj*** alien_armada, laser_rb_queue* alien_lasers);

void draw_alien_lasers(laser_rb_queue* alien_lasers, persistants_rb_queue* persistant_elements);

#endif
