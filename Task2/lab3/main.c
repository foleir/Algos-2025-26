#include "overprint.h"
#include <stdio.h>
#include <limits.h>
#include <float.h>


int main() {
    char buf[512];
    char result[32];

    printf("========== EXTENDED FORMAT TESTS ==========\n\n");

    // ---------- %Ro ----------
    printf("[Roman numerals]\n");
    printf("Input: 0 | Expected: N/A | Output: ");
    overfprintf(stdout, "%Ro\n", 0, *result);

    printf("Input: 1 | Expected: I | Output: ");
    overfprintf(stdout, "%Ro\n", 1, *result);

    printf("Input: 3999 | Expected: MMMCMXCIX | Output: ");
    overfprintf(stdout, "%Ro\n", 3999, *result);

    printf("Input: -5 | Expected: N/A | Output: ");
    overfprintf(stdout, "%Ro\n\n", -5, *result);

    // ---------- %Zr ----------
    printf("[Zeckendorf representation]\n");
    printf("Input: 0 | Expected: 1 | Output: ");
    overfprintf(stdout, "%Zr\n", 0);

    printf("Input: 1 | Expected: 11 | Output: ");
    overfprintf(stdout, "%Zr\n", 1);

    printf("Input: 10 | Expected: 100101 | Output: ");
    overfprintf(stdout, "%Zr\n", 10);

    printf("Input: 1000 | Expected: 1010000010101 | Output: ");
    overfprintf(stdout, "%Zr\n\n", 1000);

    // ---------- %Cv / %CV ----------
    printf("[Convert int to base]\n");
    printf("Input: 255 base 2 | Expected: 11111111 | Output: ");
    overfprintf(stdout, "%Cv\n", 255, 2);

    printf("Input: -255 base 2 | Expected: 11111111111111111111111100000001 | Output: ");
    overfprintf(stdout, "%Cv\n", -255, 2);

    printf("Input: 12345 base 36 | Expected: 9ix | Output: ");
    overfprintf(stdout, "%Cv\n", 12345, 36);

    printf("Input: 12345 base 36 (uppercase) | Expected: 9IX | Output: ");
    overfprintf(stdout, "%CV\n", 12345, 36);

    printf("Input: 100 base 1 (invalid) | Expected: 100 | Output: ");
    overfprintf(stdout, "%Cv\n", 100, 1);

    printf("Input: 100 base 100 (invalid) | Expected: 100 | Output: ");
    overfprintf(stdout, "%Cv\n\n", 100, 100);

    // ---------- %to / %TO ----------
    printf("[Convert string number to decimal]\n");
    printf("Input: ff base 16 | Expected: 255 | Output: ");
    overfprintf(stdout, "%to\n", "ff", 16);

    printf("Input: 1010 base 2 | Expected: 10 | Output: ");
    overfprintf(stdout, "%to\n", "1010", 2);

    printf("Input: zzz base 36 | Expected: 46655 | Output: ");
    overfprintf(stdout, "%TO\n", "ZZZ", 36);

    printf("Input: 100 base 1 (invalid) | Expected: 100 | Output: ");
    overfprintf(stdout, "%to\n", "100", 1);

    printf("Input: 100 base 100 (invalid) | Expected: 100 | Output: ");
    overfprintf(stdout, "%to\n", "100", 100);

    printf("Input: -ff base 16 (negative not supported) | Expected: 0 | Output: ");
    overfprintf(stdout, "%to\n\n", "-ff", 16);

    // ---------- %mi / %mu / %mf / %md ----------
    printf("[Memory dumps]\n");
    printf("Input: int 1 | Expected: 00000000 00000000 00000000 00000000 | Output: ");
    overfprintf(stdout, "%mi\n", 1);

    printf("Input: int -1 | Expected: 11111111 11111111 11111111 11111111 | Output: ");
    overfprintf(stdout, "%mi\n", -1);

    printf("Input: unsigned MAX | Expected: 11111111 11111111 11111111 11111111 | Output: ");
    overfprintf(stdout, "%mu\n", UINT_MAX);

    printf("Input: float 0.0 | Expected: 00000000 00000000 00000000 00000000 | Output: ");
    overfprintf(stdout, "%mf\n", 0.0f);

    printf("Input: float NaN | Expected: special NaN pattern | Output: ");
    float nanVal = 0.0f / 0.0f;
    overfprintf(stdout, "%mf\n", nanVal);

    printf("Input: double +inf | Expected: special INF pattern | Output: ");
    double posInf = 1.0 / 0.0;
    overfprintf(stdout, "%md\n", posInf);

    printf("Input: double -inf | Expected: special -INF pattern | Output: ");
    double negInf = -1.0 / 0.0;
    overfprintf(stdout, "%md\n", negInf);

    printf("Input: DBL_MIN | Expected: very small double pattern | Output: ");
    overfprintf(stdout, "%md\n", DBL_MIN);

    printf("Input: DBL_MAX | Expected: very large double pattern | Output: ");
    overfprintf(stdout, "%md\n\n", DBL_MAX);

    // ---------- oversprintf ----------
    printf("[oversprintf test]\n");
    printf("Input: 44, 10, -1, 2, \"ff\", 16, -12345\n");
    printf("Expected: Mix: XLIV 100101 11111111111111111111111111111111 255 [memory dump of -12345]\n");
    oversprintf(buf, "Mix: %Ro %Zr %Cv %to %mi", 44, 10, -1, 2, "ff", 16, -12345);
    printf("Output: %s\n", buf);

    printf("\n========== END OF TESTS ==========\n");
    return 0;
}
