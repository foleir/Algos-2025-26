#ifndef TEST_H
#define TEST_H

#include <stdio.h>
#include <string.h>
#include "lib.h"

void run_tests() {
    printf("Running tests...\n\n");

    // --- a. memchr ---
    char s1[] = "hello";
    char *res_a = (char *)memchr(s1, 'l', 5);
    printf("memchr: %c (expected 'l')\n", res_a ? *res_a : '?');

    // --- b. memcmp ---
    char s2[] = "abc";
    char s3[] = "abd";
    int res_b = memcmp(s2, s3, 3);
    printf("memcmp: %d (expected <0)\n", res_b);

    // --- c. memcpy ---
    char dest_c[10];
    char src_c[] = "12345";
    memcpy(dest_c, src_c, 5);
    dest_c[5] = '\0';
    printf("memcpy: %s (expected 12345)\n", dest_c);

    // --- d. memset ---
    char dest_d[10];
    memset(dest_d, '*', 5);
    dest_d[5] = '\0';
    printf("memset: %s (expected *****)\n", dest_d);

    // --- e. strncat ---
    char dest_e[20] = "Hello";
    char src_e[] = "World";
    strncat(dest_e, src_e, 3);
    printf("strncat: %s (expected HelloWor)\n", dest_e);

    // --- f. strchr ---
    char s_f[] = "abcdef";
    char *res_f = strchr(s_f, 'c');
    printf("strchr: %s (expected cdef)\n", res_f);

    // --- g. strncmp ---
    char s_g1[] = "abcde";
    char s_g2[] = "abcfz";
    int res_g = strncmp(s_g1, s_g2, 3);
    printf("strncmp: %d (expected 0)\n", res_g);

    // --- h. strncpy ---
    char dest_h[10];
    char src_h[] = "hello";
    strncpy(dest_h, src_h, 5);
    dest_h[5] = '\0';
    printf("strncpy: %s (expected hello)\n", dest_h);

    // --- i. strcspn ---
    char s_i1[] = "abcdef";
    char s_i2[] = "xzcd";
    size_t res_i = strcspn(s_i1, s_i2);
    printf("strcspn: %zu (expected 2)\n", res_i);

    // --- j. strerror ---
    printf("strerror(1): %s\n", strerror(1));

    // --- k. strlen ---
    char s_k[] = "hello";
    printf("strlen: %zu (expected 5)\n", strlen(s_k));

    // --- l. strpbrk ---
    char s_l1[] = "abcdef";
    char s_l2[] = "xzcd";
    char *res_l = strpbrk(s_l1, s_l2);
    printf("strpbrk: %s (expected cd...)\n", res_l);

    // --- m. strrchr ---
    char s_m[] = "hello world";
    char *res_m = strrchr(s_m, 'l');
    printf("strrchr: %s (expected ld)\n", res_m);

    // --- n. strstr ---
    char s_n[] = "hello world";
    char *res_n = strstr(s_n, "lo");
    printf("strstr: %s (expected lo world)\n", res_n);

    // --- o. strtok ---
    char s_o[] = "one two three";
    char temp_o[50];
    strcpy(temp_o, s_o);
    char *token = strtok(temp_o, " ");
    printf("strtok: ");
    while (token) {
        printf("[%s] ", token);
        token = strtok(NULL, " ");
    }
    printf("(expected [one] [two] [three])\n");


    printf("\nAll tests finished.\n");
}

#endif // TEST_H
