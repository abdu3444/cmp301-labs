#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int to_child[2];               /* parent writes -> child reads */
    int to_parent[2];              /* child writes -> parent reads */
    if (pipe(to_child) == -1 || pipe(to_parent) == -1) {
        perror("pipe failed");
        return 1;
    }

    pid_t pid = fork();

    if (pid == 0) {
        /* child: reads a number, sends back its cube */
        close(to_child[1]);
        close(to_parent[0]);
        int n;
        while (read(to_child[0], &n, sizeof n) > 0) {
            int cube = n * n * n;          /* Task 1: cube instead of square */
            write(to_parent[1], &cube, sizeof cube);
        }
        close(to_child[0]);
        close(to_parent[1]);
        exit(0);
    } else if (pid > 0) {
        /* parent: sends 1..5, waits for each answer */
        close(to_child[0]);
        close(to_parent[1]);
        for (int n = 1; n <= 5; n++) {
            int answer;
            write(to_child[1], &n, sizeof n);            /* ask */
            read(to_parent[0], &answer, sizeof answer);  /* reply */
            printf("Parent: %d cubed is %d\n", n, answer);
        }
        close(to_child[1]);     /* child's read() returns 0 */
        close(to_parent[0]);
        wait(NULL);
    } else {
        perror("fork failed");
        return 1;
    }
    return 0;
}
