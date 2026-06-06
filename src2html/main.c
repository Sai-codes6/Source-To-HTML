/*
 * Developer : Sai
 * Generated : 2026-01-01 00:00:00
 * Project   : Source To HTML Converter
 */

#include "source2html.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_usage(const char *prog)
{
    fprintf(stderr,
        "Usage: %s <input.c> [output.html] [styles.css]\n\n"
        "  input.c      C source file to convert\n"
        "  output.html   Output HTML file (default: <input>.html)\n"
        "  styles.css    CSS stylesheet path (default: styles.css)\n",
        prog);
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    const char *input  = argv[1];
    const char *css    = (argc >= 4) ? argv[3] : "styles.css";

    /* Build default output name if not provided */
    char output_buf[512] = {0};
    if (argc >= 3) {
        strncpy(output_buf, argv[2], sizeof(output_buf) - 1);
    } else {
        strncpy(output_buf, input, sizeof(output_buf) - 6);
        char *dot = strrchr(output_buf, '.');
        if (dot) *dot = '\0';
        strncat(output_buf, ".html", sizeof(output_buf) - strlen(output_buf) - 1);
    }

    printf("Converting: %s -> %s\n", input, output_buf);

    int result = source2html_convert(input, output_buf, css);

    if (result == 0)
        printf("Done. Open '%s' in a browser.\n", output_buf);
    else
        fprintf(stderr, "Conversion failed.\n");

    return result == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
