#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define N 4
#define M 1000000

long long counter = 0;
pthread_spinlock_t spinlock;

void* increment(void* arg) {

    for (int i = 0; i < M; i++) {
        if (pthread_spin_lock(&spinlock) != 0) {
            printf("failed lock");
            exit(EXIT_FAILURE);
        }

        counter++;

        if (pthread_spin_unlock(&spinlock) != 0) {
            printf("failed unlock");
            exit(EXIT_FAILURE);
        }
    }

    return NULL;
}

int main() {
    pthread_t threads[N];

    if (pthread_spin_init(&spinlock, PTHREAD_PROCESS_PRIVATE) != 0) {
        printf("failed init");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < N; i++) {
        if (pthread_create(&threads[i], NULL, increment, NULL) != 0) {
            printf("failed create");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < N; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            printf("failed join");
            exit(EXIT_FAILURE);
        }
    }

    printf("Expected value: %lld\n", (long long)N * M);
    printf("Actual value: %lld\n", counter);

    if (pthread_spin_destroy(&spinlock) != 0) {
        printf("failed destroy");
        exit(EXIT_FAILURE);
    }

    return 0;
}

