#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define N 10

sem_t semA;
sem_t semB;
sem_t semC;

void* thread_A(void* arg) {
    for (int i = 0; i < N; i++) {

        if (sem_wait(&semA) == -1) {
            printf("failed semA wait\n");
            exit(EXIT_FAILURE);
        }

        printf("A %d\n", i);

        if (sem_post(&semB) == -1) {
            printf("failed semB post\n");
            exit(EXIT_FAILURE);
        }
    }

    return NULL;
}

void* thread_B(void* arg) {
    for (int i = 0; i < N; i++) {

        if (sem_wait(&semB) == -1) {
            printf("failed semB wait\n");
            exit(EXIT_FAILURE);
        }

        printf("B %d\n", i);

        if (sem_post(&semC) == -1) {
            printf("failed semC post\n");
            exit(EXIT_FAILURE);
        }
    }

    return NULL;
}

void* thread_C(void* arg) {
    for (int i = 0; i < N; i++) {

        if (sem_wait(&semC) == -1) {
            printf("failed semC wait\n");
            exit(EXIT_FAILURE);
        }

        printf("C %d\n", i);

        if (sem_post(&semA) == -1) {
            printf("failed semA post\n");
            exit(EXIT_FAILURE);
        }
    }

    return NULL;
}

int main() {
    pthread_t A, B, C;

    if (sem_init(&semA, 0, 1) == -1) {
        printf("failed semA init\n");
        exit(EXIT_FAILURE);
    }

    if (sem_init(&semB, 0, 0) == -1) {
        printf("failed semB init\n");
        exit(EXIT_FAILURE);
    }

    if (sem_init(&semC, 0, 0) == -1) {
        printf("failed semC init\n");
        exit(EXIT_FAILURE);
    }

    if (pthread_create(&A, NULL, thread_A, NULL) != 0) {
        printf("failed thread A create\n");
        exit(EXIT_FAILURE);
    }

    if (pthread_create(&B, NULL, thread_B, NULL) != 0) {
        printf("failed thread B create\n");
        exit(EXIT_FAILURE);
    }

    if (pthread_create(&C, NULL, thread_C, NULL) != 0) {
        printf("failed thread C create\n");
        exit(EXIT_FAILURE);
    }

    if (pthread_join(A, NULL) != 0) {
        printf("failed thread A join\n");
        exit(EXIT_FAILURE);
    }

    if (pthread_join(B, NULL) != 0) {
        printf("failed thread B join\n");
        exit(EXIT_FAILURE);
    }

    if (pthread_join(C, NULL) != 0) {
        printf("failed thread C join\n");
        exit(EXIT_FAILURE);
    }

    printf("All threads finished.\n");

    if (sem_destroy(&semA) == -1) {
        printf("failed semA destroy\n");
        exit(EXIT_FAILURE);
    }

    if (sem_destroy(&semB) == -1) {
        printf("failed semB destroy\n");
        exit(EXIT_FAILURE);
    }

    if (sem_destroy(&semC) == -1) {
        printf("failed semC destroy\n");
        exit(EXIT_FAILURE);
    }

    return 0;
}

