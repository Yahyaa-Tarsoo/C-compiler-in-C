#include <compiler.h>
#include<helpers/vector.h>
#include<helpers/buffer.h>
#include<string.h>
#include<stdlib.h>


#define LEX_GETC_IF(buffer, c, exp,lex_p) \
    do { \
        for ((c) = peekc((lex_p)); (exp); (c) = peekc((lex_p))) { \
            buffer_write((buffer), (c)); \
            nextc((lex_p)); \
        } \
    } while (0)

struct token* read_next_token(struct lex_process* lex_process);

static char nextc(struct lex_process* lex_process){
    char c = lex_process->function->next_char(lex_process);
    lex_process->pos.col += 1;
    if (c == '\n')
    {
        lex_process->pos.lineNum +=1;
        lex_process->pos.col = 1;
    }

    return c;
}

static char peekc(struct lex_process* lex_process)
{
    return lex_process->function->peek_next_char(lex_process);
}

/*NUMBER TOKEN */

/*
char* read_num_str(struct lex_process* lex_process){
    struct buffer* buffer = buffer_create();
    char c = peekc(lex_process);
    LEX_GETC_IF(buffer,c,c >= '0' && c <= '9',lex_process);
    buffer_write(buffer,0x00);
    return buffer_ptr(buffer);
}*/

unsigned long long read_num(struct lex_process* lex_process){
    struct buffer* buffer = buffer_create();
    char c = peekc(lex_process);
    LEX_GETC_IF(buffer,c,c >= '0' && c <= '9',lex_process);
    buffer_write(buffer,0x00);
    unsigned long long num = atoll((char*)buffer_ptr(buffer));
    buffer_free(buffer);
    return num;
}

struct token* create_token(struct lex_process* lex_process, struct token* _token) {
    struct token* token = calloc(1, sizeof(struct token));
    if (!token) return NULL;

    memcpy(token, _token, sizeof(struct token));
    token->pos = lex_process->pos;
    return token;
}

struct token* get_token_for_num_value(struct lex_process* lex_process, unsigned long number){
    return create_token(lex_process, &(struct token){
        .type = TOKEN_TYPE_NUMBER,
        .llnum = number
    });
}

struct token* get_number_token(struct lex_process* lex_process){
    return get_token_for_num_value(lex_process, read_num(lex_process));
}

/* white space */
struct token* handle_white_space(struct lex_process* lex_process){
    struct token* prevToken = vector_back_or_null(lex_process->token_vec);
    if(prevToken){
        prevToken->whitespaceIn = true;
    }
    nextc(lex_process);
    return read_next_token(lex_process);

}

/* STRING TOKEN */

struct token* get_string_token(struct lex_process* lex_process){
    struct buffer* buffer = buffer_create();
    char c = nextc(lex_process);
    c = nextc(lex_process);
    while(c != '"' && c!=EOF){
        buffer_write(buffer,c);
        c = nextc(lex_process);
    }
    if(c == EOF){
        compiler_error(lex_process->compiler,"Missing closing quote");
    }
    buffer_write(buffer,0x00);

    char* str = strdup((char*)buffer_ptr(buffer));
    buffer_free(buffer);
    return create_token(lex_process, &(struct token){
        .type = TOKEN_TYPE_STRING,
        .cstr = str
    });

}

/* OPERATOR TOKEN */
struct token* get_operator_token(struct lex_process* lex_process){

}




struct token* read_next_token(struct lex_process* lex_process){
    struct token* token = NULL;
    char c = peekc(lex_process);
    switch(c){
        NUMBER_CASES:
            token = get_number_token(lex_process);
            break;
        case ' ':
        case '\n':
        case '\t':
            token = handle_white_space(lex_process);
            break;
        case '"':
            token = get_string_token(lex_process);
            break;
        OPERATORS:
            token = get_operator_token(lex_process);
        case EOF:
            break;
        default:
            compiler_error(lex_process->compiler,"Invalid token");
    }
    return token;
}


int lex(struct lex_process* lex_process){
	lex_process->current_expression_count = 0;
	lex_process->parentheses_buffer = NULL;
	lex_process->pos.fileName = lex_process->compiler->cfile.abs_path;

	struct token* token = read_next_token(lex_process);
	while(token){
		vector_push(lex_process->token_vec, token);
		token = read_next_token(lex_process);
	}

	return LEXICAL_ANALYSIS_ALL_OK;
}

/*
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
*/