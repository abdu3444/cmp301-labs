#include <stdio.h>
#include <unistd.h>

int main(void) {
    printf("About to replace this process with ls -l ...\n");
    fflush(stdout);
    execlp("ls", "ls", "-l", NULL);

    /* only reached if execlp fails */
    perror("execlp failed");
    return 1;
}
