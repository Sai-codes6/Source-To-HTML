# Developer : Sai
# Project   : Source To HTML Converter
CC     = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
SRCS   = main.c parser.c events.c source2html.c html_writer.c
TARGET = src2html

.PHONY: all clean
all: $(TARGET)
$(TARGET): $(SRCS) parser.h events.h source2html.h html_writer.h token_types.h
	$(CC) $(CFLAGS) -o $@ $(SRCS)
clean:
	rm -f $(TARGET) *.o *.html
