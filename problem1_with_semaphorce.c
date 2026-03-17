/*
 * Problem 1 - WITH Semaphore (SOLUTION)
 * Multiple producers, one consumer - PROTECTED with semaphores
 *
 * Semaphores:
 *   empty  = 100  (how many empty slots in buffer)
 *   full   = 0    (how many particles are in buffer)
 *   mutex  = 1    (ensures producer places P1+P2 together without interruption)
 */

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 100
#define NUM_PRODUCERS 3
#define PAIRS_PER_PRODUCER 5

int buffer[BUFFER_SIZE];
int in = 0;
int out = 0;

// ✅ Semaphores
sem_t empty;  // initial = 100 (free slots)
sem_t full;   // initial = 0   (filled slots)
sem_t mutex;  // initial = 1   (mutual exclusion for producers)

void* producer(void* arg) {
    int id = *(int*)arg;
    for (int i = 0; i < PAIRS_PER_PRODUCER; i++) {
        int P1 = id * 100 + i * 2;
        int P2 = id * 100 + i * 2 + 1;

        // Wait for 2 empty slots
        sem_wait(&empty);
        sem_wait(&empty);

        // Lock: only one producer places a pair at a time
        sem_wait(&mutex);

        buffer[in % BUFFER_SIZE] = P1;
        in++;
        printf("[Producer %d] Placed P1=%d at slot %d\n", id, P1, (in-1) % BUFFER_SIZE);

        usleep(1000); // Even with delay, mutex protects us!

        buffer[in % BUFFER_SIZE] = P2;
        in++;
        printf("[Producer %d] Placed P2=%d at slot %d\n", id, P2, (in-1) % BUFFER_SIZE);

        // Unlock
        sem_post(&mutex);

        // Signal 2 items added
        sem_post(&full);
        sem_post(&full);
    }
    return NULL;
}

void* consumer(void* arg) {
    int total_pairs = NUM_PRODUCERS * PAIRS_PER_PRODUCER;

    for (int i = 0; i < total_pairs; i++) {
        // Wait until at least 2 particles are in buffer
        sem_wait(&full);
        sem_wait(&full);

        int p1 = buffer[out % BUFFER_SIZE]; out++;
        int p2 = buffer[out % BUFFER_SIZE]; out++;

        // Signal 2 slots freed
        sem_post(&empty);
        sem_post(&empty);

        // Verify pair is consecutive
        if (p2 == p1 + 1) {
            printf("[Consumer] ✅ Valid pair: P1=%d, P2=%d\n", p1, p2);
        } else {
            printf("[Consumer] ❌ BROKEN pair: P1=%d, P2=%d\n", p1, p2);
        }
    }
    return NULL;
}

int main() {
    printf("=== Problem 1: WITH Semaphore (Solution) ===\n");
    printf("Semaphores: empty=100, full=0, mutex=1\n\n");

    sem_init(&empty, 0, BUFFER_SIZE);
    sem_init(&full,  0, 0);
    sem_init(&mutex, 0, 1);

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

    sem_destroy(&empty);
    sem_destroy(&full);
    sem_destroy(&mutex);

    printf("\n=== Done! All pairs are valid and consecutive! ===\n");
    return 0;
}