#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define N 4
#define M 1000000

long long counter = 0;

void* increment(void* arg) {

    for (int i = 0; i < M; i++) {
        counter++;
    }

    return NULL;
}

int main() {
    pthread_t threads[N];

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

    return 0;
}

