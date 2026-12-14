/* mutex_fix.c - the same program protected with a mutex lock */
#include <stdio.h>
#include <pthread.h>

#define LOOPS 1000000
long count = 0;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *worker(void *arg) {
    for (int i = 0; i < LOOPS; i++) {
        pthread_mutex_lock(&lock);       /* acquire() - entry section */
        count++;                         /* critical section          */
        pthread_mutex_unlock(&lock);     /* release() - exit section  */
    }
    return NULL;
}

int main(void) {
    pthread_t t1, t2;
    pthread_create(&t1, NULL, worker, NULL);
    pthread_create(&t2, NULL, worker, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    printf("expected = %d, count = %ld\n", 2 * LOOPS, count);
    return 0;
}
