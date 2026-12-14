#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdatomic.h>
#include <sys/mman.h>
#include <sys/wait.h>

#define SHM_NAME    "/os_lab7_buffer"
#define BUFFER_SIZE 5    /* holds at most BUFFER_SIZE - 1 items */
#define ITEMS       10
#define STOP        -1   /* Task 3: special "stop" item */

struct shared {
    int buffer[BUFFER_SIZE];
    atomic_int in;       /* next free slot (only producer changes) */
    atomic_int out;      /* next full slot (only consumer changes) */
};

int main(void) {
    setbuf(stdout, NULL);   /* print immediately, keeps the order on screen */

    /* 1. put the buffer in shared memory */
    int fd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
    if (fd == -1) { perror("shm_open"); return 1; }
    ftruncate(fd, sizeof(struct shared));
    struct shared *sh = mmap(NULL, sizeof(struct shared),
                             PROT_READ | PROT_WRITE,
                             MAP_SHARED, fd, 0);
    if (sh == MAP_FAILED) { perror("mmap"); return 1; }
    sh->in = 0;
    sh->out = 0;

    /* 2. PRODUCER child */
    if (fork() == 0) {
        for (int item = 1; item <= ITEMS; item++) {
            while ((sh->in + 1) % BUFFER_SIZE == sh->out)
                ;                       /* buffer FULL: busy-wait */
            sh->buffer[sh->in] = item;
            printf("Producer: put %2d\n", item);
            sh->in = (sh->in + 1) % BUFFER_SIZE;
        }
        /* Task 3: one extra item -1 tells the consumer to stop */
        while ((sh->in + 1) % BUFFER_SIZE == sh->out)
            ;
        sh->buffer[sh->in] = STOP;
        printf("Producer: put %2d (stop)\n", STOP);
        sh->in = (sh->in + 1) % BUFFER_SIZE;
        exit(0);
    }

    /* 3. CONSUMER child */
    if (fork() == 0) {
        int sum = 0;
        while (1) {                     /* Task 3: does not need ITEMS */
            while (sh->in == sh->out)
                ;                       /* buffer EMPTY: busy-wait */
            int item = sh->buffer[sh->out];
            sh->out = (sh->out + 1) % BUFFER_SIZE;
            if (item == STOP) {
                printf("     Consumer: took -1, stopping\n");
                break;                  /* -1 is not added to the sum */
            }
            printf("     Consumer: took %2d\n", item);
            sum += item;
            usleep(300000);             /* consumer is the slow one */
        }
        printf("     Consumer: done, sum = %d\n", sum);
        exit(0);
    }

    /* 4. PARENT: wait for both, then clean up */
    wait(NULL);
    wait(NULL);
    munmap(sh, sizeof(struct shared));
    close(fd);
    shm_unlink(SHM_NAME);
    printf("Parent: both finished, shared memory removed\n");
    return 0;
}
