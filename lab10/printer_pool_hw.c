#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

#define CAPACITY 3        /* Homework 1: three printers */
#define JOBS 7            /* Homework 1: seven jobs */

static struct {
    int available;
    int active;               /* Homework 2: printers in use now */
    int peak;                 /* Homework 2: highest value of active */
    pthread_mutex_t lock;
    pthread_cond_t changed;
} pool = { CAPACITY, 0, 0, PTHREAD_MUTEX_INITIALIZER, PTHREAD_COND_INITIALIZER };

static void acquire(int id) {
    pthread_mutex_lock(&pool.lock);
    while (pool.available == 0) {
        printf("Job %d waits\n", id);
        pthread_cond_wait(&pool.changed, &pool.lock);
    }
    pool.available--;
    pool.active++;
    if (pool.active > pool.peak) pool.peak = pool.active;
    printf("Job %d starts (free=%d)\n", id, pool.available);
    pthread_mutex_unlock(&pool.lock);
}

static void release(int id) {
    pthread_mutex_lock(&pool.lock);
    pool.available++;
    pool.active--;
    printf("Job %d ends (free=%d)\n", id, pool.available);
    pthread_cond_signal(&pool.changed);
    pthread_mutex_unlock(&pool.lock);
}

static void *job(void *arg) {
    int id = *(int *)arg;
    acquire(id);
    sleep(2);                 /* printing outside monitor */
    release(id);
    return NULL;
}

int main(void) {
    pthread_t jobs[JOBS];
    int ids[JOBS];
    setbuf(stdout, NULL);
    for (int i = 0; i < JOBS; i++) {
        ids[i] = i + 1;
        pthread_create(&jobs[i], NULL, job, &ids[i]);
    }
    for (int i = 0; i < JOBS; i++)
        pthread_join(jobs[i], NULL);
    printf("peak active = %d (CAPACITY = %d) -> %s\n", pool.peak, CAPACITY,
           pool.peak <= CAPACITY ? "OK, never more than CAPACITY" : "ERROR");
    pthread_cond_destroy(&pool.changed);
    pthread_mutex_destroy(&pool.lock);
    return 0;
}
