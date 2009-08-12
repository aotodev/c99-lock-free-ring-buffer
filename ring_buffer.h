#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdbool.h>
#include <stdint.h>

#define RING_BUFFER_SIZE 4096

#ifdef __x86_64__
#define CACHE_LINE_SIZE 64
#else
#define CACHE_LINE_SIZE 32
#endif

typedef struct {
    void* data[RING_BUFFER_SIZE];
    volatile uint32_t head __attribute__((aligned(CACHE_LINE_SIZE)));
    volatile uint32_t tail __attribute__((aligned(CACHE_LINE_SIZE)));
} spsc_ring_buffer_t;

void ring_buffer_init(spsc_ring_buffer_t* rb);
bool ring_buffer_push(spsc_ring_buffer_t* rb, void* item);
bool ring_buffer_pop(spsc_ring_buffer_t* rb, void** item);

#endif // RING_BUFFER_H
