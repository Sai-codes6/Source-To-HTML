/*
 * Developer : Sai
 * Generated : 2026-01-01 00:00:00
 * Project   : Source To HTML Converter
 */

#ifndef PARSER_H
#define PARSER_H

#include "token_types.h"
#include <stdio.h>

typedef enum {
    P_STATE_IDLE,
    P_STATE_SINGLE_LINE_COMMENT,
    P_STATE_MULTI_LINE_COMMENT,
    P_STATE_PREPROCESSOR_DIRECTIVE,
    P_STATE_STRING_LITERAL,
    P_STATE_IDENTIFIER,
    P_STATE_KEYWORD,
    P_STATE_HEADER_FILE,
    P_STATE_OPERATOR,
    P_STATE_NUMERIC_LITERAL,
    P_STATE_CHARACTER_LITERAL
} ParserState;

typedef struct {
    FILE        *fp;
    ParserState  state;
    int          line;
} Parser;

typedef struct {
    TokenType type;
    char      value[1024];
    int       line;
} ParsedToken;

Parser      *parser_create(const char *filename);
ParsedToken  parser_next(Parser *p);
void         parser_destroy(Parser *p);

#endif /* PARSER_H */
