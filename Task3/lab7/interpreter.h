#ifndef INTERPRETER_H
#define INTERPRETER_H

#include "errors.h"
#include <stdio.h>

#define VAR_COUNT 26

typedef struct {
    int initialized[VAR_COUNT]; // флвги инициализации
    int values[VAR_COUNT];
    FILE *log_file;
} Interpreter;

void init_interpreter(Interpreter *interp, const char *log_filename);
ErrorCode process_line(Interpreter *interp, const char *line);
void close_interpreter(Interpreter *interp);

#endif
