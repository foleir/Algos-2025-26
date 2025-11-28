#include "tests.h"

void print_sscanf_result(const char* spec, const char* input, long expected, long got, int ok) {
    if (input[0] == '\0') {
        printf("[oversscanf %s] Input: \"(empty)\", Expected: %ld, Got: %ld -> %s\n",
               spec, expected, got, ok ? "OK" : "FAIL");
    } else {
        printf("[oversscanf %s] Input: \"%s\", Expected: %ld, Got: %ld -> %s\n",
               spec, input, expected, got, ok ? "OK" : "FAIL");
    }
}

void print_fscanf_result(const char* spec, const char* input_desc, long expected, long got, int ok) {
    printf("[overfscanf %s] Input: %s, Expected: %ld, Got: %ld -> %s\n",
           spec, input_desc, expected, got, ok ? "OK" : "FAIL");
}

int test_roman_sscanf(const char* input, int expected) {
    int result = -1;
    oscan_error err = oversscanf(input, "%Ro", &result);
    int ok = (err == OSCAN_OK && result == expected);
    print_sscanf_result("%Ro", input, expected, result, ok);
    return ok ? 0 : 1;
}

int test_zeckendorf_sscanf(const char* input, unsigned int expected) {
    unsigned int result = 0;
    oscan_error err = oversscanf(input, "%Zr", &result);
    int ok = (err == OSCAN_OK && result == expected);
    print_sscanf_result("%Zr", input, expected, result, ok);
    return ok ? 0 : 1;
}

int test_base_lower_sscanf(const char* input, int base, int expected) {
    int result = -1;
    oscan_error err = oversscanf(input, "%Cv", &result, base);
    int ok = (err == OSCAN_OK && result == expected);
    printf("[oversscanf %%Cv] Input: \"%s\" (base %d), Expected: %d, Got: %d -> %s\n",
           input, base, expected, result, ok ? "OK" : "FAIL");
    return ok ? 0 : 1;
}

int test_base_upper_sscanf(const char* input, int base, int expected) {
    int result = -1;
    oscan_error err = oversscanf(input, "%CV", &result, base);
    int ok = (err == OSCAN_OK && result == expected);
    printf("[oversscanf %%CV] Input: \"%s\" (base %d), Expected: %d, Got: %d -> %s\n",
           input, base, expected, result, ok ? "OK" : "FAIL");
    return ok ? 0 : 1;
}

int test_edge_cases_sscanf() {
    int fails = 0;

    // 1. Invalid Roman
    int r1; oscan_error e1 = oversscanf("ABC", "%Ro", &r1);
    int ok1 = (e1 != OSCAN_OK || r1 == 0);
    print_sscanf_result("%Ro", "ABC", 0, r1, ok1);
    if (!ok1) fails++;

    // 2. Empty string for Roman
    int r2; oscan_error e2 = oversscanf("", "%Ro", &r2);
    int ok2 = (e2 != OSCAN_OK || r2 == 0);
    print_sscanf_result("%Ro", "", 0, r2, ok2);
    if (!ok2) fails++;

    // 3. Zeckendorf without trailing '1'
    unsigned int z1;
    oscan_error e3 = oversscanf("10010", "%Zr", &z1);
    int ok3 = (e3 != OSCAN_OK || z1 == 0);
    print_sscanf_result("%Zr", "10010", 0, z1, ok3);
    if (!ok3) fails++;

    // 4. Base = 1 → should use base 10
    int b1; oscan_error e4 = oversscanf("123", "%Cv", &b1, 1);
    int ok4 = (e4 == OSCAN_OK && b1 == 123);
    printf("[oversscanf %%Cv] Input: \"123\" (base 1), Expected: 123, Got: %d -> %s\n",
           b1, ok4 ? "OK" : "FAIL");
    if (!ok4) fails++;

    // 5. Base = 100 → should use base 10
    int b2; oscan_error e5 = oversscanf("999", "%Cv", &b2, 100);
    int ok5 = (e5 == OSCAN_OK && b2 == 999);
    printf("[oversscanf %%Cv] Input: \"999\" (base 100), Expected: 999, Got: %d -> %s\n",
           b2, ok5 ? "OK" : "FAIL");
    if (!ok5) fails++;

    // 6. Invalid digit in valid base: "z" in base 10 → 0
    int b3; oscan_error e6 = oversscanf("z", "%Cv", &b3, 10);
    int ok6 = (e6 == OSCAN_OK && b3 == 0);
    printf("[oversscanf %%Cv] Input: \"z\" (base 10), Expected: 0, Got: %d -> %s\n",
           b3, ok6 ? "OK" : "FAIL");
    if (!ok6) fails++;

    return fails;
}

