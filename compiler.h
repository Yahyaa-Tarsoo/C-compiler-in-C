#ifndef STRAWBERRYCOMPILER_H
#define STRAWBERRYCOMPILER_H
#include <stdio.h>
#include <helpers/vector.h>

enum 
{
    TOKEN_TYPE_IDENTIFIER,
    TOKEN_TYPE_SYMBOL,
    TOKEN_TYPE_OPERATOR,
    TOKEN_TYPE_NUMBER,
    TOKEN_TYPE_KEYWORD,
    TOKEN_TYPE_COMMENT,
    TOKEN_TYPE_STRING,
    TOKEN_TYPE_NEWLINE   
};

enum
{
    LEXICAL_ANALYSIS_ALL_OK,
    LEXICAL_ANALYSIS_INPUT_ERROR
};

struct position
{
    int lineNum;
    int col;
    const char* fileName; //which file the token is from
};

struct token{
    int type;
    int flags;

    struct position pos;
    union{
        char cval;
        const char* cstr;
        unsigned int inum;
        unsigned long lnum;
        unsigned long long llnum;
        void* any;
    };
    const char* strBWParen;
    bool whitespaceIn;
};

struct lex_process;
typedef char(*LEX_PROCESS_NEXT_CHAR)(struct lex_process* process);
typedef char(*LEX_PROCESS_PEEK_CHAR)(struct lex_process* process);
typedef void(*LEX_PROCESS_PUSH_CHAR)(struct lex_process* process);

struct lex_process_functions{
    LEX_PROCESS_NEXT_CHAR next_char;
    LEX_PROCESS_PEEK_CHAR peek_next_char;  // does ungetc...put it back in file
    LEX_PROCESS_PUSH_CHAR push_char;
};


struct lex_process{
    struct position pos;
    struct vector* token_vec;
    struct compile_process* compiler;


    int current_expression_count;
    struct buffer* parentheses_buffer;
    struct lex_process_functions* function;

    // This will be private data that the lexer does not understand
    // but the person using the lexer does understand.
    void* private;
};

#define NUMBER_CASES \
    case '0': case '1': case '2': case '3': case '4': case '5': case '6': case '7': case '8': case '9' \

#define OPERATORS \
    case '+': case '-': case '/': case '*'\

enum{
    COMPILER_FILE_COMPILED_OK,
    COMPILER_FAILED_WITH_ERRORS
};



struct compile_process{
    struct position pos;
    int flags;
    struct compile_process_input_file{
        FILE* fp;
        const char* abs_path;
    } cfile;
    FILE* ofile;
};

int compile_file(const char* filename, const char* out_filename, int flags);
struct compile_process *compile_process_create(const char *filename, const char *filename_out, int flags);


void compiler_error(struct compile_process* compiler, const char* msg, ...);
void compiler_warning(struct compile_process* compiler, const char* msg, ...);


char compile_process_next_char(struct lex_process* lex_process);
char compile_process_peek_char(struct lex_process* lex_process);
void compile_process_push_char(struct lex_process* lex_process, char c);


struct lex_process* lex_process_create(struct compile_process* compiler, struct lex_process_functions* functions, void* private);
void lex_process_free(struct lex_process* process);
void* lex_process_private(struct lex_process* process);
struct vector* lex_process_tokens(struct lex_process* process);
int lex(struct lex_process* process);


#endif
