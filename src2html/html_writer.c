/*
 * Developer : Sai
 * Generated : 2026-01-01 00:00:00
 * Project   : Source To HTML Converter
 */

#include "html_writer.h"
#include <stdlib.h>
#include <string.h>

/* ── HTML-escape a single character ──────────────────────────────────────── */
static void write_escaped_char(FILE *fp, char c)
{
    switch (c) {
    case '<': fputs("&lt;",  fp); break;
    case '>': fputs("&gt;",  fp); break;
    case '&': fputs("&amp;", fp); break;
    case '"': fputs("&quot;",fp); break;
    default:  fputc(c, fp);
    }
}

/* ── Write escaped string ────────────────────────────────────────────────── */
static void write_escaped(FILE *fp, const char *s)
{
    while (*s) {
        write_escaped_char(fp, *s);
        s++;
    }
}

HtmlWriter *html_writer_create(const char *output_path, const char *css_path,
                               const char *title)
{
    FILE *fp = fopen(output_path, "w");
    if (!fp) return NULL;
    HtmlWriter *hw = malloc(sizeof(HtmlWriter));
    if (!hw) { fclose(fp); return NULL; }
    hw->fp = fp;

    fprintf(fp,
        "<!DOCTYPE html>\n"
        "<html lang=\"en\">\n"
        "<head>\n"
        "  <meta charset=\"UTF-8\">\n"
        "  <meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n"
        "  <title>%s</title>\n"
        "  <link rel=\"stylesheet\" href=\"%s\">\n"
        "</head>\n"
        "<body>\n"
        "<pre>\n",
        title ? title : "Source", css_path ? css_path : "styles.css");

    return hw;
}

void html_writer_write_span(HtmlWriter *hw, const char *css_class,
                            const char *text)
{
    if (!hw || !text) return;
    if (!css_class) {
        write_escaped(hw->fp, text);
        return;
    }
    fprintf(hw->fp, "<span class=\"%s\">", css_class);
    write_escaped(hw->fp, text);
    fputs("</span>", hw->fp);
}

void html_writer_write_text(HtmlWriter *hw, const char *text)
{
    if (!hw || !text) return;
    write_escaped(hw->fp, text);
}

void html_writer_close(HtmlWriter *hw)
{
    if (!hw) return;
    fprintf(hw->fp,
        "</pre>\n"
        "</body>\n"
        "</html>\n");
    fclose(hw->fp);
    free(hw);
}
