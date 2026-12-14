#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

#define CAPACITY 2
#define JOBS 4

static struct {
    int available;
    pthread_mutex_t lock;
    pthread_cond_t changed;
} pool = { CAPACITY, PTHREAD_MUTEX_INITIALIZER, PTHREAD_COND_INITIALIZER };

static void acquire(int id) {
    pthread_mutex_lock(&pool.lock);
    while (pool.available == 0) {
        printf("Job %d waits\n", id);
        pthread_cond_wait(&pool.changed, &pool.lock);
    }
    pool.available--;
    printf("Job %d starts (free=%d)\n", id, pool.available);
    sleep(2);                 /* B2: printing INSIDE the monitor (holds the lock) */
    pthread_mutex_unlock(&pool.lock);
}

static void release(int id) {
    pthread_mutex_lock(&pool.lock);
    pool.available++;
    printf("Job %d ends (free=%d)\n", id, pool.available);
    pthread_cond_signal(&pool.changed);
    pthread_mutex_unlock(&pool.lock);
}

static void *job(void *arg) {
    int id = *(int *)arg;
    acquire(id);              /* B2: sleep(2) moved into acquire() */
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
    pthread_cond_destroy(&pool.changed);
    pthread_mutex_destroy(&pool.lock);
    return 0;
}
