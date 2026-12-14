/* proc_reader.c - reads files from /proc with open/read/close (Lab 2 syscalls)
 * Task 6: also prints /proc/self/cmdline, replacing every '\0' with a space. */
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

/* read a whole /proc file into buf, return number of bytes */
static ssize_t read_proc(const char *path, char *buf, size_t size) {
    int fd = open(path, O_RDONLY);
    if (fd == -1) {
        perror(path);
        return -1;
    }
    ssize_t total = 0, n;
    while (total < (ssize_t)size - 1 &&
           (n = read(fd, buf + total, size - 1 - total)) > 0) {
        total += n;
    }
    close(fd);
    buf[total] = '\0';
    return total;
}

int main(void) {
    char buf[4096];

    /* 1. first lines of /proc/self/status */
    if (read_proc("/proc/self/status", buf, sizeof buf) > 0) {
        printf("--- /proc/self/status (first lines) ---\n");
        int lines = 0;
        for (char *p = buf; *p && lines < 8; p++) {
            putchar(*p);
            if (*p == '\n') lines++;
        }
    }

    /* 2. /proc/self/cmdline: arguments are separated by '\0' */
    ssize_t n = read_proc("/proc/self/cmdline", buf, sizeof buf);
    if (n > 0) {
        for (ssize_t i = 0; i < n; i++) {
            if (buf[i] == '\0') buf[i] = ' ';
        }
        printf("--- /proc/self/cmdline ---\n%s\n", buf);
    }
    return 0;
}
