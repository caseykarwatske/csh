#include <stdbool.h>

#include "lexer.h"

Lexer init_lexer(const char* input, size_t input_size) {
    Lexer lex;
    
    lex.input = input;
    lex.input_size = input_size;
    lex.cursor = 0;

    return lex;
}

void lex_shed_whitespace(Lexer* lex) {
    while (lex->cursor < lex->input_size && isblank(lex->input[lex->cursor]))
        lex->cursor += 1;
}

Token next_token(Lexer* lex) {
    if (lex->cursor >= lex->input_size) {
        Token end = { TOKEN_END, lex->input, 0 };
        return end;
    }
    
    lex_shed_whitespace(lex);

    if (lex->input[lex->cursor] == '#') {
        while (lex->input[lex->cursor] != '\n')
            lex->cursor++;
    }

    Token next = {
        .type = TOKEN,
        .value = lex->input + lex->cursor
    };

    size_t run_start = lex->cursor;

    switch (lex->input[lex->cursor]) {
        case '&':
            if (lex->input[lex->cursor + 1] == '&') {
                next.type = TOKEN_AND_IF;
                lex->cursor += 2;
            } else {
                next.type = TOKEN_ASYNC;
                lex->cursor++;
            }

            next.run = lex->cursor - run_start;
            return next;
        case '(':
            next.type = TOKEN_LPAREN;
            lex->cursor++;
            next.run = lex->cursor - run_start;
            return next;
        case ')':
            next.type = TOKEN_RPAREN;
            lex->cursor++;
            next.run = lex->cursor - run_start;
            return next;
        case ';':
            if (lex->input[lex->cursor + 1] == ';') {
                next.type = TOKEN_DSEMI;
                lex->cursor += 2;
            } else {
                next.type = TOKEN_SEQ;
                lex->cursor++;
            }

            next.run = lex->cursor - run_start;
            return next;
        case '|':
            if (lex->input[lex->cursor + 1] == '|') {
                next.type = TOKEN_OR_IF;
                lex->cursor += 2;
            } else {
                next.type = TOKEN_PIPE;
                lex->cursor++;
            }

            next.run = lex->cursor - run_start;
            return next;
        case '<':
            if (lex->input[lex->cursor + 1] == '<' && lex->input[lex->cursor + 2] == '-') {
                next.type = TOKEN_HERE_STRIP;
                lex->cursor += 3;
            } else if (lex->input[lex->cursor + 1] == '<') {
                next.type = TOKEN_HERE;
                lex->cursor += 2;
            } else if (lex->input[lex->cursor + 1] == '&') {
                next.type = TOKEN_IN_DUP;
                lex->cursor += 2;
            } else if (lex->input[lex->cursor + 1] == '>') {
                next.type = TOKEN_RW;
                lex->cursor += 2;
            } else {
                next.type = TOKEN_IN_REDIR;
                lex->cursor++;
            }

            next.run = lex->cursor - run_start;
            return next;
        case '>':
            if (lex->input[lex->cursor + 1] == '>') {
                next.type = TOKEN_APPEND;
                lex->cursor += 2;
            } else if (lex->input[lex->cursor + 1] == '&') {
                next.type = TOKEN_OUT_DUP;
                lex->cursor += 2;
            } else if (lex->input[lex->cursor + 1] == '|') {
                next.type = TOKEN_CLOBBER;
                lex->cursor += 2;
            } else {
                next.type = TOKEN_OUT_REDIR;
                lex->cursor++;
            }

            next.run = lex->cursor - run_start;
            return next;
    }

    bool isFd = true;
    while (lex->cursor < lex->input_size && !isblank(lex->input[lex->cursor])) {
        if (lex->input[lex->cursor] == '&' || lex->input[lex->cursor] == '(' || lex->input[lex->cursor] == ')' ||  lex->input[lex->cursor] == ';' ||  lex->input[lex->cursor] == '|'
                ||  lex->input[lex->cursor] == '<' || lex->input[lex->cursor] == '>')
            break;

        if (!isdigit(lex->input[lex->cursor]))
            isFd = false;
        
        if (lex->input[lex->cursor] == '\\') {
            lex->cursor++;
            isFd = false;
        }
        else if (lex->input[lex->cursor] == '\'') {
            while (lex->cursor < lex->input_size && lex->input[lex->cursor] != '\'')
                lex->cursor++;
            isFd = false;
            // syntax error if lex->curor == lex->input_size here
        } else if (lex->input[lex->cursor] == '\"') {
            while (lex->cursor < lex->input_size && lex->input[lex->cursor] != '\"') {
                if (lex->input[lex->cursor] == '\\' && lex->input[lex->cursor] == '"')
                    lex->cursor++;
                lex->cursor++;
            }
            isFd = false;
        }

        lex->cursor++;
    } 

    if (isFd && (lex->input[lex->cursor] == '>' || lex->input[lex->cursor] == '<'))
        next.type = TOKEN_IO_NUMBER;

    next.run = lex->cursor - run_start;

    return next;
}
