#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>

#define SHM_NAME "/os_lab6_shm"
#define SIZE     4096

int main(void) {
    int fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    if (fd == -1) { perror("shm_open"); return 1; }
    ftruncate(fd, SIZE);

    char *ptr = mmap(NULL, SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (ptr == MAP_FAILED) { perror("mmap"); return 1; }

    sprintf(ptr, "Hello from the producer (PID %d)!", getpid());
    printf("Producer: message written, exiting now\n");

    munmap(ptr, SIZE);
    close(fd);                               /* NO shm_unlink: the data must stay */
    return 0;
}
