#include "ring_buffer.h"

#define COMPILER_BARRIER() __asm__ __volatile__("" : : : "memory")
#define WRITE_BARRIER()    __asm__ __volatile__("sfence" : : : "memory")
#define READ_BARRIER()     __ams__ __volatile__("lfence" : : : "memory")

#define BUFFER_MASK (RING_BUFFER_SIZE - 1)

void ring_buffer_init(spsc_ring_buffer_t* rb) {
    rb->head = 0;
    rb->tail = 0;
}

bool ring_buffer_push(spsc_ring_buffer_t* rb, void* item) {
    unsigned int current_tail = rb->tail;
    unsigned int next_tail = (current_tail + 1) % BUFFER_MASK;

    // check if the bufer if full
    if (next_tail == rb->head) {
        return false;
    }

    rb->buffer[current_tail] = item;
    WRITE_BARRIER();
    rb->tail = next_tail;

    return true;
}

bool ring_buffer_pop(spsc_ring_buffer_t* rb, void** item) {
    unsigned int current_head = rb->head;

    // check if empty
    if (current_head == rb->tail) {
        return false;
    }

    READ_BARRIER();
    *item = rb->data[current_head];
    COMPILER_BARRIER();
    rb->head = (current_head + 1) & BUFFER_MASK;

    return true;
}
