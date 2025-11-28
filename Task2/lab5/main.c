#include <stdio.h>
#include "replacer.h"

int main() {
    // run_all_tests();
    
    // char input_path[256], output_path[256];
    // printf("Path to input file: ");
    // scanf("%255s", input_path);
    // printf("Path to output file: ");
    // scanf("%255s", output_path);
    char input_path[256] = "input.txt\0";
    char output_path[256] = "output.txt\0";
    ErrorCode result = format_text(input_path, output_path);
    switch (result) {
        case ERR_OK:
            printf("Success.\n");
            break;
        case ERR_INPUT_FILE:
            fprintf(stderr, "Error. Can't open input file.\n");
            break;
        case ERR_OUTPUT_FILE:
            fprintf(stderr, "Error. Can't open output file\n");
            break;
        case ERR_MEMORY:
            fprintf(stderr, "Memory error.\n");
            break;
        default:
            fprintf(stderr, "Unknown error\n");
            break;
    }
    return 0;
}
