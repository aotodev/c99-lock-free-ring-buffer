#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdbool.h>

#ifndef RING_BUFFER_SIZE
#define RING_BUFFER_SIZE 4096
#endif

typedef struct {
    void* data[RING_BUFFER_SIZE];
    volatile unsigned int head;
    volatile unsigned int tail;
} spsc_ring_buffer_t;

void ring_buffer_init(spsc_ring_buffer_t* rb);
bool ring_buffer_push(spsc_ring_buffer_t* rb, void* item);
bool ring_buffer_pop(spsc_ring_buffer_t* rb, void** item);

#endif // RING_BUFFER_H
