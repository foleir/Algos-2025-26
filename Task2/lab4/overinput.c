#include "overinput.h"
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <limits.h>

static int romanCharValue(char c) {
    switch (c) {
        case 'I': return 1;
        case 'V': return 5;
        case 'X': return 10;
        case 'L': return 50;
        case 'C': return 100;
        case 'D': return 500;
        case 'M': return 1000;
        default: return 0;
    }
}

static int romanToInt(const char *str) {
    if (!str || strlen(str) == 0) return 0;
    int total = 0;
    int prev = 0;
    for (int i = strlen(str) - 1; i >= 0; i--) {
        int val = romanCharValue(toupper(str[i]));
        if (val == 0) return 0; // недопустимый символ
        if (val < prev) total -= val;
        else total += val;
        prev = val;
    }
    return total;
}

// Парсит Цекендорфову запись: биты от младшего к старшему + завершающая 1
static unsigned int zeckendorfToInt(const char *str) {
    if (!str || strlen(str) == 0) return 0;

    int len = strlen(str);
    if (str[len - 1] != '1') return 0; // должна оканчиваться на 1

    // Генерируем последовательность Фибоначчи
    unsigned int fib[50] = {1, 2};
    int count = 2;
    while (count < 50 && fib[count - 1] <= UINT_MAX / 2) {
        fib[count] = fib[count - 1] + fib[count - 2];
        count++;
    }

    unsigned int result = 0;
    int fib_index = 0;

    // Читаем слева направо: первый символ — младший бит
    for (int i = 0; i < len - 1; i++) {
        if (str[i] == '1') {
            if (fib_index < count) {
                result += fib[fib_index];
            }
        }
        fib_index++;
    }
    return result;
}

// Парсит строку в число по основанию 
static long long strToBaseInt(const char *str, int base, int is_upper) {
    if (!str) return 0;
    long long res = 0;
    for (const char *p = str; *p; p++) {
        char c = *p;
        int digit;
        if (c >= '0' && c <= '9') {
            digit = c - '0';
        } else if (is_upper) {
            if (c >= 'A' && c <= 'Z') digit = c - 'A' + 10;
            else break; 
        } else {
            if (c >= 'a' && c <= 'z') digit = c - 'a' + 10;
            else break;
        }
        if (digit >= base) break; 
        res = res * base + digit;
    }
    return res;
}

static void skipWhitespace(FILE *stream, const char **str_ptr) {
    if (stream) {
        int c;
        while ((c = fgetc(stream)) != EOF && isspace(c));
        if (c != EOF) ungetc(c, stream);
    } else if (str_ptr && *str_ptr) {
        while (**str_ptr && isspace(**str_ptr)) (*str_ptr)++;
    }
}

// Читает следующее слово (до пробела или конца)
static char* readToken(FILE *stream, const char **str_ptr, char *buffer, size_t buf_size) {
    skipWhitespace(stream, str_ptr);
    size_t i = 0;
    if (stream) {
        int c;
        while (i < buf_size - 1 && (c = fgetc(stream)) != EOF && !isspace(c)) {
            buffer[i++] = (char)c;
        }
        if (c != EOF && !isspace(c)) ungetc(c, stream); // если не прочитали до конца
    } else if (str_ptr && *str_ptr) {
        while (i < buf_size - 1 && **str_ptr && !isspace(**str_ptr)) {
            buffer[i++] = *(*str_ptr)++;
        }
    }
    buffer[i] = '\0';
    return (i > 0) ? buffer : NULL;
}


