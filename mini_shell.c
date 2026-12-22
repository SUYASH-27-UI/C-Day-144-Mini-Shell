
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_INPUT 256
#define MAX_ARGS 20

int main() {
    char input[MAX_INPUT];

    printf("MINI SHELL STARTED\n");
    printf("Type 'exit' to close.\n");

    while (1) {
        printf("\nmini-shell> ");
        fflush(stdout);

        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }

        input[strcspn(input, "\n")] = '\0';

        if (strlen(input) == 0) {
            continue;
        }

        char *args[MAX_ARGS];
        int count = 0;

        char *token = strtok(input, " \t");

        while (token != NULL && count < MAX_ARGS - 1) {
            args[count++] = token;
            token = strtok(NULL, " \t");
        }

        args[count] = NULL;

        if (count == 0) {
            continue;
        }

        if (strcmp(args[0], "exit") == 0) {
            printf("Closing shell...\n");
            break;
        }

        if (strcmp(args[0], "cd") == 0) {
            const char *directory =
                count > 1 ? args[1] : getenv("HOME");

            if (directory == NULL ||
                chdir(directory) != 0) {
                perror("cd failed");
            }

            continue;
        }

        pid_t pid = fork();

        if (pid < 0) {
            perror("Fork failed");
            continue;
        }

        if (pid == 0) {
            execvp(args[0], args);
            perror("Command execution failed");
            exit(EXIT_FAILURE);
        } else {
            int status;
            waitpid(pid, &status, 0);
        }
    }

    return 0;
}
