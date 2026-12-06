#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define N 5
#define M 1000

long long balance = 0;

pthread_mutex_t mutex;
pthread_spinlock_t spinlock;

int use_spinlock;
int long_section;

void* deposit(void* arg) {
    for (int i = 0; i < M; i++) {

        if (use_spinlock) {
            if (pthread_spin_lock(&spinlock) != 0) {
                printf("failed spin lock");
                exit(EXIT_FAILURE);
            }
        }
        else {
            if (pthread_mutex_lock(&mutex) != 0) {
                printf("failed mutex lock");
                exit(EXIT_FAILURE);
            }
        }

        balance++;

        if (long_section) {
            usleep(100);
        }

        if (use_spinlock) {
            if (pthread_spin_unlock(&spinlock) != 0) {
                printf("failed spin unlock");
                exit(EXIT_FAILURE);
            }
        }
        else {
            if (pthread_mutex_unlock(&mutex) != 0) {
                printf("failed mutex unlock");
                exit(EXIT_FAILURE);
            }
        }
    }

    return NULL;
}

void* withdraw(void* arg) {
    for (int i = 0; i < M; i++) {

        if (use_spinlock) {
            if (pthread_spin_lock(&spinlock) != 0) {
                printf("failed spin lock");
                exit(EXIT_FAILURE);
            }
        }
        else {
            if (pthread_mutex_lock(&mutex) != 0) {
                printf("failed mutex lock");
                exit(EXIT_FAILURE);
            }
        }

        balance--;

        if (long_section) {
            usleep(100);
        }

        if (use_spinlock) {
            if (pthread_spin_unlock(&spinlock) != 0) {
                printf("failed spin unlock");
                exit(EXIT_FAILURE);
            }
        }
        else {
            if (pthread_mutex_unlock(&mutex) != 0) {
                printf("failed mutex unlock");
                exit(EXIT_FAILURE);
            }
        }
    }

    return NULL;
}

int main(int argc, char* argv[]) {

    if (argc != 3) {
        printf("Correct format is: ./assignment2 (mutex/spin) (short/long)\n");
        return 1;
    }

    if (strcmp(argv[1], "mutex") == 0) {
        use_spinlock = 0;
    }
    else if (strcmp(argv[1], "spin") == 0) {
        use_spinlock = 1;
    }
    else {
        printf("Wrong lock type\n");
        return 1;
    }

    if (strcmp(argv[2], "short") == 0) {
        long_section = 0;
    }
    else if (strcmp(argv[2], "long") == 0) {
        long_section = 1;
    }
    else {
        printf("Wrong CS type\n");
        return 1;
    }

    pthread_t deposits[N];
    pthread_t withdrawals[N];

    if (pthread_mutex_init(&mutex, NULL) != 0) {
        printf("failed mutex init");
        exit(EXIT_FAILURE);
    }

    if (pthread_spin_init(&spinlock, PTHREAD_PROCESS_PRIVATE) != 0) {
        printf("failed spin init");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < N; i++) {
        if (pthread_create(&deposits[i], NULL, deposit, NULL) != 0) {
            printf("failed deposit create");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < N; i++) {
        if (pthread_create(&withdrawals[i], NULL, withdraw, NULL) != 0) {
            printf("failed withdrawal create");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < N; i++) {
        if (pthread_join(deposits[i], NULL) != 0) {
            printf("failed deposit join");
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < N; i++) {
        if (pthread_join(withdrawals[i], NULL) != 0) {
            printf("failed withdrawal join");
            exit(EXIT_FAILURE);
        }
    }

    printf("Final balance: %lld\n", balance);

    if (pthread_mutex_destroy(&mutex) != 0) {
        printf("failed mutex destroy");
        exit(EXIT_FAILURE);
    }

    if (pthread_spin_destroy(&spinlock) != 0) {
        printf("failed spin destroy");
        exit(EXIT_FAILURE);
    }

    return 0;
}

