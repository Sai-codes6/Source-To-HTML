/*
 * Developer : Sai
 * Generated : 2026-01-01 00:00:00
 * Project   : Source To HTML Converter
 */

#include "parser.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* ── Keyword lookup table ────────────────────────────────────────────────── */
static const char *KEYWORDS[] = {
    "int","char","float","double","return","for","while","switch","case",
    "if","else","struct","typedef","enum","const","static","extern","void",
    "do","unsigned","signed","long","short","sizeof","goto","continue",
    "break","default","register","volatile","union","auto","inline",
    NULL
};

static int is_keyword(const char *w)
{
    for (int i = 0; KEYWORDS[i]; i++)
        if (strcmp(w, KEYWORDS[i]) == 0) return 1;
    return 0;
}

const char *token_css_class(TokenType t)
{
    switch (t) {
    case TOKEN_KEYWORD:      return "keyword";
    case TOKEN_IDENTIFIER:   return "identifier";
    case TOKEN_COMMENT:      return "comment";
    case TOKEN_STRING:       return "string";
    case TOKEN_PREPROCESSOR: return "directive";
    case TOKEN_HEADER:       return "header";
    case TOKEN_NUMBER:       return "number";
    case TOKEN_OPERATOR:     return "operator";
    case TOKEN_CHARACTER:    return "string";
    case TOKEN_TEXT:         return NULL;
    case TOKEN_EOF:          return NULL;
    default:                 return NULL;
    }
}

Parser *parser_create(const char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (!fp) return NULL;
    Parser *p = malloc(sizeof(Parser));
    if (!p) { fclose(fp); return NULL; }
    p->fp    = fp;
    p->state = P_STATE_IDLE;
    p->line  = 1;
    return p;
}

void parser_destroy(Parser *p)
{
    if (!p) return;
    fclose(p->fp);
    free(p);
}

static ParsedToken make(TokenType t, const char *v, int line)
{
    ParsedToken tk;
    tk.type = t;
    tk.line = line;
    strncpy(tk.value, v, sizeof(tk.value) - 1);
    tk.value[sizeof(tk.value) - 1] = '\0';
    return tk;
}

/* ── Read a single-line comment starting after // ────────────────────────── */
static ParsedToken read_sl_comment(Parser *p)
{
    char buf[1024] = "//";
    int pos = 2, c;
    while ((c = fgetc(p->fp)) != EOF && c != '\n') {
        if (pos < 1022) buf[pos++] = (char)c;
    }
    if (c == '\n') p->line++;
    buf[pos] = '\0';
    p->state = P_STATE_IDLE;
    return make(TOKEN_COMMENT, buf, p->line - (c == '\n' ? 1 : 0));
}

/* ── Read a multi-line comment starting after /* ─────────────────────────── */
static ParsedToken read_ml_comment(Parser *p)
{
    char buf[1024] = "/*";
    int pos = 2, c, prev = 0;
    int start_line = p->line;
    while ((c = fgetc(p->fp)) != EOF) {
        if (c == '\n') p->line++;
        if (pos < 1022) buf[pos++] = (char)c;
        if (prev == '*' && c == '/') break;
        prev = c;
    }
    buf[pos] = '\0';
    p->state = P_STATE_IDLE;
    return make(TOKEN_COMMENT, buf, start_line);
}

/* ── Read preprocessor directive ─────────────────────────────────────────── */
static ParsedToken read_preproc(Parser *p)
{
    char buf[1024] = "#";
    int pos = 1, c;
    int start_line = p->line;

    while ((c = fgetc(p->fp)) != EOF && c != '\n') {
        if (pos < 1022) buf[pos++] = (char)c;
    }
    if (c == '\n') p->line++;
    buf[pos] = '\0';

    /* Check if this is a #include with a header file */
    TokenType tt = TOKEN_PREPROCESSOR;
    if (strncmp(buf, "#include", 8) == 0) {
        char *lt = strchr(buf, '<');
        char *qt = strchr(buf + 8, '"');
        if (lt || qt) tt = TOKEN_HEADER;
    }

    p->state = P_STATE_IDLE;
    return make(tt, buf, start_line);
}

/* ── Read string literal ─────────────────────────────────────────────────── */
static ParsedToken read_string(Parser *p)
{
    char buf[1024] = "\"";
    int pos = 1, c;
    int start_line = p->line;
    while ((c = fgetc(p->fp)) != EOF) {
        if (c == '\\') {
            if (pos < 1021) buf[pos++] = '\\';
            int nc = fgetc(p->fp);
            if (nc != EOF && pos < 1022) buf[pos++] = (char)nc;
            continue;
        }
        if (pos < 1022) buf[pos++] = (char)c;
        if (c == '"') break;
        if (c == '\n') p->line++;
    }
    buf[pos] = '\0';
    p->state = P_STATE_IDLE;
    return make(TOKEN_STRING, buf, start_line);
}

/* ── Read character literal ──────────────────────────────────────────────── */
static ParsedToken read_char(Parser *p)
{
    char buf[16] = "'";
    int pos = 1, c;
    int start_line = p->line;
    while ((c = fgetc(p->fp)) != EOF) {
        if (c == '\\') {
            if (pos < 13) buf[pos++] = '\\';
            int nc = fgetc(p->fp);
            if (nc != EOF && pos < 14) buf[pos++] = (char)nc;
            continue;
        }
        if (pos < 14) buf[pos++] = (char)c;
        if (c == '\'') break;
    }
    buf[pos] = '\0';
    p->state = P_STATE_IDLE;
    return make(TOKEN_CHARACTER, buf, start_line);
}

