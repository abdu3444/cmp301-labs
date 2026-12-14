/* deadlock_fixed.c - Homework 1: both threads take x first, then y */
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

sem_t x, y;                     /* both initialised to 1 */

void *process1(void *arg) {
    sem_wait(&x); printf("process 1: got x\n");
    sleep(1);                   /* give process 2 time to take y */
    printf("process 1: waiting for y ...\n");
    sem_wait(&y); printf("process 1: got y\n");
    sem_post(&x); sem_post(&y);
    return NULL;
}

void *process2(void *arg) {
    sem_wait(&x); printf("process 2: got x\n");      /* same order as process 1 */
    sleep(1);
    printf("process 2: waiting for y ...\n");
    sem_wait(&y); printf("process 2: got y\n");
    sem_post(&x); sem_post(&y);
    return NULL;
}

int main(void) {
    pthread_t t1, t2;
    setbuf(stdout, NULL);       /* print immediately */
    sem_init(&x, 0, 1);
    sem_init(&y, 0, 1);
    pthread_create(&t1, NULL, process1, NULL);
    pthread_create(&t2, NULL, process2, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    printf("both processes finished\n");
    return 0;
}
