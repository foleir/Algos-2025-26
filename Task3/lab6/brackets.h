#ifndef BRACKETS_H
#define BRACKETS_H

// Перечисление для кодов ошибок
typedef enum {
    BRACKETS_OK = 0,           // Скобки сбалансированы
    BRACKETS_UNMATCHED_OPEN,    // Несовпадающая открывающая скобка
    BRACKETS_UNMATCHED_CLOSE,   // Несовпадающая закрывающая скобка
    BRACKETS_MISMATCH,          // Несоответствие типов скобок
    BRACKETS_EMPTY_STRING,      // Пустая строка
    BRACKETS_NULL_POINTER       // Нулевой указатель
} BracketError;

// Функция проверки сбалансированности скобок
BracketError check_brackets(const char *str);

// Функция для получения текстового описания ошибки
const char* get_error_message(BracketError error);

#endif // BRACKETS_H