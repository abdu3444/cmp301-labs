/* bank.c - Homework 2: one thread deposits, one thread withdraws.
 * Compile and run:
 *   gcc -Wall -pthread bank.c -o bank          (with the mutex)
 *   gcc -Wall -pthread -DNO_LOCK bank.c -o bank_nolock   (without the mutex)
 */
#include <stdio.h>
#include <pthread.h>

#define TIMES 100000

int balance = 100;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *deposit(void *arg) {
    for (int i = 0; i < TIMES; i++) {
#ifndef NO_LOCK
        pthread_mutex_lock(&lock);
#endif
        balance = balance + 10;          /* critical section */
#ifndef NO_LOCK
        pthread_mutex_unlock(&lock);
#endif
    }
    return NULL;
}

void *withdraw(void *arg) {
    for (int i = 0; i < TIMES; i++) {
#ifndef NO_LOCK
        pthread_mutex_lock(&lock);
#endif
        balance = balance - 10;          /* critical section */
#ifndef NO_LOCK
        pthread_mutex_unlock(&lock);
#endif
    }
    return NULL;
}

int main(void) {
    pthread_t t1, t2;
    pthread_create(&t1, NULL, deposit, NULL);
    pthread_create(&t2, NULL, withdraw, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
#ifdef NO_LOCK
    printf("WITHOUT lock: expected = 100, balance = %d\n", balance);
#else
    printf("WITH mutex:   expected = 100, balance = %d\n", balance);
#endif
    return 0;
}
