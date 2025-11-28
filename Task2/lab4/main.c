#include "tests.h"

int main() {
    printf("========== LAB 4: overfscanf & oversscanf TESTS ==========\n\n");

    int fails = 0;

    // --- Basic tests: oversscanf ---
    printf("--- Testing oversscanf (basic cases) ---\n");
    fails += test_roman_sscanf("XIV", 14);
    fails += test_roman_sscanf("I", 1);
    fails += test_zeckendorf_sscanf("1", 0);
    fails += test_zeckendorf_sscanf("11", 1);
    fails += test_zeckendorf_sscanf("1001011", 19);
    fails += test_base_lower_sscanf("ff", 16, 255);
    fails += test_base_upper_sscanf("FF", 16, 255);
    printf("\n");

    // --- Edge case tests: oversscanf ---
    printf("--- Testing oversscanf (edge cases) ---\n");
    fails += test_edge_cases_sscanf();
    printf("\n");

    // --- overfscanf from file ---
    printf("\n--- Testing overfscanf (from 'test.txt') ---\n");
    fails += test_overfscanf_from_file();
    printf("\n");

    int total_tests = 7 + 5 + 13; // basic sscanf + edge sscanf + fscanf
    if (fails == 0) {
        printf(" All %d tests passed!\n", total_tests);
    } else {
        printf(" %d test(s) failed out of %d.\n", fails, total_tests);
    }
    printf("========================================================\n");
    return fails;
}