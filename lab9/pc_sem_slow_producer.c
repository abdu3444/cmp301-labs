/* pc_sem.c - producer-consumer with semaphores (bounded buffer of 3 slots) */
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define N 3                    /* buffer size */
#define ITEMS 6                /* number of items */

int buffer[N];
int in = 0, out = 0;
sem_t empty;                   /* free slots   (starts at N) */
sem_t full;                    /* filled slots (starts at 0) */
sem_t mutex;                   /* one thread in the buffer at a time (starts at 1) */

void *producer(void *arg) {
    for (int item = 1; item <= ITEMS; item++) {
        sem_wait(&empty);      /* wait for a free slot */
        sem_wait(&mutex);
        buffer[in] = item;
        in = (in + 1) % N;
        printf("producer puts %d\n", item);
        sem_post(&mutex);
        sem_post(&full);       /* one more item */
        sleep(1);              /* A2: now the PRODUCER is slow */
    }
    return NULL;
}

void *consumer(void *arg) {
    for (int k = 1; k <= ITEMS; k++) {
        sem_wait(&full);       /* wait for an item */
        sem_wait(&mutex);
        int item = buffer[out];
        out = (out + 1) % N;
        printf("    consumer gets %d\n", item);
        sem_post(&mutex);
        sem_post(&empty);      /* one more free slot */
        /* A2: sleep(1) moved to the producer */
    }
    return NULL;
}

int main(void) {
    pthread_t p, c;
    setbuf(stdout, NULL);
    sem_init(&empty, 0, N);
    sem_init(&full, 0, 0);
    sem_init(&mutex, 0, 1);
    pthread_create(&p, NULL, producer, NULL);
    pthread_create(&c, NULL, consumer, NULL);
    pthread_join(p, NULL);
    pthread_join(c, NULL);
    printf("done\n");
    return 0;
}
