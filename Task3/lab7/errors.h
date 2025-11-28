#ifndef ERRORS_H
#define ERRORS_H

typedef enum {
    ERR_OK = 0,
    ERR_UNKNOWN_COMMAND,
    ERR_INVALID_VARIABLE,
    ERR_DIV_BY_ZERO,
    ERR_SYNTAX,
    ERR_FILE,
    ERR_NULL_PTR,
} ErrorCode;

#endif
