/* race.c - two threads update a shared counter WITHOUT protection */
#include <stdio.h>
#include <pthread.h>

#define LOOPS 1000000
long count = 0;                                  /* shared variable */

void *worker(void *arg) {
    for (int i = 0; i < LOOPS; i++)
        count++;                    /* load - inc - store: NOT atomic */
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
