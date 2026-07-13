#ifndef PERSISTANTS_RB_QUEUE_H
#define PERSISTANTS_RB_QUEUE_H

// Adapter: Zachary Broveak
// Referenced from https://www.geeksforgeeks.org/queue-in-c/
// Adapted for ring buffer queue

#include <stdbool.h>
#include "gl.h"
#include "draw.h"
#include "persistants.h"

#define MAX_SIZE_PERSISTANTS 20

// Defining the Queue structure
typedef struct {
    persistants_obj* persistants[MAX_SIZE_PERSISTANTS];
    int front;
    int rear;
    int length;
} persistants_rb_queue;

persistants_rb_queue* persistants_rb_queue_init(void);

bool persistants_is_empty(persistants_rb_queue* rb_queue);

bool persistants_is_full(persistants_rb_queue* rb_queue);

void persistants_enqueue(persistants_rb_queue* rb_queue, persistants_obj* persistant);

persistants_obj* persistants_dequeue(persistants_rb_queue* rb_queue);

persistants_obj* persistants_peek(persistants_rb_queue* rb_queue);

#endif
