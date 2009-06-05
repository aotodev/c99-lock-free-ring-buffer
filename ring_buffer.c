#include <stdbool.h>

#define BUFFER_SIZE 1024

typede struct {
    void* buffer[BUFFER_SIZE];
    volatile unsigned int head;
    volatile unsigned int tail;
} ring_buffer_t;

