// Authors: Zachary Broveak and Derek Maeshiro
// The draw header file is a significant file as it stores many of the
// useful constants and structs that direct the game logic flow as well
// as the information required to utilize an all purpose draw function
#ifndef DRAW_H
#define DRAW_H

#include <stdint.h>
#include "fb.h"
#include "gl.h"

typedef enum {
    SPACESHIP,
    TOP_ALIEN_ONE,
    TOP_ALIEN_TWO,
    MIDDLE_ALIEN_ONE,
    MIDDLE_ALIEN_TWO,
    BOTTOM_ALIEN_ONE,
    BOTTOM_ALIEN_TWO,
    MYSTERY_SHIP,
    SPACESHIP_LASER_OFFSCREEN,
    ALIEN_EXPLOSION,
    SPACESHIP_LASER,
    ALIEN_LASER,
    LASER_COLLISION,
    ALIEN_LASER_OFFSCREEN,
    SPACESHIP_EXPLOSION,
    HYPE_107E,
    SHIELD_PRESTINE,
    SHIELD_FIRST_DAMAGE,
    SHIELD_SECOND_DAMAGE,
    SHIELD_THIRD_DAMAGE,
    PLUS_100,
    PLUS_107
} draw_type_t;

typedef enum {
    MOVE_ONE,
    MOVE_TWO
} move_type_t;

typedef enum {
    DOWN,
    UP,
    LEFT,
    RIGHT,
    NONE
} direction_type_t;


#define SPACESHIP_BITMAP_LENGTH 40
#define TOP_ALIEN_BITMAP_LENGTH 40
#define MIDDLE_ALIEN_BITMAP_LENGTH 40
#define BOTTOM_ALIEN_BITMAP_LENGTH 40
#define MYSTERY_SHIP_BITMAP_LENGTH 42
#define SPACESHIP_LASER_OFFSCREEN_BITMAP_LENGTH 40
#define ALIEN_EXPLOSION_BITMAP_LENGTH 40
#define SPACESHIP_LASER_BITMAP_LENGTH 3
#define ALIEN_LASER_BITMAP_LENGTH 6
#define LASER_COLLISION_BITMAP_LENGTH 24
#define ALIEN_LASER_OFFSCREEN_BITMAP_LENGTH 40
#define SPACESHIP_EXPLOSION_BITMAP_LENGTH 40
#define HYPE_107E_BITMAP_LENGTH 42
#define SHIELD_BITMAP_LENGTH 128
#define PLUS_100_BITMAP_LENGTH 42
#define PLUS_107_BITMAP_LENGTH 42

#define SPACESHIP_WIDTH 20
#define SPACESHIP_HEIGHT 16
#define TOP_ALIEN_WIDTH 20
#define TOP_ALIEN_HEIGHT 16
#define MIDDLE_ALIEN_WIDTH 20
#define MIDDLE_ALIEN_HEIGHT 16
#define BOTTOM_ALIEN_WIDTH 20
#define BOTTOM_ALIEN_HEIGHT 16
#define SHIELD_WIDTH 32
#define SHIELD_HEIGHT 32
#define MYSTERY_SHIP_WIDTH 28
#define MYSTERY_SHIP_HEIGHT 12
#define SPACESHIP_LASER_OFFSCREEN_WIDTH 20
#define SPACESHIP_LASER_OFFSCREEN_HEIGHT 16
#define ALIEN_EXPLOSION_WIDTH 20
#define ALIEN_EXPLOSION_HEIGHT 16
#define SPACESHIP_LASER_WIDTH 3
#define SPACESHIP_LASER_HEIGHT 8
#define ALIEN_LASER_WIDTH 3
#define ALIEN_LASER_HEIGHT 16
#define LASER_COLLISION_WIDTH 12
#define LASER_COLLISION_HEIGHT 16
#define ALIEN_LASER_OFFSCREEN_WIDTH 20
#define ALIEN_LASER_OFFSCREEN_HEIGHT 16
#define SPACESHIP_EXPLOSION_WIDTH 20
#define SPACESHIP_EXPLOSION_HEIGHT 16
#define HYPE_107E_WIDTH 28
#define HYPE_107E_HEIGHT 12
#define SHIELD_WIDTH 32
#define SHIELD_HEIGHT 32
#define PLUS_100_WIDTH 28
#define PLUS_100_HEIGHT 12
#define PLUS_107_WIDTH 28
#define PLUS_107_HEIGHT 12

/*** bitmap structs ***/
// spaceship
typedef struct {
    int height;
    int width;
    int bitmap[SPACESHIP_BITMAP_LENGTH];
} spaceship_bitmap;

