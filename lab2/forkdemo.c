#include <stdio.h>
#include <unistd.h>

int main(void) {
    printf("Before fork, PID = %d\n", getpid());
    fflush(stdout);   /* so the line is not printed twice */

    pid_t pid = fork();

    if (pid == 0) {
        printf("Child process, PID = %d\n", getpid());
    } else {
        printf("Parent process, PID = %d, child PID = %d\n", getpid(), pid);
    }

    return 0;
}
