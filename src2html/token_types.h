/*
 * Developer : Sai
 * Generated : 2026-01-01 00:00:00
 * Project   : Source To HTML Converter
 */

#ifndef TOKEN_TYPES_H
#define TOKEN_TYPES_H

typedef enum {
    TOKEN_TEXT,
    TOKEN_KEYWORD,
    TOKEN_IDENTIFIER,
    TOKEN_COMMENT,
    TOKEN_STRING,
    TOKEN_PREPROCESSOR,
    TOKEN_HEADER,
    TOKEN_NUMBER,
    TOKEN_OPERATOR,
    TOKEN_CHARACTER,
    TOKEN_EOF
} TokenType;

const char *token_css_class(TokenType t);

#endif /* TOKEN_TYPES_H */
