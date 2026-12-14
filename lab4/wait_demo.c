#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid = fork();

    if (pid == 0) {
        printf("Child (PID %d): running...\n", getpid());
        exit(7);    /* an arbitrary non-zero exit code */
    } else if (pid > 0) {
        int status;
        pid_t child_pid = wait(&status);

        if (WIFEXITED(status)) {
            printf("Parent: child %d exited normally with code %d\n",
                   child_pid, WEXITSTATUS(status));
        } else {
            printf("Parent: child %d did not exit normally\n", child_pid);
        }
    } else {
        perror("fork failed");
        return 1;
    }

    return 0;
}
