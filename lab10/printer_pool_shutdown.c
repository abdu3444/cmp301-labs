/* printer_pool_shutdown.c - Homework 3: a shutdown flag for the printer pool.
 * shutdown_pool() sets the flag under the lock and broadcasts, so every
 * waiting job wakes up, sees the flag and leaves without a printer.
 * acquire() returns 0 when the pool is shutting down (no new reservations). */
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

#define CAPACITY 1
#define JOBS 4

static struct {
    int available;
    int shutting_down;
    pthread_mutex_t lock;
    pthread_cond_t changed;
} pool = { CAPACITY, 0, PTHREAD_MUTEX_INITIALIZER, PTHREAD_COND_INITIALIZER };

static int acquire(int id) {
    pthread_mutex_lock(&pool.lock);
    while (pool.available == 0 && !pool.shutting_down) {
        printf("Job %d waits\n", id);
        pthread_cond_wait(&pool.changed, &pool.lock);
    }
    if (pool.shutting_down) {                 /* no new reservations */
        printf("Job %d: pool is shutting down, no printer\n", id);
        pthread_mutex_unlock(&pool.lock);
        return 0;
    }
    pool.available--;
    printf("Job %d starts (free=%d)\n", id, pool.available);
    pthread_mutex_unlock(&pool.lock);
    return 1;
}

static void release(int id) {
    pthread_mutex_lock(&pool.lock);
    pool.available++;
    printf("Job %d ends (free=%d)\n", id, pool.available);
    pthread_cond_signal(&pool.changed);
    pthread_mutex_unlock(&pool.lock);
}

static void shutdown_pool(void) {
    pthread_mutex_lock(&pool.lock);
    pool.shutting_down = 1;
    printf("Main: shutdown requested\n");
    pthread_cond_broadcast(&pool.changed);    /* wake ALL waiting jobs */
    pthread_mutex_unlock(&pool.lock);
}

static void *job(void *arg) {
    int id = *(int *)arg;
    if (acquire(id)) {
        sleep(2);
        release(id);
    }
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
    sleep(1);                 /* one job is printing, the others wait */
    shutdown_pool();
    for (int i = 0; i < JOBS; i++)
        pthread_join(jobs[i], NULL);
    printf("Main: all jobs left, pool closed\n");
    return 0;
}
