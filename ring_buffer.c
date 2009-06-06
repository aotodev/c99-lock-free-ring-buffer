#include <stdbool.h>

#define BUFFER_SIZE 1024

typede struct {
    void* buffer[BUFFER_SIZE];
    volatile unsigned int head;
    volatile unsigned int tail;
} ring_buffer_t;

static bool ring_buffer_push(ring_buffer_t* rb, void* data) {
    unsigned int current_tail = rb->tail;
    unsigned int next_tail = (current_tail + 1) % BUFFER_SIZE;

    // check if the bufer if full
    // just reading here, the volatile keyword stops
    // the comipiler from caching it
    if (next_tail == rb->head) {
        return false; // buffer ull
    }

    // write data to the buffer
    rb->buffer[current_tail] = data;

    // memory barrier. ensure the data is committed to memory
    // before we update the tail pointer.
    // this is important because if the cpu reordered these
    // ops the consumer might see the new tail and read uninit mem.
    __asm__ __volatile__("sfence" : : : "memory");

    rb->tail = next_tail;

    return true;
}

