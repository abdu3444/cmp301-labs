#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid = fork();

    if (pid == 0) {
        /* child: replace itself with another program */
        execlp("ls", "ls", "-l", NULL);
        perror("execlp failed");
        _exit(1);
    } else if (pid > 0) {
        /* parent: wait for that specific child to finish */
        int status;
        waitpid(pid, &status, 0);

        if (WIFEXITED(status)) {
            printf("Parent: child finished, exit code %d\n", WEXITSTATUS(status));
        }
    } else {
        perror("fork failed");
        return 1;
    }

    return 0;
}
