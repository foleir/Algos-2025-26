#ifndef TESTS_H
#define TESTS_H

#include "overinput.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Функции для вывода результатов
void print_sscanf_result(const char* spec, const char* input, long expected, long got, int ok);
void print_fscanf_result(const char* spec, const char* input_desc, long expected, long got, int ok);

// Базовые тесты для oversscanf
int test_roman_sscanf(const char* input, int expected);
int test_zeckendorf_sscanf(const char* input, unsigned int expected);
int test_base_lower_sscanf(const char* input, int base, int expected);
int test_base_upper_sscanf(const char* input, int base, int expected);

// Тесты граничных случаев
int test_edge_cases_sscanf();

// Тесты для overfscanf из файла
int test_overfscanf_from_file();

#endif