/*
 * Problem 2 - WITHOUT Semaphore (shows the PROBLEM)
 * 3 processes try to print HELLO but without semaphores,
 * output order is random — could be LOHEH, LLOHE, etc.
 */

#include <stdio.h>
#include <pthread.h>
#include <unistd.h>

// ❌ No semaphores — all 3 processes run freely

void* process1(void* arg) {
    // Supposed to print H then E
    printf("H");
    fflush(stdout);
    usleep(1000); // another process can jump in here!
    printf("E");
    fflush(stdout);
    return NULL;
}

void* process2(void* arg) {
    // Supposed to print L (first L)
    printf("L");
    fflush(stdout);
    return NULL;
}

void* process3(void* arg) {
    // Supposed to print L then O
    printf("L");
    fflush(stdout);
    usleep(500);
    printf("O");
    fflush(stdout);
    return NULL;
}

int main() {
    printf("=== Problem 2: WITHOUT Semaphore ===\n");
    printf("Expected output: HELLO\n");
    printf("Actual output:   ");
    fflush(stdout);

    pthread_t t1, t2, t3;
    pthread_create(&t1, NULL, process1, NULL);
    pthread_create(&t2, NULL, process2, NULL);
    pthread_create(&t3, NULL, process3, NULL);

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_join(t3, NULL);

    printf("\n\n❌ Output is NOT guaranteed to be HELLO!\n");
    printf("=== Run multiple times to see different orders ===\n");
    return 0;
}