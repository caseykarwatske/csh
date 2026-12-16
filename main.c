#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <signal.h>
#include <termios.h>

#include "builtins.h"

void enter_raw_terminal(struct termios* orig_term);
void restore_canon_terminal(struct termios* orig_term);

void handle_input();
int tokenize_input(char* input_string, char** tokens);
void run_cmd(int num_tokens, char** tokens);

BuiltInCMD select_builtin(int argc, char** argv);

struct termios orig_term;

int main() {
    signal(SIGINT, SIG_IGN);
    tcgetattr(STDIN_FILENO, &orig_term);
    enter_raw_terminal(&orig_term);

    while (1)
        handle_input();
    
    return 0;
}

void enter_raw_terminal(struct termios* orig_term) {
    tcgetattr(STDIN_FILENO, orig_term);

    struct termios raw_mode;
    tcgetattr(STDIN_FILENO, &raw_mode);
    raw_mode.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw_mode);
}

void restore_canon_terminal(struct termios* orig_term) {
    tcsetattr(STDIN_FILENO, TCSANOW, orig_term);
}

void handle_input() {
    char input;
    char input_string[300];
    char* tokenized_input[(300) / 2 + 2];

    int curr_char = 0;
    while (read(STDIN_FILENO, &input, 1) == 1) {
        if (input == '\r' || input == '\n') {
            printf("\r\n");
            input_string[curr_char] = '\0';

            restore_canon_terminal(&orig_term);
            int num_tokens = tokenize_input(input_string, tokenized_input);
            run_cmd(num_tokens, tokenized_input);

            enter_raw_terminal(&orig_term);

            return;
        } else if (input == '\b' || input == '\x7f') {
            printf("\b \b");
            input_string[--curr_char] = '\0';
        } else {
            printf("%c", input);
            input_string[curr_char++] = input; 
        }

        fflush(stdout);
    }
}

int tokenize_input(char* input_string, char** tokens) {
    const char* delim = " \t\n;";

    char* state;
    char* token = strtok_r(input_string, delim, &state);
    int i;
    for (i = 0; token != NULL; i++) {
        tokens[i] = token;
        token = strtok_r(NULL, delim, &state);
    }
    tokens[i] = NULL;

    return i;
}

void run_cmd(int num_tokens, char** tokens) {
    BuiltInCMD builtin = select_builtin(num_tokens, tokens);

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
        builtin(num_tokens, tokens);
} 

BuiltInCMD select_builtin(int argc, char** argv) {
    if (strcmp(argv[0], "cd") == 0)
        return change_directory;
    else if (strcmp(argv[0], "exit") == 0)
        return exit_shell;

    return NULL;
}
