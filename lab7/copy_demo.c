#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int x = 10;
    pid_t pid = fork();

    if (pid == 0) {
        x = 99;              /* changes the CHILD's copy only */
        printf("Child: x = %d\n", x);
        exit(0);
    }
    wait(NULL);
    printf("Parent: x = %d\n", x);   /* still 10 */
    return 0;
}
