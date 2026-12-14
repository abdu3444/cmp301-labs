#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

#define NUM_THREADS 6   /* Task 4: changed from 3 to 6 */

/* every thread starts running in this function */
void *worker(void *arg) {
    int id = *(int *)arg;
    printf("Thread %d: hello! my process PID is %d\n", id, getpid());
    return NULL;
}

int main(void) {
    pthread_t tid[NUM_THREADS];
    int ids[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        ids[i] = i + 1;
        pthread_create(&tid[i], NULL, worker, &ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++)
        pthread_join(tid[i], NULL);   /* like wait(), for threads */

    printf("Main (PID %d): all threads finished\n", getpid());
    return 0;
}
