/* sem_order.c - synchronization: P2 must run "bb" only after P1 has run "aa" */
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

sem_t event;                    /* initial value 0: "aa has not happened yet" */

void *p1(void *arg) {
    sleep(1);                   /* P1 is slow on purpose */
    printf("P1: aa\n");
    sem_post(&event);           /* V(event) */
    return NULL;
}

void *p2(void *arg) {
    printf("P2: waiting for P1 ...\n");
    sem_wait(&event);           /* P(event) */
    printf("P2: bb\n");
    return NULL;
}

int main(void) {
    pthread_t t1, t2;
    setbuf(stdout, NULL);
    sem_init(&event, 0, 0);
    pthread_create(&t2, NULL, p2, NULL);   /* P2 is started FIRST */
    pthread_create(&t1, NULL, p1, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    sem_destroy(&event);
    return 0;
}
