#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "interpreter.h"

static int evaluate_expr(Interpreter *interp, const char *expr, ErrorCode *err);
static int power(int base, int exp);

void init_interpreter(Interpreter *interp, const char *log_filename) {
    memset(interp->initialized, 0, sizeof(interp->initialized)); // помечаем все переменные как неинициализированные
    memset(interp->values, 0, sizeof(interp->values));
    interp->log_file = fopen(log_filename, "w");
}

void close_interpreter(Interpreter *interp) {
    if (interp->log_file)
        fclose(interp->log_file);
}

static void log_state(Interpreter *interp, int line_num, const char *cmd, const char *desc) {
    fprintf(interp->log_file, "[%d]\n%s | ", line_num, cmd);

    int first = 1;
    for (int i = 0; i < VAR_COUNT; i++) {
        if (interp->initialized[i]) {
            if (!first) fprintf(interp->log_file, ", ");
            fprintf(interp->log_file, "%c=%d", 'A' + i, interp->values[i]);
            first = 0;
        }
    }

    fprintf(interp->log_file, " | %s\n", desc);
}

// Преобразование буквы в индекс переменной
static int parse_variable(char c) {
    if (c >= 'A' && c <= 'Z') return c - 'A';
    return -1;
}

static int power(int base, int exp) {
    int result = 1;
    while (exp) {
        if (exp & 1) result *= base;
        base *= base;
        exp >>= 1;
    }
    return result;
}

static int skip_spaces(const char **str) {
    while (**str && isspace(**str)) (*str)++;
    return 0;
}

// Разбор атомарных элементов: переменные и числа
static int evaluate_factor(Interpreter *interp, const char **str, ErrorCode *err) {
    skip_spaces(str);

    if (isalpha(**str)) {
        int id = parse_variable(**str);
        (*str)++;
        if (id < 0 || !interp->initialized[id]) {
            *err = ERR_INVALID_VARIABLE;
            return 0;
        }
        return interp->values[id];
    }

    if (isdigit(**str) || (**str == '-' && isdigit((*str)[1]))) {
        int val = strtol(*str, (char **)str, 10);
        return val;
    }

    *err = ERR_SYNTAX;
    return 0;
}

// Разбор операций возведения в степень (^)
static int evaluate_power(Interpreter *interp, const char **str, ErrorCode *err) {
    int left = evaluate_factor(interp, str, err);
    if (*err) return 0;

    skip_spaces(str);
    while (**str == '^') {
        (*str)++;
        int right = evaluate_factor(interp, str, err);
        if (*err) return 0;
        left = power(left, right);
        skip_spaces(str);
    }
    return left;
}

// Разбор операций умножения и деления (*, /)
static int evaluate_term(Interpreter *interp, const char **str, ErrorCode *err) {
    int left = evaluate_power(interp, str, err);
    if (*err) return 0;

    skip_spaces(str);

    while (**str == '*' || **str == '/') {
        char op = *(*str)++;
        int right = evaluate_power(interp, str, err);
        if (*err) return 0;

        if (op == '*') left *= right;
        else {
            if (right == 0) {
                *err = ERR_DIV_BY_ZERO;
                return 0;
            }
            left /= right;
        }
        skip_spaces(str);
    }
    return left;
}

// Разбор операций сложения и вычитания (+, -)
static int evaluate_expr(Interpreter *interp, const char *expr, ErrorCode *err) {
    const char *p = expr;
    int left = evaluate_term(interp, &p, err);
    if (*err) return 0;

    skip_spaces(&p);

    while (*p == '+' || *p == '-') {
        char op = *p++;
        int right = evaluate_term(interp, &p, err);
        if (*err) return 0;

        if (op == '+') left += right;
        else left -= right;

        skip_spaces(&p);
    }

    return left;
}

ErrorCode process_line(Interpreter *interp, const char *line) {
    static int line_num = 1;
    char cmd[256];
    strcpy(cmd, line);

    // удалить перенос строки для логирования
    cmd[strcspn(cmd, "\n")] = '\0';

    ErrorCode err = ERR_OK;

    const char *p = line;
    while (*p && isspace(*p)) p++;

    if (strncmp(p, "print", 5) == 0) {
        p += 5;
        while (*p && (*p == ' ' || *p == '\t' || *p == '(')) p++;

        if (!isalpha(*p)) return ERR_SYNTAX;
        int id = parse_variable(*p++);
        while (*p && *p != ')') p++;

        if (id < 0 || !interp->initialized[id]) return ERR_INVALID_VARIABLE;

        printf("%d\n", interp->values[id]);

        char desc[32];
        snprintf(desc, sizeof(desc), "Print %c", 'A' + id);
        log_state(interp, line_num++, cmd, desc);
        return ERR_OK;
    }

    if (isalpha(*p)) {
        int id = parse_variable(*p++);
        if (id < 0) return ERR_INVALID_VARIABLE;

        while (*p && isspace(*p)) p++;
        if (*p != '=') return ERR_SYNTAX;
        p++;

        // проверяем, есть ли арифметические операции
        const char *check = p;
        int is_arithmetic = 0;
        while (*check) {
            if (*check=='+' || *check=='-' || *check=='*' || *check=='/' || *check=='^') {
                is_arithmetic = 1;
                break;
            }
            check++;
        }

        int value = evaluate_expr(interp, p, &err);
        if (err != ERR_OK) return err;

        interp->initialized[id] = 1;
        interp->values[id] = value;

        log_state(interp, line_num++, cmd, is_arithmetic ? "Arithmetic operation" : "Assignment");
        return ERR_OK;
    }

    return ERR_UNKNOWN_COMMAND;
}
