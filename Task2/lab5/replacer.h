#ifndef FILE_H
#define FILE_H

#include <stdio.h>

#define MAX_LINE_LEN 1024

#define MAX_OUTPUT_LINE 80

typedef enum {
    ERR_OK = 0,
    ERR_INPUT_FILE,
    ERR_OUTPUT_FILE,
    ERR_MEMORY,
    ERR_UNKNOWN
} ErrorCode;

ErrorCode format_text(const char *input_path, const char *output_path);

#endif
