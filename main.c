#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>
#include <sys/wait.h>
#include <signal.h>
#include <termios.h>

typedef void (*BuiltInCMD)(int, char**);

void handle_input(char* input);

void change_directory(int argc, char** argv);
void exit_shell(int argc, char** argv); 

BuiltInCMD select_builtin(int argc, char** argv);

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

    BuiltInCMD builtin = select_builtin(i, tokens);

    if (builtin == NULL) {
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
    else
        builtin(i, tokens);
}

void change_directory(int argc, char** argv) {
    if (!(argc == 2))
        fprintf(stderr, "cd: required 1 argument, got %d\n", argc - 1);
    else {
        int status = chdir(argv[1]);
        if (status == -1)
            perror("cd");
    }
}

void exit_shell(int argc, char** argv) {
    if (argc == 1)
        exit(0);
    if (argc == 2) {
        int exit_code;
        int matches = sscanf(argv[1], "%d", &exit_code);
        if (matches != 1)
            fprintf(stderr, "exit: error parsing argument \"%s\", need int\n", argv[1]);
        else
            exit(exit_code);
    }
    if (argc >= 3)
        fprintf(stderr, "exit: required 1 argument, got %d\n", argc - 1);
}

BuiltInCMD select_builtin(int argc, char** argv) {
    if (strcmp(argv[0], "cd") == 0)
        return change_directory;
    else if (strcmp(argv[0], "exit") == 0)
        return exit_shell;

    return NULL;
}
