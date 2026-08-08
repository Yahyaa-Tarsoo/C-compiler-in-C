#include <stdarg.h>

#include "compiler.h"

struct lex_process_functions this_compiler_lex_funcs = {
    .next_char = compile_process_next_char,
    .peek_next_char = compile_process_peek_char,
    .push_char = compile_process_push_char
};

void compiler_error(struct compile_process* compiler, const char* msg, ...)
{
    va_list args;
    va_start(args, msg);
    vfprintf(stderr, msg, args);
    va_end(args);
    fprintf(stderr, " on line %i, col %i in file %s\n", compiler->pos.lineNum, compiler->pos.col, compiler->pos.fileName);
    exit(-1);
}

void compiler_warning(struct compile_process* compiler, const char* msg, ...)
{
    va_list args;
    va_start(args, msg);
    vfprintf(stderr, msg, args);
    va_end(args);
    fprintf(stderr, " on line %i, col %i in file %s\n", compiler->pos.lineNum, compiler->pos.col, compiler->pos.fileName);
}


int compile_file(const char* filename, const char* out_filename, int flags){
    struct compile_process* process = compile_process_create(filename, out_filename, flags);
    if (!process)
        return COMPILER_FAILED_WITH_ERRORS;
    // Perform lexical analysis
    struct lex_process* lex_process = lex_process_create(process,&this_compiler_lex_funcs,NULL);
    if(!lex_process)
        return COMPILER_FAILED_WITH_ERRORS;
    if(lex(lex_process)!=LEXICAL_ANALYSIS_ALL_OK)
        return COMPILER_FAILED_WITH_ERRORS;
    // Perform parsing
    // Perform code generation..
    return COMPILER_FILE_COMPILED_OK;
}
