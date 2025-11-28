#include "display.h"
#include "numbers.h"
#include <stdio.h>
#include <limits.h>

void displayConversions() {
    char output[OUTPUT_BUFFER_SIZE + 1];
    
    int testValues[] = {0, 1, -1, 15, -15, 16, -16,
         255, -255, 1024, -1024, 12345, -12345, INT_MAX, INT_MIN};
    int powers[] = {1, 2, 3, 4, 5};
    
    printf("Convesion number demo:\n\n");
    
    for (size_t i = 0; i < sizeof(testValues) / sizeof(testValues[0]); i++) {
        printf("Number: %d\n", testValues[i]);
        
        for (size_t j = 0; j < sizeof(powers) / sizeof(powers[0]); j++) {
            transformNumberSystem(testValues[i], powers[j], output);
            printf("Base 2^%d (%d): %s\n", 
                   powers[j], 1 << powers[j], output);
        }
        printf("\n");
    }
}