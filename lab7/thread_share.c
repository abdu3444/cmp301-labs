#include <stdio.h>
#include <pthread.h>

int x = 10;                         /* one variable, seen by ALL threads */

void *change(void *arg) {
    x = 99;
    printf("Thread: x = %d\n", x);
    return NULL;
}

int main(void) {
    pthread_t t;
    pthread_create(&t, NULL, change, NULL);
    pthread_join(t, NULL);
    printf("Main:   x = %d\n", x);   /* 99: memory is shared */
    return 0;
}
