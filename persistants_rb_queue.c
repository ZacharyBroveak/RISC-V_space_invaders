// Adapter: Zachary Broveak
// Referenced from https://www.geeksforgeeks.org/queue-in-c/
// Adapted from ringbuffer code as well
// C Program to demonstrate how to Implement a queue

#include <stdbool.h>
#include "printf.h"
#include "malloc.h"
#include "persistants_rb_queue.h"
#include "persistants.h"

// Function to initialize the queue
persistants_rb_queue* persistants_rb_queue_init(void) {
    persistants_rb_queue* rb_queue = malloc(sizeof(persistants_rb_queue));
    for (int i = 0; i < MAX_SIZE_PERSISTANTS; i++) {
        rb_queue->persistants[i] = NULL;
    }
    rb_queue->front = 0;
    rb_queue->rear = 0;
    rb_queue->length = 0;
    return rb_queue;
}

// Function to check if the queue is empty
bool persistants_is_empty(persistants_rb_queue* rb_queue) { return (rb_queue->front == rb_queue->rear); }

// Function to check if the queue is full
bool persistants_is_full(persistants_rb_queue* rb_queue) { return ((rb_queue->rear + 1) % MAX_SIZE_PERSISTANTS == rb_queue->front); }

// Function to add an element to the queue (Enqueue
// operation)
void persistants_enqueue(persistants_rb_queue* rb_queue, persistants_obj* persistant) {
    if (persistants_is_full(rb_queue)) {
        printf("Queue is full\n");
        return;
    }
    rb_queue->persistants[rb_queue->rear] = persistant;
    rb_queue->rear = (rb_queue->rear + 1) % MAX_SIZE_PERSISTANTS;
    rb_queue->length++;
}

// Function to remove an element from the queue (Dequeue
// operation)
persistants_obj* persistants_dequeue(persistants_rb_queue* rb_queue) {
    if (persistants_is_empty(rb_queue)) {
        printf("Queue is empty\n");
        return NULL;
    }
    persistants_obj* front_persistant = rb_queue->persistants[rb_queue->front];
    rb_queue->front = (rb_queue->front + 1) % MAX_SIZE_PERSISTANTS;
    rb_queue->length--;
    return front_persistant;
}

// Function to get the element at the front of the queue
// (Peek operation)
persistants_obj* persistants_peek(persistants_rb_queue* rb_queue) {
    if (persistants_is_empty(rb_queue)) {
        printf("Queue is empty\n");
        return NULL; // return some default value or handle
                   // error differently
    }
    return rb_queue->persistants[rb_queue->front + 1];
}
