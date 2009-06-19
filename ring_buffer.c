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

bool ring_buffer_pop(ring_buffer_t* rb, void** item) {
    unsigned int current_head = rb->head;

    // check if empty
    if (current_head == rb->tail) {
        return false; // buffer is empty
    }

    // read barrier. ensure we we don't read the data array
    // before we've successfully read the updated tail pointer.
    __asm__ __volatile__("lfence" : : : "memory");

    // read data
    *item = rb->data[current_head];

    // compiler barrier. ensure we finish reading the data before
    // update the head. this barrier ensure the compiler does not
    // reorder the ops.
    __asm__ __volatile__("" : : : "memory");

    rb->head = (current_head + 1) & BUFFER_MASK;

    return true;
}
