/*
 * Developer : Sai
 * Generated : 2026-01-01 00:00:00
 * Project   : Source To HTML Converter
 */

#include "source2html.h"
#include "parser.h"
#include "events.h"
#include "html_writer.h"
#include <stdio.h>

/* ── Event callback: write each token to the HTML writer ─────────────────── */
static void token_to_html(const ParsedToken *token, void *user_data)
{
    HtmlWriter *hw = (HtmlWriter *)user_data;
    const char *cls = token_css_class(token->type);

    if (cls)
        html_writer_write_span(hw, cls, token->value);
    else
        html_writer_write_text(hw, token->value);
}

/* ── Public: orchestrate parser → dispatcher → writer ────────────────────── */
int source2html_convert(const char *input_path,
                        const char *output_path,
                        const char *css_path)
{
    Parser *p = parser_create(input_path);
    if (!p) {
        fprintf(stderr, "Cannot open source file: %s\n", input_path);
        return -1;
    }

    HtmlWriter *hw = html_writer_create(output_path,
                                        css_path ? css_path : "styles.css",
                                        input_path);
    if (!hw) {
        parser_destroy(p);
        fprintf(stderr, "Cannot create output file: %s\n", output_path);
        return -1;
    }

    EventDispatcher *ed = event_dispatcher_create(token_to_html, hw);
    if (!ed) {
        html_writer_close(hw);
        parser_destroy(p);
        return -1;
    }

    ParsedToken tok;
    do {
        tok = parser_next(p);
        if (tok.type != TOKEN_EOF)
            event_dispatch(ed, &tok);
    } while (tok.type != TOKEN_EOF);

    event_dispatcher_destroy(ed);
    html_writer_close(hw);
    parser_destroy(p);
    return 0;
}
