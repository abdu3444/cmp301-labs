#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINE 256
#define MAX_ARGS 16

int main(void) {
    char line[MAX_LINE];
    char *args[MAX_ARGS];

    while (1) {
        printf("mysh> ");
        fflush(stdout);
        if (fgets(line, sizeof line, stdin) == NULL)
            break;                   /* Ctrl+D ends the shell */

        /* split: "ls -l /tmp" -> {"ls", "-l", "/tmp", NULL} */
        int n = 0;
        char *word = strtok(line, " \t\n");
        while (word != NULL && n < MAX_ARGS - 1) {
            args[n++] = word;
            word = strtok(NULL, " \t\n");
        }
        args[n] = NULL;          /* execvp needs NULL at the end */

        if (n == 0) continue;        /* empty line */
        if (strcmp(args[0], "exit") == 0) break;

        pid_t pid = fork();
        if (pid == 0) {
            execvp(args[0], args);    /* child becomes the command */
            perror("mysh");           /* only reached if exec fails */
            _exit(127);
        } else if (pid > 0) {
            int status;
            waitpid(pid, &status, 0);    /* wait, then prompt again */
            if (WIFEXITED(status))
                printf("[exit code %d]\n", WEXITSTATUS(status));
        } else {
            perror("fork failed");
        }
    }
    return 0;
}
