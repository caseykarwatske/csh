#include <ctype.h>

typedef enum {
    TOKEN_END,
    TOKEN,
    TOKEN_IO_NUMBER,

    // single character operators
    TOKEN_ASYNC, TOKEN_LPAREN, TOKEN_RPAREN, TOKEN_SEQ, TOKEN_PIPE,
    TOKEN_IN_REDIR, TOKEN_OUT_REDIR,

    // double character operators
    TOKEN_AND_IF, TOKEN_OR_IF, TOKEN_DSEMI,
    TOKEN_CLOBBER, TOKEN_APPEND, TOKEN_HERE, TOKEN_HERE_STRIP, TOKEN_IN_DUP, TOKEN_OUT_DUP, TOKEN_RW,
} token_type_t;

typedef struct {
    token_type_t type;
    const char* value;
    size_t run;
} Token;

typedef struct {
    const char* input;
    size_t input_size;
    size_t cursor;
} Lexer;

Lexer init_lexer(const char* input, size_t input_size);
Token next_token(Lexer* lex);
