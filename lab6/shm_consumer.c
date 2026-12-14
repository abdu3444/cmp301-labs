#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

#define SHM_NAME "/os_lab6_shm"
#define SIZE     4096

int main(void) {
    int fd = shm_open(SHM_NAME, O_RDONLY, 0666); /* no O_CREAT */
    if (fd == -1) { perror("shm_open"); return 1; }

    char *ptr = mmap(NULL, SIZE, PROT_READ, MAP_SHARED, fd, 0);
    if (ptr == MAP_FAILED) { perror("mmap"); return 1; }

    printf("Consumer read: \"%s\"\n", ptr);

    munmap(ptr, SIZE);
    close(fd);
    shm_unlink(SHM_NAME);                   /* the consumer removes the object */
    return 0;
}
