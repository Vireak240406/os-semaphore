/*
 * Problem 1 - WITHOUT Semaphore (shows the PROBLEM)
 * Multiple producers, one consumer - NO protection
 * 
 * PROBLEM: Producers can interrupt each other mid-pair,
 * causing P1 and P2 to NOT be consecutive in the buffer!
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define BUFFER_SIZE 100
#define NUM_PRODUCERS 3
#define PAIRS_PER_PRODUCER 5

int buffer[BUFFER_SIZE];
int in = 0;   // producer writes here
int out = 0;  // consumer reads here
int count = 0;

// ❌ NO semaphores — race condition possible!

void* producer(void* arg) {
    int id = *(int*)arg;
    for (int i = 0; i < PAIRS_PER_PRODUCER; i++) {
        int P1 = id * 100 + i * 2;
        int P2 = id * 100 + i * 2 + 1;

        // ❌ No mutex: another producer can interrupt between P1 and P2!
        if (count + 2 <= BUFFER_SIZE) {
            // Simulate delay between placing P1 and P2
            buffer[in % BUFFER_SIZE] = P1;
            in++;
            count++;
            printf("[Producer %d] Placed P1=%d at slot %d  (count=%d)\n", id, P1, (in-1)%BUFFER_SIZE, count);

            usleep(1000); // small delay — another producer can sneak in here!

            buffer[in % BUFFER_SIZE] = P2;
            in++;
            count++;
            printf("[Producer %d] Placed P2=%d at slot %d  (count=%d)\n", id, P2, (in-1)%BUFFER_SIZE, count);
        } else {
            printf("[Producer %d] Buffer FULL! Dropping pair.\n", id);
        }
    }
    return NULL;
}

void* consumer(void* arg) {
    int pairs_consumed = 0;
    int total_pairs = NUM_PRODUCERS * PAIRS_PER_PRODUCER;

    while (pairs_consumed < total_pairs) {
        if (count >= 2) {
            int p1 = buffer[out % BUFFER_SIZE]; out++; count--;
            int p2 = buffer[out % BUFFER_SIZE]; out++; count--;

            // Check if pair is consecutive (P2 = P1 + 1)
            if (p2 == p1 + 1) {
                printf("[Consumer] ✅ Valid pair: P1=%d, P2=%d\n", p1, p2);
            } else {
                printf("[Consumer] ❌ BROKEN pair: P1=%d, P2=%d (NOT consecutive!)\n", p1, p2);
            }
            pairs_consumed++;
        } else {
            usleep(500);
        }
    }
    return NULL;
}

int main() {
    printf("=== Problem 1: WITHOUT Semaphore (Race Condition Demo) ===\n\n");

    pthread_t prod_threads[NUM_PRODUCERS];
    pthread_t cons_thread;
    int ids[NUM_PRODUCERS];

    pthread_create(&cons_thread, NULL, consumer, NULL);
    for (int i = 0; i < NUM_PRODUCERS; i++) {
        ids[i] = i + 1;
        pthread_create(&prod_threads[i], NULL, producer, &ids[i]);
    }

    for (int i = 0; i < NUM_PRODUCERS; i++)
        pthread_join(prod_threads[i], NULL);
    pthread_join(cons_thread, NULL);

    printf("\n=== Done! Notice any BROKEN pairs above? That's the problem! ===\n");
    return 0;
}