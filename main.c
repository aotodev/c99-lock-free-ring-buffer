#include "ring_buffer.h"

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

#define TEST_ITERATIONS 10000 // 10k

spsc_ring_buffer_t g_rb;

void* producer_thread(void* arg) {
    (void)arg;
    for (uintptr_t i = 1; i <= TEST_ITERATIONS; i++) {
        // spin-wait (busy loop) until there is space
        while (!ring_buffer_push(&g_rb, (void*)i)) {
            //in a ral app we migh yiled the cpu here
            // but for a pure throughput test we spin
            // as fast as possible
        }
    }
    return NULL;
}

void* consumer_thread(void* arg) {
    (void)arg;
    uintptr_t expected_value = 1;
    void* popped_item;

    while (expected_value <= TEST_ITERATIONS) {
        // spkin-wait unit data is available
        if (ring_buffer_pop(&g_rb, &popped_item)) {

            uintptr_t actual_value = (uintptr_t)popped_item;

            // correctness test: if the lock-free logic
            // fails, this will fail too
            if (actual_value != expected_value) {
                printf("fail: race condition. Expected %lu, got %lu\n",
                    (unsigned long)expected_value,
                    (unsigned long)actual_value);
                exit(1);
            }
            expected_value++;
        }
    }
    return NULL;
}

int main(void) {
    pthread_t producer, consumer;

    printf("initializing lock-free ring buffer...\n");
    ring_buffer_init(&g_rb);

    printf("starting test: %d iterations...\n", TEST_ITERATIONS);

    pthread_create(&consumer, NULL, consumer_thread, NULL);
    pthread_create(&producer, NULL, producer_thread, NULL);

    pthread_join(producer, NULL);
    pthread_join(consumer, NULL);

    printf("SUCCESS: No race conditions detected\n");
    return 0;
}