int test_overfscanf_from_file() {
    FILE *f = fopen("test.txt", "r");
    if (!f) {
        printf(" ERROR: Cannot open 'test.txt'.\n");
        return 13; // max possible fails
    }

    int fails = 0;

    // --- Basic cases ---
    int v; unsigned int u;

    // 1. XIV → 14
    overfscanf(f, "%Ro", &v);
    print_fscanf_result("%Ro", "\"XIV\"", 14, v, v == 14);
    if (v != 14) fails++;

    // 2. I → 1
    overfscanf(f, "%Ro", &v);
    print_fscanf_result("%Ro", "\"I\"", 1, v, v == 1);
    if (v != 1) fails++;

    // 3. "1" → 0
    overfscanf(f, "%Zr", &u);
    print_fscanf_result("%Zr", "\"1\"", 0, u, u == 0);
    if (u != 0) fails++;

    // 4. "11" → 1
    overfscanf(f, "%Zr", &u);
    print_fscanf_result("%Zr", "\"11\"", 1, u, u == 1);
    if (u != 1) fails++;

    // 5. "1001011" → 19
    overfscanf(f, "%Zr", &u);
    print_fscanf_result("%Zr", "\"1001011\"", 19, u, u == 19);
    if (u != 19) fails++;

    // 6. "ff" base 16 → 255
    overfscanf(f, "%Cv", &v, 16);
    print_fscanf_result("%Cv", "\"ff\" (base 16)", 255, v, v == 255);
    if (v != 255) fails++;

    // 7. "FF" base 16 → 255
    overfscanf(f, "%CV", &v, 16);
    print_fscanf_result("%CV", "\"FF\" (base 16)", 255, v, v == 255);
    if (v != 255) fails++;

    // --- Edge cases ---
    printf("\n--- Testing overfscanf (edge cases) ---\n");
    // 8. Invalid Roman "ABC" → should not crash, likely 0
    int v8; 
    overfscanf(f, "%Ro", &v8);
    int ok8 = (v8 == 0);
    print_fscanf_result("%Ro", "\"ABC\"", 0, v8, ok8);
    if (!ok8) fails++;

    // 9. Zeckendorf without trailing '1'
    unsigned int u10;
    overfscanf(f, "%Zr", &u10);
    int ok10 = (u10 == 0);
    print_fscanf_result("%Zr", "\"10010\" (no trailing 1)", 0, u10, ok10);
    if (!ok10) fails++;

    // 10. "zz" in base 10 → 0
    int v11;
    overfscanf(f, "%Cv", &v11, 10);
    int ok11 = (v11 == 0);
    print_fscanf_result("%Cv", "\"zz\" (base 10)", 0, v11, ok11);
    if (!ok11) fails++;

    // 11. "ZZ" in base 10 → 0
    int v12;
    overfscanf(f, "%CV", &v12, 10);
    int ok12 = (v12 == 0);
    print_fscanf_result("%CV", "\"ZZ\" (base 10)", 0, v12, ok12);
    if (!ok12) fails++;

    // 12. Base 100 → treated as 10, "999" → 999
    int v13;
    overfscanf(f, "%Cv", &v13, 100);
    int ok13 = (v13 == 999);
    print_fscanf_result("%Cv", "\"999\" (base 100)", 999, v13, ok13);
    if (!ok13) fails++;

    fclose(f);
    return fails;
}