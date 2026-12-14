#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define FIFO_NAME "/tmp/os_lab6_fifo"

int main(void) {
    /* create the FIFO; "already exists" (EEXIST) is fine */
    if (mkfifo(FIFO_NAME, 0666) == -1 && errno != EEXIST) {
        perror("mkfifo");
        return 1;
    }

    printf("Writer: waiting for a reader...\n");
    fflush(stdout);
    int fd = open(FIFO_NAME, O_WRONLY); /* waits for a reader */
    printf("Writer: reader connected, sending 3 messages\n");

    char msg[64];
    for (int i = 1; i <= 3; i++) {
        snprintf(msg, sizeof msg, "Message %d from PID %d\n", i, getpid());
        write(fd, msg, strlen(msg));
        sleep(1);
    }
    close(fd);                   /* the reader now sees EOF */
    return 0;
}