/* ── Read identifier or keyword ──────────────────────────────────────────── */
static ParsedToken read_word(Parser *p, int first)
{
    char buf[256];
    buf[0] = (char)first;
    int pos = 1, c;
    while ((c = fgetc(p->fp)) != EOF && (isalnum(c) || c == '_')) {
        if (pos < 254) buf[pos++] = (char)c;
    }
    if (c != EOF) ungetc(c, p->fp);
    buf[pos] = '\0';
    p->state = P_STATE_IDLE;
    return make(is_keyword(buf) ? TOKEN_KEYWORD : TOKEN_IDENTIFIER, buf, p->line);
}

/* ── Read numeric literal ────────────────────────────────────────────────── */
static ParsedToken read_number(Parser *p, int first)
{
    char buf[128];
    buf[0] = (char)first;
    int pos = 1, c, dot = 0;
    if (first == '0') {
        int nc = fgetc(p->fp);
        if (nc == 'x' || nc == 'X') {
            buf[pos++] = (char)nc;
            while ((c = fgetc(p->fp)) != EOF && isxdigit(c))
                if (pos < 126) buf[pos++] = (char)c;
            if (c != EOF) ungetc(c, p->fp);
            buf[pos] = '\0';
            p->state = P_STATE_IDLE;
            return make(TOKEN_NUMBER, buf, p->line);
        }
        if (nc != EOF) ungetc(nc, p->fp);
    }
    while ((c = fgetc(p->fp)) != EOF) {
        if (isdigit(c)) { if (pos < 126) buf[pos++] = (char)c; }
        else if (c == '.' && !dot) { dot = 1; if (pos < 126) buf[pos++] = '.'; }
        else { ungetc(c, p->fp); break; }
    }
    buf[pos] = '\0';
    p->state = P_STATE_IDLE;
    return make(TOKEN_NUMBER, buf, p->line);
}

/* ── Read operator (1- or 2-char) ────────────────────────────────────────── */
static ParsedToken read_op(Parser *p, int first)
{
    char buf[4] = {(char)first, 0, 0, 0};
    int nc = fgetc(p->fp);
    if (nc != EOF) {
        /* Two-character operators */
        char two[3] = {(char)first, (char)nc, '\0'};
        const char *ops2[] = {"==","!=","<=",">=","++","--","&&","||",
                              "->","+=","-=","*=","/=","%=","<<",">>",NULL};
        for (int i = 0; ops2[i]; i++) {
            if (strcmp(ops2[i], two) == 0) {
                p->state = P_STATE_IDLE;
                return make(TOKEN_OPERATOR, two, p->line);
            }
        }
        ungetc(nc, p->fp);
    }
    p->state = P_STATE_IDLE;
    return make(TOKEN_OPERATOR, buf, p->line);
}

/* ── Public: get next token ──────────────────────────────────────────────── */
ParsedToken parser_next(Parser *p)
{
    int c;
    for (;;) {
        c = fgetc(p->fp);
        if (c == EOF) return make(TOKEN_EOF, "", p->line);

        if (c == '\n') {
            p->line++;
            /* Emit a text token for the newline so HTML preserves it */
            return make(TOKEN_TEXT, "\n", p->line - 1);
        }

        /* Whitespace / tabs */
        if (c == ' ' || c == '\t') {
            char ws[256];
            int wpos = 0;
            ws[wpos++] = (char)c;
            while ((c = fgetc(p->fp)) != EOF && (c == ' ' || c == '\t'))
                if (wpos < 254) ws[wpos++] = (char)c;
            if (c != EOF) ungetc(c, p->fp);
            ws[wpos] = '\0';
            return make(TOKEN_TEXT, ws, p->line);
        }

        /* Preprocessor */
        if (c == '#') {
            p->state = P_STATE_PREPROCESSOR_DIRECTIVE;
            return read_preproc(p);
        }

        /* Slash: comment or operator */
        if (c == '/') {
            int nc = fgetc(p->fp);
            if (nc == '/') { p->state = P_STATE_SINGLE_LINE_COMMENT; return read_sl_comment(p); }
            if (nc == '*') { p->state = P_STATE_MULTI_LINE_COMMENT;  return read_ml_comment(p); }
            if (nc != EOF) ungetc(nc, p->fp);
            return read_op(p, c);
        }

        if (c == '"')  { p->state = P_STATE_STRING_LITERAL;    return read_string(p); }
        if (c == '\'') { p->state = P_STATE_CHARACTER_LITERAL;  return read_char(p); }
        if (isalpha(c) || c == '_') { p->state = P_STATE_IDENTIFIER; return read_word(p, c); }
        if (isdigit(c)) { p->state = P_STATE_NUMERIC_LITERAL; return read_number(p, c); }

        /* Braces / delimiters as text */
        if (strchr("{}()[];,.", c)) {
            char s[2] = {(char)c, 0};
            return make(TOKEN_TEXT, s, p->line);
        }

        /* Operators */
        if (strchr("+-*%=<>!&|^~?:", c)) {
            p->state = P_STATE_OPERATOR;
            return read_op(p, c);
        }

        /* Anything else — plain text */
        {
            char s[2] = {(char)c, 0};
            return make(TOKEN_TEXT, s, p->line);
        }
    }
}
