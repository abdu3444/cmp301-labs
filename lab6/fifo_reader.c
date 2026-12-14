#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define FIFO_NAME "/tmp/os_lab6_fifo"

int main(void) {
    if (mkfifo(FIFO_NAME, 0666) == -1 && errno != EEXIST) {
        perror("mkfifo");
        return 1;
    }

    printf("Reader: waiting for a writer...\n");
    fflush(stdout);
    int fd = open(FIFO_NAME, O_RDONLY); /* waits for a writer */

    char buf[128];
    int n;
    while ((n = read(fd, buf, sizeof buf - 1)) > 0) {
        buf[n] = '\0';
        printf("Reader got: %s", buf);
        fflush(stdout);
    }
    printf("Reader: the writer closed the FIFO, done\n");
    close(fd);
    unlink(FIFO_NAME);                    /* remove the FIFO file */
    return 0;
}
