/* sem_mutex.c - mutual exclusion with a binary semaphore (initial value 1) */
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

#define LOOPS 1000000
long count = 0;
sem_t mutex;

void *worker(void *arg) {
    for (int i = 0; i < LOOPS; i++) {
        sem_wait(&mutex);               /* P(mutex) */
        count++;
        sem_post(&mutex);               /* V(mutex) */
    }
    return NULL;
}

int main(void) {
    pthread_t t1, t2;
    sem_init(&mutex, 0, 0);             /* C1: start value changed from 1 to 0 */
    pthread_create(&t1, NULL, worker, NULL);
    pthread_create(&t2, NULL, worker, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    printf("expected = %d, count = %ld\n", 2 * LOOPS, count);
    sem_destroy(&mutex);
    return 0;
}
