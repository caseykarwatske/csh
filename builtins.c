#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>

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

