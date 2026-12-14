#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/wait.h>

#define SHM_NAME "/os_lab5_shm"
#define SIZE     4096

int main(void) {
    /* 1. create a named shared-memory object and set its size */
    int shm_fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    if (shm_fd == -1) { perror("shm_open"); return 1; }
    ftruncate(shm_fd, SIZE);

    /* 2. map it into this process's address space */
    char *ptr = mmap(NULL, SIZE, PROT_READ | PROT_WRITE,
                     MAP_SHARED, shm_fd, 0);
    if (ptr == MAP_FAILED) { perror("mmap"); return 1; }

    pid_t pid = fork();                /* child inherits the same mapping */

    if (pid == 0) {
        /* child = writer: writes straight into shared memory */
        sprintf(ptr, "Child %d wrote this into memory", getpid());
        exit(0);
    } else if (pid > 0) {
        /* wait(NULL); */     /* Task 7: wait removed - parent may read too early */
        printf("Parent read: \"%s\"\n", ptr);

        /* 3. clean up */
        munmap(ptr, SIZE);
        close(shm_fd);
        shm_unlink(SHM_NAME); /* remove it from /dev/shm */
    } else {
        perror("fork failed");
        return 1;
    }
    return 0;
}
