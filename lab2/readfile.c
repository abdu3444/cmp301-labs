#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

int main(void) {
    int fd = open("data.txt", O_RDONLY);
    if (fd == -1) {
        perror("open failed");
        return 1;
    }

    char buffer[100];
    ssize_t n = read(fd, buffer, sizeof(buffer) - 1);
    if (n < 0) {
        perror("read failed");
        close(fd);
        return 1;
    }
    buffer[n] = '\0';

    printf("Read %zd bytes: %s", n, buffer);
    close(fd);
    return 0;
}
