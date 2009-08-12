#include "ring_buffer.h"

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

#define TEST_ITERATIONS 10000 // 10k

spsc_ring_buffer_t g_rb;

void* producer_thread(void* arg) {
    (void)arg;
    return NULL;
}

void* consumer_thread(void* arg) {
    (void)arg;
    return NULL;
}

int main(void) {
    printf("initializing lock-free ring buffer...\n");
    ring_buffer_init(&g_rb);
    return 0;
}
