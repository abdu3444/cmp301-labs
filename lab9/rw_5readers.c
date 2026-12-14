/* rw.c - readers-writers: readers read together, a writer writes alone */
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define READERS 5   /* Homework 2: 5 readers instead of 3 */

int data = 0;                  /* shared data */
int readCount = 0;             /* how many readers are reading now */
sem_t mutex;                   /* protects readCount     (starts at 1) */
sem_t wrt;                     /* permission to use data (starts at 1) */

void *reader(void *arg) {
    long id = (long)arg;
    sem_wait(&mutex);
    readCount++;
    if (readCount == 1) sem_wait(&wrt);   /* first reader locks out writers */
    sem_post(&mutex);

    printf("Reader %ld reads %d\n", id, data);
    sleep(1);                             /* reading takes 1 second */

    sem_wait(&mutex);
    readCount--;
    if (readCount == 0) sem_post(&wrt);   /* last reader lets writers in */
    sem_post(&mutex);
    return NULL;
}

void *writer(void *arg) {
    long id = (long)arg;
    sem_wait(&wrt);                       /* writer works alone */
    data = data + 10;
    printf("     Writer %ld writes %d\n", id, data);
    sleep(1);
    sem_post(&wrt);
    return NULL;
}

int main(void) {
    pthread_t r[READERS], w[2];
    setbuf(stdout, NULL);
    sem_init(&mutex, 0, 1);
    sem_init(&wrt, 0, 1);
    for (long i = 0; i < READERS; i++) pthread_create(&r[i], NULL, reader, (void *)(i + 1));
    for (long i = 0; i < 2; i++) pthread_create(&w[i], NULL, writer, (void *)(i + 1));
    for (int i = 0; i < READERS; i++) pthread_join(r[i], NULL);
    for (int i = 0; i < 2; i++) pthread_join(w[i], NULL);
    printf("final data = %d\n", data);
    return 0;
}
