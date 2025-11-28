#include "test.h"
#include <stdio.h>
#include <string.h>

// Структура для наглядного теста
typedef struct {
    double value;
    const char* expected; // "finite" или "infinite"
} FractionTest;

// Функция для одного теста
void runTestCase(int base, const FractionTest* tests, size_t n, double eps) {
    printf("=== Test Case: Base %d ===\n", base);

    printf("Input fractions: ");
    for (size_t i = 0; i < n; ++i) {
        printf("%.10g ", tests[i].value);
    }
    printf("\n");

    printf("Expected: ");
    for (size_t i = 0; i < n; ++i) {
        printf("%s ", tests[i].expected);
    }
    printf("\n");

    printf("Actual:   ");
    for (size_t i = 0; i < n; ++i) {
        int finite_flag = 0;
        Status st = isFiniteFraction(tests[i].value, base, eps, &finite_flag);
        if (st != STATUS_OK) {
            printf("Error ");
        } else {
            printf("%s ", finite_flag ? "finite" : "infinite");
        }
    }
    printf("\n\n");
}

void runTests() {
    printf("=== Running Fraction Tests ===\n\n");

    // Test 1: Base 20
    FractionTest test1[] = {
        {0.04, "finite"},
        {0.333,  "finite"},
        {0.3333, "finite"}
    };
    runTestCase(20, test1, 3, 1e-7);

    // Test 2: Base 10
    FractionTest test2[] = {
        {0.25, "finite"},
        {0.001,  "finite"},
        {0.777, "finite"}
    };
    runTestCase(10, test2, 3, 1e-7);

    // Test 3: Base 21
    FractionTest test3[] = {
        {0.21, "infinite"},
        {0.117, "infinite"},
        {0.7563, "infinite"}
    };
    runTestCase(21, test3, 3, 1e-7);

    // Test 4: Base 25
    FractionTest test4[] = {
        {0.205, "infinite"},
        {0.04, "finite"},
        {0.5555, "infinite"}
    };
    runTestCase(25, test4, 3, 1e-7);

    // Test 5: Boundary cases
    FractionTest test5[] = {
        {0.0, "Error"},
        {1.0, "Error"},
        {-0.5, "Error"},
        {1.5, "Error"}
    };
    runTestCase(10, test5, 4, 1e-7);

    // Test 6: Invalid base
    FractionTest test6[] = {
        {0.1, "Error"},
        {0.2, "Error"}
    };
    runTestCase(1, test6, 2, 1e-7);

    printf("=== All Tests Completed ===\n");
}
