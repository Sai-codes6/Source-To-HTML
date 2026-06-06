/*
 * Developer : Sai
 * Generated : 2026-01-01 00:00:00
 * Project   : Source To HTML Converter
 */

#ifndef SOURCE2HTML_H
#define SOURCE2HTML_H

/* Convert a source file to syntax-highlighted HTML.
 * Returns 0 on success, -1 on error. */
int source2html_convert(const char *input_path,
                        const char *output_path,
                        const char *css_path);

#endif /* SOURCE2HTML_H */
