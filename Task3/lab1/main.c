#include "numbers.h"
#include "display.h"
#include <stdio.h>

int main() {
    int choice;
    do {
        printf("Choose:\n");
        printf("1 - Demo\n");
        printf("2 - Manual number entry\n");
        printf("0 - Exit\n");
        printf("Your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: {
                printf("\n");
                displayConversions();
                break;
            }
            case 2: {
                int number, r;
                char result[OUTPUT_BUFFER_SIZE + 1];
                
                printf("\nNumber: ");
                scanf("%d", &number);
                printf(" r (1-5): ");
                scanf("%d", &r);
                
                if (r < 1 || r > 5) {
                    printf("Error: r must be (1 <= r <= 5) \n\n");
                    break;
                }
                
                transformNumberSystem(number, r, result);
                printf("Result: %d in base 2^%d (%d) = %s\n\n", 
                       number, r, 1 << r, result);
                break;
            }
            case 0: {
                printf("Exit.\n");
                break;
            }
            default: {
                printf("Wrong choice. Try again\n\n");
                break;
            }
        }
    } while (choice != 0);
    
    return 0;
}