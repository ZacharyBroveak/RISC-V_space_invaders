#ifndef _GAME_LOOP_H
#define _GAME_LOOP_H

#include "alien.h"
#include "alien_armada.h"
#include "draw.h"
#include "i2c.h"
#include "gl.h"

void game_loop_init(void);

void reset_game_loop(void);

extern int score1;
extern int score2;
extern int high_score;
extern int game;
extern int level;
extern int num_aliens_alive;
extern int eligible_aliens[11];
extern int old_x;
extern int old_y;
extern int old_z; 

#endif

