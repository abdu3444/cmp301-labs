#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int fd[2];          /* fd[0] = read end, fd[1] = write end */
    if (pipe(fd) == -1) {
        perror("pipe failed");
        return 1;
    }

    pid_t pid = fork(); /* the child inherits BOTH ends */

    if (pid == 0) {
        /* child = reader */
        close(fd[1]);      /* not writing: close write end */
        char buf[100];
        int n = read(fd[0], buf, sizeof buf - 1);
        buf[n] = '\0';
        printf("Child received: \"%s\"\n", buf);
        close(fd[0]);
        exit(0);
    } else if (pid > 0) {
        /* parent = writer */
        close(fd[0]);      /* not reading: close read end */
        const char *msg = "Hello from your parent!";
        write(fd[1], msg, strlen(msg));
        close(fd[1]);      /* tells the reader: no more data */
        wait(NULL);
    } else {
        perror("fork failed");
        return 1;
    }
    return 0;
}
