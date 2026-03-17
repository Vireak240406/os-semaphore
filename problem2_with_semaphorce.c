/*
 * Problem 2 - WITH Semaphore (SOLUTION)
 * 3 processes print HELLO exactly once, in correct order.
 *
 * Semaphores and initial values:
 *   a = 1  → Process 1 can start immediately
 *   b = 0  → Process 2 waits until Process 1 signals (after HE)
 *   c = 0  → Process 3 waits until Process 2 signals (after L)
 *
 * Flow: P1 prints H,E → signal(b) → P2 prints L → signal(c) → P3 prints L,O
 */

#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

// ✅ Semaphores
sem_t a;  // initial = 1 (P1 starts first)
sem_t b;  // initial = 0 (P2 waits for P1)
sem_t c;  // initial = 0 (P3 waits for P2)

void* process1(void* arg) {
    wait:
    sem_wait(&a);       // wait(a) — P1 gets the go signal

    printf("H");        // print H
    fflush(stdout);
    printf("E");        // print E
    fflush(stdout);

    sem_post(&b);       // signal(b) — tell P2 it's its turn
    // P1 is done (runs only once — no goto in solution)
    return NULL;
}

void* process2(void* arg) {
    wait:
    sem_wait(&b);       // wait(b) — wait for P1 to finish HE

    printf("L");        // print first L
    fflush(stdout);

    sem_post(&c);       // signal(c) — tell P3 it's its turn
    return NULL;
}

void* process3(void* arg) {
    wait:
    sem_wait(&c);       // wait(c) — wait for P2 to finish L

    printf("L");        // print second L
    fflush(stdout);
    printf("O");        // print O
    fflush(stdout);

    // Done! HELLO is complete.
    return NULL;
}

int main() {
    printf("=== Problem 2: WITH Semaphore (Solution) ===\n");
    printf("Semaphores: a=1, b=0, c=0\n");
    printf("Output: ");
    fflush(stdout);

    // Initialize semaphores
    sem_init(&a, 0, 1);  // a = 1
    sem_init(&b, 0, 0);  // b = 0
    sem_init(&c, 0, 0);  // c = 0

    pthread_t t1, t2, t3;
    pthread_create(&t1, NULL, process1, NULL);
    pthread_create(&t2, NULL, process2, NULL);
    pthread_create(&t3, NULL, process3, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    printf("\n\n✅ Always prints HELLO exactly once, in correct order!\n");

    sem_destroy(&a);
    sem_destroy(&b);
    sem_destroy(&c);

    return 0;
}