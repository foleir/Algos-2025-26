#include <stdio.h>
#include <stdlib.h>
#include "fraction.h"
#include "test.h"

void printStatus(Status code) {
    switch (code) {
        case STATUS_OK: 
            break;
        case STATUS_INVALID_BASE:
            printf("Error. Invalid base (<2)\n");
            break;
        case STATUS_INVALID_FRACTION:
            printf("Error. Fraction range is (0; 1).\n");
            break;
        case STATUS_NULL:
            printf("Error. Nullptr\n");
            break;
        case STATUS_NO_DATA:
            printf("Error. No data\n");
            break;
        case STATUS_MEMORY_ERR:
            printf("Memory error.\n");
            break;
        case STATUS_CALC_ERR:
            printf("Calculation error\n");
            break;
        default:
            printf("Undefined error\n");
    }
}

int main(int argc, char *argv[]) {
    runTests();
    // if (argc < 4) {
    //     printf("Usage: %s <base> <eps> <fraction1> [fraction2 ...]\n", argv[0]);
    //     return STATUS_NO_DATA;
    // }

    // int base = atoi(argv[1]);
    // if (base < 2) {
    //     printStatus(STATUS_INVALID_BASE);
    //     return STATUS_INVALID_BASE;
    // }

    // double eps = atof(argv[2]);
    // if (eps <= 0) {
    //     printf("Error: ε must be > 0\n");
    //     return STATUS_INVALID_FRACTION;
    // }

    // size_t n = argc - 3;
    // double *arr = malloc(n * sizeof(double));
    // if (!arr) {
    //     printStatus(STATUS_MEMORY_ERR);
    //     return STATUS_MEMORY_ERR;
    // }

    // for (size_t i = 0; i < n; ++i) {
    //     char *end;
    //     arr[i] = strtod(argv[i + 3], &end);
    //     if (*end != '\0' || arr[i] <= 0.0 || arr[i] >= 1.0) {
    //         printf("Error. Invalid value '%s' (0 < x < 1)\n", argv[i + 3]);
    //         free(arr);
    //         return STATUS_INVALID_FRACTION;
    //     }
    // }

    // Status st = checkFractions(base, arr, n, eps);
    // printStatus(st);

    // free(arr);
    // return st;
}
