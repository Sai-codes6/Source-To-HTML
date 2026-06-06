/*
 * Developer : Sai
 * Generated : 2026-01-01 00:00:00
 * Project   : Source To HTML Converter
 */

#ifndef HTML_WRITER_H
#define HTML_WRITER_H

#include <stdio.h>

typedef struct {
    FILE *fp;
} HtmlWriter;

HtmlWriter *html_writer_create(const char *output_path, const char *css_path,
                               const char *title);
void        html_writer_write_span(HtmlWriter *hw, const char *css_class,
                                   const char *text);
void        html_writer_write_text(HtmlWriter *hw, const char *text);
void        html_writer_close(HtmlWriter *hw);

#endif /* HTML_WRITER_H */
