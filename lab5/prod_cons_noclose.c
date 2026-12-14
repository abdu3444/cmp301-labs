#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

#define ITEMS 10   /* Task 8: changed from 5 to 10 */

int main(void) {
    int fd[2];
    if (pipe(fd) == -1) {
        perror("pipe failed");
        return 1;
    }

    /* PRODUCER child: writes items 1..ITEMS into the pipe */
    if (fork() == 0) {
        close(fd[0]);
        for (int item = 1; item <= ITEMS; item++) {
            printf("Producer: produced %d\n", item);
            fflush(stdout);
            write(fd[1], &item, sizeof item);
            usleep(500000);            /* 0.5 s between items */
        }
        close(fd[1]);              /* no more items -> EOF */
        exit(0);
    }

    /* CONSUMER child: reads until the pipe is empty AND closed */
    if (fork() == 0) {
        close(fd[1]);
        int item, sum = 0;
        while (read(fd[0], &item, sizeof item) > 0) {
            printf("     Consumer: consumed %d\n", item);
            fflush(stdout);
            sum += item;
        }
        printf("     Consumer: done, sum = %d\n", sum);
        close(fd[0]);
        exit(0);
    }

    /* PARENT: closes both of its ends, waits for both children */
    close(fd[0]);
    /* close(fd[1]); */   /* Task 8: removed - the parent keeps a write end open */
    wait(NULL);
    wait(NULL);
    printf("Parent: producer and consumer have both finished\n");
    return 0;
}
