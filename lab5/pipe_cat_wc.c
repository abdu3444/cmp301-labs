#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int fd[2];
    if (pipe(fd) == -1) {
        perror("pipe failed");
        return 1;
    }

    /* child 1: runs "cat /etc/passwd", its output goes INTO the pipe */
    if (fork() == 0) {
        dup2(fd[1], STDOUT_FILENO);   /* stdout -> pipe write end */
        close(fd[0]);
        close(fd[1]);
        execlp("cat", "cat", "/etc/passwd", NULL);   /* Task 6 */
        perror("execlp ls");
        _exit(1);
    }

    /* child 2: runs "wc -l", its input comes FROM the pipe */
    if (fork() == 0) {
        dup2(fd[0], STDIN_FILENO);    /* stdin <- pipe read end */
        close(fd[0]);
        close(fd[1]);
        execlp("wc", "wc", "-l", NULL);
        perror("execlp wc");
        _exit(1);
    }

    /* parent: uses neither end -> close both, wait for both */
    close(fd[0]);
    close(fd[1]);
    wait(NULL);
    wait(NULL);
    return 0;
}
