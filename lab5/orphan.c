#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

int main(void) {
    pid_t pid = fork();

    if (pid == 0) {
        printf("Child: my parent is PID %d\n", getppid());
        fflush(stdout);
        sleep(3);     /* parent exits during this sleep */
        printf("Child: now my parent is PID %d\n", getppid());
        exit(0);
    } else if (pid > 0) {
        sleep(1);     /* give the child time to print first */
        printf("Parent (PID %d): exiting now\n", getpid());
        exit(0);
    } else {
        perror("fork failed");
        return 1;
    }
}
