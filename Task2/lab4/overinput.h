#ifndef OVERINPUT_H
#define OVERINPUT_H

#include <stdio.h>
#include <stdarg.h>

typedef enum {
    OSCAN_OK,
    OSCAN_ERR_INVALID_FLAG,
    OSCAN_ERR_NULL_POINTER,
    OSCAN_ERR_INVALID_INPUT
} oscan_error;

oscan_error overfscanf(FILE *stream, const char *format, ...);
oscan_error oversscanf(const char *str, const char *format, ...);

#endif // OVERINPUT_H