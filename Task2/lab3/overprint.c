#include "overprint.h"
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdint.h>


static oprint_error intToRoman(int num, char* res) {
    if (num <= 0 || num > 3999) {
        strcpy(res, "N/A");
        return OPRINT_ERR_INVALID_BASE;
    }
    int values[] = {1000, 900, 500, 400, 100, 90, 50, 40, 10, 9, 5, 4, 1};
    char* symbols[] = {"M", "CM", "D", "CD", "C", "XC", "L", "XL", "X", "IX", "V", "IV", "I"};
    char* result = res; 
    for (int i = 0; i < 13; i++) {
        while (num >= values[i]) {
            strcpy(result, symbols[i]);
            result += strlen(symbols[i]);
            num -= values[i];
        }
    }
    *result = '\0';
    return OPRINT_OK;
}

static void intToZeckendorf(unsigned int num, char* res) {
    unsigned int fib[50] = {1, 2};
    int count = 2;
    while (count < 50 && fib[count - 1] <= num) {
        fib[count] = fib[count - 1] + fib[count - 2];
        count++;
    } 
    
    char* result = res;
    int start = 0;
    for (int i = count - 1; i >= 0; i--) {
        if (fib[i] <= num) {
            *result++ = '1';
            num -= fib[i];
            start = 1;
        } else if (start) {
            *result++ = '0';
        }
    }
    *result++ = '1';
    *result = '\0';
}

