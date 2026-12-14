#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid = fork();

    if (pid == 0) {
        sleep(6);     /* Task 3: child now works for 6 seconds */
        exit(5);
    } else if (pid < 0) {
        perror("fork failed");
        return 1;
    }

    int status;
    while (waitpid(pid, &status, WNOHANG) == 0) {
        /* 0 means: the child is still running */
        printf("Parent: child still running, doing other work\n");
        fflush(stdout);
        sleep(1);
    }
    printf("Parent: child finished, code %d\n", WEXITSTATUS(status));
    return 0;
}
