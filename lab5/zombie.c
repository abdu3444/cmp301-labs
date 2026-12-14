#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    pid_t pid = fork();

    if (pid == 0) {
        printf("Child (PID %d): exiting now\n", getpid());
        exit(0);
    } else if (pid > 0) {
        printf("Parent (PID %d): sleeping 30 s\n", getpid());
        fflush(stdout);
        sleep(30);    /* child stays a zombie during this time */
        printf("Parent: exiting, the zombie is cleaned up\n");
    } else {
        perror("fork failed");
        return 1;
    }
    return 0;
}