static oscan_error process_input_format(FILE *stream, const char *input_str, const char *fmt, va_list args) {
    const char *current = fmt;
    const char *str_ptr = input_str;
    char token[256];

    while (*current) {
        if (*current != '%') {
            if (stream) {
                int c = fgetc(stream);
                if (c == EOF || c != *current) return OSCAN_ERR_INVALID_INPUT;
            } else if (str_ptr) {
                if (*str_ptr == '\0' || *str_ptr != *current) return OSCAN_ERR_INVALID_INPUT;
                str_ptr++;
            }
            current++;
            continue;
        }
        current++;

        if (*current == '%') {
            if (stream) {
                int c = fgetc(stream);
                if (c != '%') return OSCAN_ERR_INVALID_INPUT;
            } else if (str_ptr) {
                if (*str_ptr != '%') return OSCAN_ERR_INVALID_INPUT;
                str_ptr++;
            }
            current++;
            continue;
        }
        if (strncmp(current, "Ro", 2) == 0) {
            char *tok = readToken(stream, &str_ptr, token, sizeof(token));
            if (!tok) return OSCAN_ERR_INVALID_INPUT;
            int *ptr = va_arg(args, int*);
            if (!ptr) return OSCAN_ERR_NULL_POINTER;
            *ptr = romanToInt(tok);
            current += 2;
        }
        else if (strncmp(current, "Zr", 2) == 0) {
            char *tok = readToken(stream, &str_ptr, token, sizeof(token));
            if (!tok) return OSCAN_ERR_INVALID_INPUT;
            unsigned int *ptr = va_arg(args, unsigned int*);
            if (!ptr) return OSCAN_ERR_NULL_POINTER;
            *ptr = zeckendorfToInt(tok);
            current += 2;
        }
        else if (strncmp(current, "Cv", 2) == 0) {
            int *p = va_arg(args, int*);
            int base = va_arg(args, int);
            if (!p) return OSCAN_ERR_NULL_POINTER;
            if (base < 2 || base > 36) base = 10;
            char *tok = readToken(stream, &str_ptr, token, sizeof(token));
            if (!tok) return OSCAN_ERR_INVALID_INPUT;
            long long v = strToBaseInt(tok, base, 0); // lowercase
            *p = (v > INT_MAX) ? INT_MAX : (int)v;
            current += 2;
        }
        else if (strncmp(current, "CV", 2) == 0) {
            int *p = va_arg(args, int*);
            int base = va_arg(args, int);
            if (!p) return OSCAN_ERR_NULL_POINTER;
            if (base < 2 || base > 36) base = 10;
            char *tok = readToken(stream, &str_ptr, token, sizeof(token));
            if (!tok) return OSCAN_ERR_INVALID_INPUT;
            long long v = strToBaseInt(tok, base, 1); // uppercase
            *p = (v > INT_MAX) ? INT_MAX : (int)v;
            current += 2;
        }
        else {
            // Поддержка базовых флагов для тестов
            if (*current == 'd') {
                int *ptr = va_arg(args, int*);
                if (!ptr) return OSCAN_ERR_NULL_POINTER;
                if (stream) {
                    if (fscanf(stream, "%d", ptr) != 1) return OSCAN_ERR_INVALID_INPUT;
                } else {
                    int i = 0; 
                    if (sscanf(str_ptr, "%d%n", ptr, &i) != 1) return OSCAN_ERR_INVALID_INPUT;
                    str_ptr += i;
                }
                current++;
            }
            else if (*current == 's') {
                char *ptr = va_arg(args, char*);
                if (!ptr) return OSCAN_ERR_NULL_POINTER;
                if (stream) {
                    if (fscanf(stream, "%s", ptr) != 1) return OSCAN_ERR_INVALID_INPUT;
                } else {
                    int i = 0; 
                    if (sscanf(str_ptr, "%s%n", ptr, &i) != 1) return OSCAN_ERR_INVALID_INPUT;
                    str_ptr += i;
                }
                current++;
            }
            else {
                return OSCAN_ERR_INVALID_FLAG;
            }
        }
    }
    return OSCAN_OK;
}

oscan_error overfscanf(FILE *stream, const char *format, ...) {
    if (!stream || !format) return OSCAN_ERR_NULL_POINTER;
    va_list args;
    va_start(args, format);
    oscan_error res = process_input_format(stream, NULL, format, args);
    va_end(args);
    return res;
}

oscan_error oversscanf(const char *str, const char *format, ...) {
    if (!str || !format) return OSCAN_ERR_NULL_POINTER;
    va_list args;
    va_start(args, format);
    oscan_error res = process_input_format(NULL, str, format, args);
    va_end(args);
    return res;
}