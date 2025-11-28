#include <stdio.h>
#include <assert.h>
#include "brackets.h"

void run_tests() {
    printf("Running tests...\n\n");
    
    // Test 1: Correct brackets
    printf("Test 1: Correct brackets\n");
    BracketError result = check_brackets("(a + b) * [c - d] / {e ** f} + <g & h>");
    assert(result == BRACKETS_OK);
    printf("Passed: (a + b) * [c - d] / {e ** f} + <g & h>\n");
    
    // Test 2: Nested correct brackets
    printf("Test 2: Nested correct brackets\n");
    result = check_brackets("({[<>]})");
    assert(result == BRACKETS_OK);
    printf("Passed: ({[<>]})\n");
    
    // Test 3: Unmatched opening bracket
    printf("Test 3: Unmatched opening bracket\n");
    result = check_brackets("(a + b * [c - d");
    assert(result == BRACKETS_UNMATCHED_OPEN);
    printf("Passed: (a + b * [c - d\n");
    
    // Test 4: Unmatched closing bracket
    printf("Test 4: Unmatched closing bracket\n");
    result = check_brackets("a + b) * c - d]");
    assert(result == BRACKETS_UNMATCHED_CLOSE);
    printf("Passed: a + b) * c - d]\n");
    
    // Test 5: Bracket type mismatch
    printf("Test 5: Bracket type mismatch\n");
    result = check_brackets("([)]");
    assert(result == BRACKETS_MISMATCH);
    printf("Passed: ([)]\n");
    
    // Test 6: Empty string
    printf("Test 6: Empty string\n");
    result = check_brackets("");
    assert(result == BRACKETS_EMPTY_STRING);
    printf("Passed: \"\"\n");
    
    // Test 7: Null pointer
    printf("Test 7: Null pointer\n");
    result = check_brackets(NULL);
    assert(result == BRACKETS_NULL_POINTER);
    printf("Passed: NULL\n");
    
    // Test 8: String without brackets
    printf("Test 8: String without brackets\n");
    result = check_brackets("Hello World 123!");
    assert(result == BRACKETS_OK);
    printf("Passed: Hello World 123!\n");
    
    // Test 9: Complex nesting (FIXED - removed angle brackets used as operators)
    printf("Test 9: Complex nesting\n"); 
    result = check_brackets("if (x == 0) { for (i = 0; i n; i++) { a[i] = (i * 2) + 1; } }");
    assert(result == BRACKETS_OK);
    printf("Passed: complex expression\n");
    
    // Test 10: Incorrect sequence
    printf("Test 10: Incorrect sequence\n");
    result = check_brackets("({[}])");
    assert(result == BRACKETS_MISMATCH);
    printf("Passed: ({[}])\n");
    
    printf("\nAll tests passed successfully!\n");
}

int main() {
    run_tests();
    return 0;
}