// top_alien
typedef struct {
    int height;
    int width;
    int bitmap[TOP_ALIEN_BITMAP_LENGTH];
} top_alien_bitmap;

// middle_alien
typedef struct {
    int height;
    int width;
    int bitmap[MIDDLE_ALIEN_BITMAP_LENGTH];
} middle_alien_bitmap;

// bottom_alien
typedef struct {
    int height;
    int width;
    int bitmap[BOTTOM_ALIEN_BITMAP_LENGTH];
} bottom_alien_bitmap;

// mystery ship
typedef struct {
    int height;
    int width;
    int bitmap[MYSTERY_SHIP_BITMAP_LENGTH];
} mystery_ship_bitmap;

// spaceship laser offscreen explosion
typedef struct {
    int height;
    int width;
    int bitmap[SPACESHIP_LASER_OFFSCREEN_BITMAP_LENGTH];
} spaceship_laser_offscreen_bitmap;

// alien explosion
typedef struct {
    int height;
    int width;
    int bitmap[ALIEN_EXPLOSION_BITMAP_LENGTH];
} alien_explosion_bitmap;

// spaceship laser 
typedef struct {
    int height;
    int width;
    int bitmap[SPACESHIP_LASER_BITMAP_LENGTH];
} spaceship_laser_bitmap;

// spaceship laser
typedef struct {
    int height;
    int width;
    int bitmap[ALIEN_LASER_BITMAP_LENGTH];
} alien_laser_bitmap;

// laser collision
typedef struct {
    int height;
    int width;
    int bitmap[LASER_COLLISION_BITMAP_LENGTH];
} laser_collision_bitmap;
/* new */
// alien laser offscreen explosion
typedef struct {
    int height;
    int width;
    int bitmap[ALIEN_LASER_OFFSCREEN_BITMAP_LENGTH];
} alien_laser_offscreen_bitmap;

// spaceship explosion
typedef struct {
    int height;
    int width;
    int bitmap[SPACESHIP_EXPLOSION_BITMAP_LENGTH];
} spaceship_explosion_bitmap;

typedef struct {
    int height;
    int width;
    int bitmap[HYPE_107E_BITMAP_LENGTH];
} hype_107e_bitmap;

typedef struct {
    int height;
    int width;
    int bitmap[SHIELD_BITMAP_LENGTH];
} shield_prestine_bitmap;

typedef struct {
    int height;
    int width;
    int bitmap[SHIELD_BITMAP_LENGTH];
} shield_first_damage_bitmap;

typedef struct {
    int height;
    int width;
    int bitmap[SHIELD_BITMAP_LENGTH];
} shield_second_damage_bitmap;

typedef struct {
    int height;
    int width;
    int bitmap[SHIELD_BITMAP_LENGTH];
} shield_third_damage_bitmap;

typedef struct {
    int height;
    int width;
    int bitmap[PLUS_100_BITMAP_LENGTH];
} plus_100_bitmap;

typedef struct {
    int height;
    int width;
    int bitmap[PLUS_107_BITMAP_LENGTH];
} plus_107_bitmap;

/*** declaring objects from struct ***/
extern spaceship_bitmap spaceship;
extern top_alien_bitmap top_alien_one;
extern middle_alien_bitmap middle_alien_one;
extern bottom_alien_bitmap bottom_alien_one;
extern top_alien_bitmap top_alien_two;
extern middle_alien_bitmap middle_alien_two;
extern bottom_alien_bitmap bottom_alien_two;
extern mystery_ship_bitmap mystery_ship;
extern spaceship_laser_offscreen_bitmap spaceship_laser_offscreen;
extern alien_explosion_bitmap alien_explosion;
extern spaceship_laser_bitmap spaceship_laser;
extern alien_laser_bitmap alien_laser;
extern laser_collision_bitmap laser_collision;
extern alien_laser_offscreen_bitmap alien_laser_offscreen;
extern spaceship_explosion_bitmap spaceship_explosion;
extern shield_prestine_bitmap shield_prestine;
extern shield_first_damage_bitmap shield_first_damage;
extern shield_second_damage_bitmap shield_second_damage;
extern shield_third_damage_bitmap shield_third_damage;
extern plus_100_bitmap plus_100;
extern plus_107_bitmap plus_107;

/*** functions ***/
void draw(int x, int y, draw_type_t type, color_t color);

void gl_clear_game(int x, int y, int width, int height, color_t c);

/* draw start and end screens */
void draw_start_screen(void);

#endif