static int intToBase(int num, int base, char* res, int upper) {
    if (res == NULL) return OPRINT_MEM_ERR;

    if (base < 2 || base > 36) base = 10;

    const char digits_lower[] = "0123456789abcdefghijklmnopqrstuvwxyz";
    const char digits_upper[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const char *digits = upper ? digits_upper : digits_lower;

    char reverse[65];
    int rev_index = 0;

    unsigned int unsigned_num;

    if (num < 0 && base == 2) {
        unsigned_num = (unsigned int)num;
    } else if (num < 0) {
        if (base != 10) {
            strcpy(res, "0");
            return OPRINT_ERR_INVALID_BASE;
        }
        unsigned_num = (unsigned int)(-num);
    } else {
        unsigned_num = (unsigned int)num;
    }
    if (unsigned_num == 0) {
        res[0] = '0';
        res[1] = '\0';
        return OPRINT_OK;
    }

    while (unsigned_num > 0 && rev_index < 64) {
        reverse[rev_index++] = digits[unsigned_num % base];
        unsigned_num /= base;
    }

    if (num < 0 && base == 10) {
        reverse[rev_index++] = '-';
    }

    // reverse string
    for (int j = 0; j < rev_index; j++) {
        res[j] = reverse[rev_index - 1 - j];
    }
    res[rev_index] = '\0';

    return OPRINT_OK;
}


static int strToInt(const char *str, int base) {
    if (str == NULL || *str == '\0') return OPRINT_ERR_NULL_POINTER;
    if (base < 2 || base > 36) base = 10;
    
    int result = 0;
    int sign = 1;
    const char *ptr = str;
    
    while (*ptr == ' ') ptr++;
    
    if (*ptr == '-') {
        if (base != 10) return 0; 
        sign = -1;
        ptr++;
    } else if (*ptr == '+') {
        ptr++;
    }
    
    while (*ptr) {
        char c = tolower(*ptr);
        int digit;
        if (c >= '0' && c <= '9') {
            digit = c - '0';
        } else if (c >= 'a' && c <= 'z') {
            digit = c - 'a' + 10;
        } else {
            break;
        }
        
        if (digit >= base) break;
        
        // Проверка на переполнение
        if (result > (INT_MAX - digit) / base) {
            return (sign == 1) ? INT_MAX : INT_MIN;
        }
        
        result = result * base + digit;
        ptr++;
    }
    
    return result * sign;
}

static void memory_dump(void *data, size_t size, char *output) {
    if (!data || !output) return;

    unsigned char *bytes = (unsigned char*)data;
    char *current = output;

    for (size_t byte_idx = 0; byte_idx < size; byte_idx++) {
        unsigned char b = bytes[byte_idx]; 

        for (int bit_idx = 7; bit_idx >= 0; bit_idx--) {
            *current++ = '0' + ((b >> bit_idx) & 1);
        }

        if (byte_idx < size - 1) {
            *current++ = ' ';
        }
    }

    *current = '\0';
}

static oprint_error process_format(FILE *stream, char *outbuf, const char *fmt, va_list args) {
    const char *current = fmt;
    char buffer[256];
    size_t outbuf_pos = 0;
    size_t outbuf_size = outbuf ? SIZE_MAX : 0; // Если outbuf NULL, то размер 0

    // Если outbuf передан, начинаем с пустой строки
    if (outbuf != NULL) {
        outbuf[0] = '\0';
    }

    while (*current) {
        if (*current != '%') {
            if (outbuf != NULL) {
                if (outbuf_pos < outbuf_size - 1) {
                    outbuf[outbuf_pos++] = *current;
                }
            } else {
                fputc(*current, stream);
            }
            current++;
            continue;
        }
        current++;

        // Случай '%%' - вывод процента
        if (*current == '%') {
            if (outbuf != NULL) {
                if (outbuf_pos < outbuf_size - 1) {
                    outbuf[outbuf_pos++] = '%';
                }
            } else {
                fputc('%', stream);
            }
            current++;
            continue;
        }

        if (strncmp(current, "Ro", 2) == 0) {
            int value = va_arg(args, int);
            intToRoman(value, buffer);
            current += 2;
        }
        else if (strncmp(current, "Zr", 2) == 0) {
            unsigned int value = va_arg(args, unsigned int);
            intToZeckendorf(value, buffer);
            current += 2;
        }
        else if (strncmp(current, "Cv", 2) == 0) {
            int value = va_arg(args, int);
            int base = va_arg(args, int);
            intToBase(value, base, buffer, 0);
            current += 2;
        }
        else if (strncmp(current, "CV", 2) == 0) {
            int value = va_arg(args, int);
            int base = va_arg(args, int);
            intToBase(value, base, buffer, 1);
            current += 2;
        }
        else if (strncmp(current, "to", 2) == 0) {
            char *string = va_arg(args, char*);
            int base = va_arg(args, int);
            int result = strToInt(string, base);
            sprintf(buffer, "%d", result);
            current += 2;
        }
        else if (strncmp(current, "TO", 2) == 0) {
            char *string = va_arg(args, char*);
            int base = va_arg(args, int);
            int result = strToInt(string, base);
            sprintf(buffer, "%d", result);
            current += 2;
        }
        else if (current[0] == 'm' && strchr("iudf", current[1]) != NULL) {
            switch (current[1]) {
                case 'i': {
                    int value = va_arg(args, int);
                    memory_dump(&value, sizeof(int), buffer);
                    break;
                }
                case 'u': { 
                    unsigned int value = va_arg(args, unsigned int);
                    memory_dump(&value, sizeof(unsigned int), buffer);
                    break;
                }
                case 'd': { 
                    double value = va_arg(args, double);
                    memory_dump(&value, sizeof(double), buffer);
                    break;
                }
                case 'f': { 
                    float value = (float)va_arg(args, double);
                    memory_dump(&value, sizeof(float), buffer);
                    break;
                }
            }
            current += 2;
        }
        else {
            switch (*current) {
                case 'd': {
                    int value = va_arg(args, int);
                    sprintf(buffer, "%d", value);
                    break;
                }
                case 'u': {
                    unsigned int value = va_arg(args, unsigned int);
                    sprintf(buffer, "%u", value);
                    break;
                }
                case 'f': {
                    double value = va_arg(args, double);
                    sprintf(buffer, "%f", value);
                    break;
                }
                case 'c': {
                    char character = (char)va_arg(args, int);
                    buffer[0] = character;
                    buffer[1] = '\0';
                    break;
                }
                case 's': {
                    char *string = va_arg(args, char*);
                    strcpy(buffer, string);
                    break;
                }
                default:
                    return OPRINT_ERR_INVALID_FLAG;
            }
            current++;
        }

        // Вывод результата обработки спецификатора с проверкой границ
        size_t buffer_len = strlen(buffer);
        
        if (outbuf != NULL) {
            if (outbuf_pos + buffer_len < outbuf_size - 1) {
                strcpy(outbuf + outbuf_pos, buffer);
                outbuf_pos += buffer_len;
            } else {
                return OPRINT_MEM_ERR;
            }
        } else {
            fputs(buffer, stream);
        }
    }
    if (outbuf != NULL) {
        outbuf[outbuf_pos] = '\0';
    }

    return OPRINT_OK;
}

oprint_error overfprintf(FILE *stream, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    
    // stream - куда выводить, NULL - не использовать буфер
    oprint_error result = process_format(stream, NULL, fmt, args);
    
    va_end(args);
    return result;
}

// Вывод в строку (как sprintf)  
oprint_error oversprintf(char *buf, const char *fmt, ...) {
    if (buf == NULL) {
        return OPRINT_ERR_NULL_POINTER;
    }
    
    // Начинаем с пустой строки
    buf[0] = '\0';
    
    va_list args;
    va_start(args, fmt);
    
    // NULL - не использовать поток, buf - куда выводить
    oprint_error result = process_format(NULL, buf, fmt, args);
    
    va_end(args);
    return result;
}