// Adapter: Zachary Broveak
// Referenced from https://www.geeksforgeeks.org/queue-in-c/
// Adapted from ringbuffer code as well
// C Program to demonstrate how to Implement a queue
#include <stdbool.h>
#include "laser_rb_queue.h"
#include "printf.h"
#include "malloc.h"

// Function to initialize the queue
laser_rb_queue* rb_queue_init(void) {
    laser_rb_queue* rb_queue = malloc(sizeof(laser_rb_queue));
    for (int i = 0; i < MAX_SIZE; i++) {
        rb_queue->lasers[i] = NULL;
    }
    rb_queue->front = 0;
    rb_queue->rear = 0;
    rb_queue->length = 0;
    return rb_queue;
}

// Function to check if the queue is empty
bool is_empty(laser_rb_queue* rb_queue) { return (rb_queue->front == rb_queue->rear); }

// Function to check if the queue is full
bool is_full(laser_rb_queue* rb_queue) { return ((rb_queue->rear + 1) % MAX_SIZE == rb_queue->front); }

// Function to add an element to the queue (Enqueue
// operation)
void enqueue(laser_rb_queue* rb_queue, laser_obj* laser) {
    if (is_full(rb_queue)) {
        printf("Queue is full\n");
        return;
    }
    rb_queue->lasers[rb_queue->rear] = laser;
    rb_queue->rear = (rb_queue->rear + 1) % MAX_SIZE;
    rb_queue->length++;
}

// Function to remove an element from the queue (Dequeue
// operation)
laser_obj* dequeue(laser_rb_queue* rb_queue) {
    if (is_empty(rb_queue)) {
        printf("Queue is empty\n");
        return NULL;
    }
    laser_obj* front_laser = rb_queue->lasers[rb_queue->front];
    rb_queue->front = (rb_queue->front + 1) % MAX_SIZE;
    rb_queue->length--;
    return front_laser;
}

// Function to get the element at the front of the queue
// (Peek operation)
laser_obj* peek(laser_rb_queue* rb_queue) {
    if (is_empty(rb_queue)) {
        printf("Queue is empty\n");
        return NULL; // return some default value or handle
                   // error differently
    }
    return rb_queue->lasers[rb_queue->front + 1];
}
