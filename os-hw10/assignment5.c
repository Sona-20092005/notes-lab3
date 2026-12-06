#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 10
#define K 3

sem_t printers;
pthread_mutex_t counter_mutex;

int active = 0;
int max_active = 0;

void* print_job(void* arg) {
    int id = *(int*)arg;

    if (sem_wait(&printers) == -1) {
        printf("failed printer wait\n");
        exit(EXIT_FAILURE);
    }

    if (pthread_mutex_lock(&counter_mutex) != 0) {
        printf("failed counter lock\n");
        exit(EXIT_FAILURE);
    }

    active++;

    if (active > max_active) {
        max_active = active;
    }

    printf("Thread %d is printing. Active printers: %d\n", id, active);

    if (pthread_mutex_unlock(&counter_mutex) != 0) {
        printf("failed counter unlock\n");
        exit(EXIT_FAILURE);
    }

    usleep(500000);

    if (pthread_mutex_lock(&counter_mutex) != 0) {
        printf("failed counter lock\n");
        exit(EXIT_FAILURE);
    }

    active--;

    printf("Thread %d finished printing. Active printers: %d\n", id, active);

    if (pthread_mutex_unlock(&counter_mutex) != 0) {
        printf("failed counter unlock\n");
        exit(EXIT_FAILURE);
    }

    if (sem_post(&printers) == -1) {
        printf("failed printer post\n");
        exit(EXIT_FAILURE);
    }

    return NULL;
}

int main() {
    pthread_t threads[N];
    int ids[N];

    if (sem_init(&printers, 0, K) == -1) {
        printf("failed printer init\n");
        exit(EXIT_FAILURE);
    }

    if (pthread_mutex_init(&counter_mutex, NULL) != 0) {
        printf("failed mutex init\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < N; i++) {
        ids[i] = i + 1;

        if (pthread_create(&threads[i], NULL, print_job, &ids[i]) != 0) {
            printf("failed thread create\n");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < N; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            printf("failed thread join\n");
            exit(EXIT_FAILURE);
        }
    }

    printf("\nAll print jobs finished.\n");
    printf("Maximum simultaneous printers used: %d\n", max_active);

    if (pthread_mutex_destroy(&counter_mutex) != 0) {
        printf("failed mutex destroy\n");
        exit(EXIT_FAILURE);
    }

    if (sem_destroy(&printers) == -1) {
        printf("failed printer destroy\n");
        exit(EXIT_FAILURE);
    }

    return 0;
}
