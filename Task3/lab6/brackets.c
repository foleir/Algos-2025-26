#include "brackets.h"
#include <stdio.h>
#include <string.h>

#define STACK_SIZE 1000

// Структура стека для хранения скобок
typedef struct {
    char data[STACK_SIZE];
    int top;
} Stack;

// Инициализация стека
void init_stack(Stack *stack) {
    stack->top = -1;
}

// Проверка на пустой стек
int is_empty(Stack *stack) {
    return stack->top == -1;
}

// Добавление элемента в стек
int push(Stack *stack, char c) {
    if (stack->top >= STACK_SIZE - 1) {
        return 0; // Переполнение стека
    }
    stack->data[++stack->top] = c;
    return 1;
}

// Извлечение элемента из стека
char pop(Stack *stack) {
    if (is_empty(stack)) {
        return '\0';
    }
    return stack->data[stack->top--];
}

// Получение верхнего элемента без извлечения
char peek(Stack *stack) {
    if (is_empty(stack)) {
        return '\0';
    }
    return stack->data[stack->top];
}

// Проверка, является ли символ открывающей скобкой
int is_open_bracket(char c) {
    return c == '(' || c == '[' || c == '{' || c == '<';
}

// Проверка, является ли символ закрывающей скобкой
int is_close_bracket(char c) {
    return c == ')' || c == ']' || c == '}' || c == '>';
}

// Получение соответствующей закрывающей скобки
char get_matching_close(char open_bracket) {
    switch (open_bracket) {
        case '(': return ')';
        case '[': return ']';
        case '{': return '}';
        case '<': return '>';
        default: return '\0';
    }
}

// Получение соответствующей открывающей скобки
char get_matching_open(char close_bracket) {
    switch (close_bracket) {
        case ')': return '(';
        case ']': return '[';
        case '}': return '{';
        case '>': return '<';
        default: return '\0';
    }
}

// Основная функция проверки скобок
BracketError check_brackets(const char *str) {
    if (str == NULL) {
        return BRACKETS_NULL_POINTER;
    }
    
    if (strlen(str) == 0) {
        return BRACKETS_EMPTY_STRING;
    }
    
    Stack stack;
    init_stack(&stack);
    
    for (int i = 0; str[i] != '\0'; i++) {
        char current = str[i];
        
        if (is_open_bracket(current)) {
            // Добавляем открывающую скобку в стек
            if (!push(&stack, current)) {
                return BRACKETS_UNMATCHED_OPEN; // Переполнение стека
            }
        } 
        else if (is_close_bracket(current)) {
            if (is_empty(&stack)) {
                // Закрывающая скобка без соответствующей открывающей
                return BRACKETS_UNMATCHED_CLOSE;
            }
            
            char top = pop(&stack);
            char expected_open = get_matching_open(current);
            
            if (top != expected_open) {
                // Несоответствие типов скобок
                return BRACKETS_MISMATCH;
            }
        }
    }
    
    // Если стек не пуст, есть несовпадающие открывающие скобки
    if (!is_empty(&stack)) {
        return BRACKETS_UNMATCHED_OPEN;
    }
    
    return BRACKETS_OK;
}

// Функция для получения текстового описания ошибки
const char* get_error_message(BracketError error) {
    switch (error) {
        case BRACKETS_OK:
            return "Brackets are balanced correctly";
        case BRACKETS_UNMATCHED_OPEN:
            return "Unmatched opening bracket found";
        case BRACKETS_UNMATCHED_CLOSE:
            return "Unmatched closing bracket found";
        case BRACKETS_MISMATCH:
            return "Bracket type mismatch detected";
        case BRACKETS_EMPTY_STRING:
            return "Empty string provided";
        case BRACKETS_NULL_POINTER:
            return "Null pointer provided";
        default:
            return "Unknown error";
    }
}