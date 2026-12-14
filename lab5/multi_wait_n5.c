#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define N 5   /* Task 1: changed from 3 to 5 */

int main(void) {
    for (int i = 1; i <= N; i++) {
        pid_t pid = fork();
        if (pid == 0) {
            /* child i: sleep (N - i + 1) seconds, exit with code i */
            printf("Child %d (PID %d) started\n", i, getpid());
            fflush(stdout);
            sleep(N - i + 1);
            exit(i);
        } else if (pid < 0) {
            perror("fork failed");
            return 1;
        }
        /* parent: does NOT wait here; it loops to fork the next */
    }

    int status;
    pid_t done;
    while ((done = wait(&status)) > 0) {
        if (WIFEXITED(status))
            printf("Parent: child PID %d finished, exit code %d\n",
                   done, WEXITSTATUS(status));
    }
    printf("Parent: no children left, wait() returned -1\n");
    return 0;
}
