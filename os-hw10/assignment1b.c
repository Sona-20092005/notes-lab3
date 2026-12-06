#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define N 4
#define M 1000000

long long counter = 0;
pthread_mutex_t mutex;

void* increment(void* arg) {

    for (int i = 0; i < M; i++) {
        if (pthread_mutex_lock(&mutex) != 0) {
            printf("failed lock");
            exit(EXIT_FAILURE);
        }

        counter++;

        if (pthread_mutex_unlock(&mutex) != 0) {
            printf("failed unlock");
            exit(EXIT_FAILURE);
        }
    }

    return NULL;
}

int main() {
    pthread_t threads[N];

    if (pthread_mutex_init(&mutex, NULL) != 0) {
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

    if (pthread_mutex_destroy(&mutex) != 0) {
        printf("failed destroy");
        exit(EXIT_FAILURE);
    }

    return 0;
}

