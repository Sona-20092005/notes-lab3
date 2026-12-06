#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define BUFFER_SIZE 8
#define P 3
#define C 2
#define K 10

int buffer[BUFFER_SIZE];
int in_pos = 0;
int out_pos = 0;

sem_t empty_slots;
sem_t full_slots;

pthread_mutex_t buffer_mutex;

void* producer(void* arg) {
    int id = *(int*)arg;

    for (int i = 0; i < K; i++) {

        if (sem_wait(&empty_slots) == -1) {
            printf("failed empty wait\n");
            exit(EXIT_FAILURE);
        }

        if (pthread_mutex_lock(&buffer_mutex) != 0) {
            printf("failed buffer lock\n");
            exit(EXIT_FAILURE);
        }

        int item = id * K + i + 1;

        buffer[in_pos] = item;
        in_pos = (in_pos + 1) % BUFFER_SIZE;

        printf("Producer %d produced %d\n", id, item);

        if (pthread_mutex_unlock(&buffer_mutex) != 0) {
            printf("failed buffer unlock\n");
            exit(EXIT_FAILURE);
        }

        if (sem_post(&full_slots) == -1) {
            printf("failed full post\n");
            exit(EXIT_FAILURE);
        }
    }

    return NULL;
}

void* consumer(void* arg) {
    int id = *(int*)arg;

    while (1) {

        if (sem_wait(&full_slots) == -1) {
            printf("failed full wait\n");
            exit(EXIT_FAILURE);
        }

        if (pthread_mutex_lock(&buffer_mutex) != 0) {
            printf("failed buffer lock\n");
            exit(EXIT_FAILURE);
        }

        int item = buffer[out_pos];
        out_pos = (out_pos + 1) % BUFFER_SIZE;

        if (pthread_mutex_unlock(&buffer_mutex) != 0) {
            printf("failed buffer unlock\n");
            exit(EXIT_FAILURE);
        }

        if (sem_post(&empty_slots) == -1) {
            printf("failed empty post\n");
            exit(EXIT_FAILURE);
        }

        if (item == -1) {
            break;
        }

        printf("Consumer %d consumed %d\n", id, item);
    }

    return NULL;
}

int main() {
    pthread_t producers[P];
    pthread_t consumers[C];

    int producer_ids[P];
    int consumer_ids[C];

    if (sem_init(&empty_slots, 0, BUFFER_SIZE) == -1) {
        printf("failed empty init\n");
        exit(EXIT_FAILURE);
    }

    if (sem_init(&full_slots, 0, 0) == -1) {
        printf("failed full init\n");
        exit(EXIT_FAILURE);
    }

    if (pthread_mutex_init(&buffer_mutex, NULL) != 0) {
        printf("failed mutex init\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < C; i++) {
        consumer_ids[i] = i + 1;

        if (pthread_create(&consumers[i], NULL, consumer, &consumer_ids[i]) != 0) {
            printf("failed consumer create\n");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < P; i++) {
        producer_ids[i] = i + 1;

        if (pthread_create(&producers[i], NULL, producer, &producer_ids[i]) != 0) {
            printf("failed producer create\n");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < P; i++) {
        if (pthread_join(producers[i], NULL) != 0) {
            printf("failed producer join\n");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < C; i++) {

        if (sem_wait(&empty_slots) == -1) {
            printf("failed empty wait\n");
            exit(EXIT_FAILURE);
        }

        if (pthread_mutex_lock(&buffer_mutex) != 0) {
            printf("failed buffer lock\n");
            exit(EXIT_FAILURE);
        }

        buffer[in_pos] = -1;
        in_pos = (in_pos + 1) % BUFFER_SIZE;

        if (pthread_mutex_unlock(&buffer_mutex) != 0) {
            printf("failed buffer unlock\n");
            exit(EXIT_FAILURE);
        }

        if (sem_post(&full_slots) == -1) {
            printf("failed full post\n");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < C; i++) {
        if (pthread_join(consumers[i], NULL) != 0) {
            printf("failed consumer join\n");
            exit(EXIT_FAILURE);
        }
    }

    printf("All items produced and consumed.\n");

    if (pthread_mutex_destroy(&buffer_mutex) != 0) {
        printf("failed mutex destroy\n");
        exit(EXIT_FAILURE);
    }

    if (sem_destroy(&empty_slots) == -1) {
        printf("failed empty destroy\n");
        exit(EXIT_FAILURE);
    }

    if (sem_destroy(&full_slots) == -1) {
        printf("failed full destroy\n");
        exit(EXIT_FAILURE);
    }

    return 0;
}

