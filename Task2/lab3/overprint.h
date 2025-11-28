#ifndef OVERPRINT_H
#define OVERPRINT_H

#include <stdio.h>
#include <stdarg.h>

typedef enum {
    OPRINT_OK,
    OPRINT_ERR_INVALID_FLAG,
    OPRINT_ERR_INVALID_BASE,
    OPRINT_ERR_NULL_POINTER, 
    OPRINT_MEM_ERR
} oprint_error;

oprint_error overfprintf(FILE *stream, const char *format, ...);
oprint_error oversprintf(char *buffer, const char *format, ...);

#endif // OVERPRINT_H
