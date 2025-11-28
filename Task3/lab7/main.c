#include <stdio.h>
#include <string.h>
#include "interpreter.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *in = fopen(argv[1], "r");
    if (!in) {
        fprintf(stderr, "Error: cannot open input file %s\n", argv[1]);
        return 1;
    }

    Interpreter interp;
    init_interpreter(&interp, "trace.log");

    char line[256];

    while (fgets(line, sizeof(line), in)) {
        if (strlen(line) <= 1) continue;

        ErrorCode err = process_line(&interp, line);
        if (err != ERR_OK) {
            fprintf(stderr, "Error: %d in line: %s", err, line);
        }
    }

    fclose(in);
    close_interpreter(&interp);
    return 0;
}
