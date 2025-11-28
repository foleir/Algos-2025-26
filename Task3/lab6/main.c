#include <stdio.h>
#include <string.h>
#include "brackets.h"

#define MAX_INPUT_SIZE 1000

int main() {
    char input[MAX_INPUT_SIZE];
    
    printf("Brackets prog\n");
    printf("Brackets: () [] {} <>\n");
    printf("Print string (or 'quit' for exit):\n");
    
    while (1) {
        printf("> ");
        
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        
        // Удаляем символ новой строки
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }
        
        // Проверяем на команду выхода
        if (strcmp(input, "quit") == 0 || strcmp(input, "exit") == 0) {
            break;
        }
        
        // Проверяем скобки
        BracketError result = check_brackets(input);
        
        // Выводим результат
        printf("Result: %s\n", get_error_message(result));
        printf("\n");
    }
    
    printf("OK.\n");
    return 0;
}