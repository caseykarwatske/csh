#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>
#include <sys/wait.h>
#include <signal.h>

void handle_input(char* input);
bool handle_builtin(int argc, char** argv);

int main() {
    signal(SIGINT, SIG_IGN);

    char input[300];

    while (1) {
        printf("> ");

        fgets(input, 300, stdin);

        handle_input(input);
    }

    return 0;
}

void handle_input(char* input) {
    const char* delim = " \t\n;";

    char* state;
    char* tokens[(strlen(input) / 2) + 2];
    char* token = strtok_r(input, delim, &state);
    int i;
    for (i = 0; token != NULL; i++) {
        tokens[i] = token;
        token = strtok_r(NULL, delim, &state);
    }
    tokens[i] = NULL;

    bool continue_handling = (i != 0) && handle_builtin(i, tokens);

    if (continue_handling) {
        int childpid = fork();

        if (childpid == 0) {
            signal(SIGINT, SIG_DFL);

            execvp(tokens[0], tokens);
        }
        else {
            int status; 
            waitpid(childpid, &status, 0);
        }
    }
}

bool handle_builtin(int argc, char** argv) {
    if (strcmp(argv[0], "cd") == 0) {
        chdir(argv[1]);

        return false;
    }
    else if (strcmp(argv[0], "exit") == 0) {
        if (argc == 1)
            exit(0);

        int exit_code;
        sscanf(argv[1], "%d", &exit_code);

        exit(exit_code);
    }

    return true;
}
