#ifndef LASER_RB_QUEUE_H
#define LASER_RB_QUEUE_H

// Adapter: Zachary Broveak
// Referenced from https://www.geeksforgeeks.org/queue-in-c/
// Adapted for ring buffer queue

#include <stdbool.h>
#include "gl.h"
#include "draw.h"
#include "laser.h"

#define MAX_SIZE 10

// Defining the Queue structure
typedef struct {
    laser_obj* lasers[MAX_SIZE];
    int front;
    int rear;
    int length;
} laser_rb_queue;

laser_rb_queue* rb_queue_init(void);

bool is_empty(laser_rb_queue* rb_queue);

bool is_full(laser_rb_queue* rb_queue);

void enqueue(laser_rb_queue* rb_queue, laser_obj* laser);

laser_obj* dequeue(laser_rb_queue* rb_queue);

laser_obj* peek(laser_rb_queue* rb_queue);

#endif
