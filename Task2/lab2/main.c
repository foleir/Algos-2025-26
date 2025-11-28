#include <stdio.h>
#include <string.h>
#include "lib.h"
#include "test.h"

int main() {
    run_tests();
    // char flag;
    // char str1[256], str2[256], buffer[256];
    // int n, err;
    // char c;

    // printf("Choose function (a-o): ");
    // scanf(" %c", &flag);
    // int ch;
    // while ((ch = getchar()) != '\n' && ch != EOF); // очистка буфера после scanf

    // switch (flag) {
    //     case 'a': // memchr
    //         printf("Enter string: ");
    //         fgets(str1, sizeof(str1), stdin);
    //         str1[strcspn(str1, "\n")] = '\0';
    //         printf("Enter character to search: ");
    //         scanf(" %c", &c);
    //         printf("Enter n: ");
    //         scanf("%d", &n);
    //         {
    //             char *res = (char *)memchr(str1, c, n);
    //             printf("Result: %s\n", res ? res : "Not found");
    //         }
    //         break;

    //     case 'b': // memcmp
    //         printf("Enter first string: ");
    //         fgets(str1, sizeof(str1), stdin);
    //         str1[strcspn(str1, "\n")] = '\0';
    //         printf("Enter second string: ");
    //         fgets(str2, sizeof(str2), stdin);
    //         str2[strcspn(str2, "\n")] = '\0';
    //         printf("Enter n: ");
    //         scanf("%d", &n);
    //         printf("Result: %d\n", memcmp(str1, str2, n));
    //         break;

    //     case 'c': // memcpy
    //         printf("Enter source string: ");
    //         fgets(str2, sizeof(str2), stdin);
    //         str2[strcspn(str2, "\n")] = '\0';
    //         printf("Enter n: ");
    //         scanf("%d", &n);
    //         memcpy(str1, str2, n);
    //         str1[n] = '\0';
    //         printf("Copied: %s\n", str1);
    //         break;

    //     case 'd': // memset
    //         printf("Enter character to fill: ");
    //         scanf(" %c", &c);
    //         printf("Enter n: ");
    //         scanf("%d", &n);
    //         memset(str1, c, n);
    //         str1[n] = '\0';
    //         printf("Result: %s\n", str1);
    //         break;

    //     case 'e': // strncat
    //         printf("Enter destination string: ");
    //         fgets(str1, sizeof(str1), stdin);
    //         str1[strcspn(str1, "\n")] = '\0';
    //         printf("Enter source string: ");
    //         fgets(str2, sizeof(str2), stdin);
    //         str2[strcspn(str2, "\n")] = '\0';
    //         printf("Enter n: ");
    //         scanf("%d", &n);
    //         strncat(str1, str2, n);
    //         printf("Result: %s\n", str1);
    //         break;

    //     case 'f': // strchr
    //         printf("Enter string: ");
    //         fgets(str1, sizeof(str1), stdin);
    //         str1[strcspn(str1, "\n")] = '\0';
    //         printf("Enter character: ");
    //         scanf(" %c", &c);
    //         {
    //             char *res = strchr(str1, c);
    //             printf("Result: %s\n", res ? res : "Not found");
    //         }
    //         break;

    //     case 'g': // strncmp
    //         printf("Enter first string: ");
    //         fgets(str1, sizeof(str1), stdin);
    //         str1[strcspn(str1, "\n")] = '\0';
    //         printf("Enter second string: ");
    //         fgets(str2, sizeof(str2), stdin);
    //         str2[strcspn(str2, "\n")] = '\0';
    //         printf("Enter n: ");
    //         scanf("%d", &n);
    //         printf("Result: %d\n", strncmp(str1, str2, n));
    //         break;

    //     case 'h': // strncpy
    //         printf("Enter source string: ");
    //         fgets(str2, sizeof(str2), stdin);
    //         str2[strcspn(str2, "\n")] = '\0';
    //         printf("Enter n: ");
    //         scanf("%d", &n);
    //         strncpy(str1, str2, n);
    //         str1[n] = '\0';
    //         printf("Copied: %s\n", str1);
    //         break;

    //     case 'i': // strcspn
    //         printf("Enter string: ");
    //         fgets(str1, sizeof(str1), stdin);
    //         str1[strcspn(str1, "\n")] = '\0';
    //         printf("Enter characters to match: ");
    //         fgets(str2, sizeof(str2), stdin);
    //         str2[strcspn(str2, "\n")] = '\0';
    //         printf("Result: %zu\n", strcspn(str1, str2));
    //         break;

    //     case 'j': // strerror
    //         printf("Enter error number: ");
    //         scanf("%d", &err);
    //         printf("Error: %s\n", strerror(err));
    //         break;

    //     case 'k': // strlen
    //         printf("Enter string: ");
    //         fgets(str1, sizeof(str1), stdin);
    //         str1[strcspn(str1, "\n")] = '\0';
    //         printf("Length: %zu\n", strlen(str1));
    //         break;

    //     case 'l': // strpbrk
    //         printf("Enter string: ");
    //         fgets(str1, sizeof(str1), stdin);
    //         str1[strcspn(str1, "\n")] = '\0';
    //         printf("Enter characters to search: ");
    //         fgets(str2, sizeof(str2), stdin);
    //         str2[strcspn(str2, "\n")] = '\0';
    //         {
    //             char *res = strpbrk(str1, str2);
    //             printf("Result: %s\n", res ? res : "Not found");
    //         }
    //         break;

    //     case 'm': // strrchr
    //         printf("Enter string: ");
    //         fgets(str1, sizeof(str1), stdin);
    //         str1[strcspn(str1, "\n")] = '\0';
    //         printf("Enter character: ");
    //         scanf(" %c", &c);
    //         {
    //             char *res = strrchr(str1, c);
    //             printf("Result: %s\n", res ? res : "Not found");
    //         }
    //         break;

    //     case 'n': // strstr
    //         printf("Enter string: ");
    //         fgets(str1, sizeof(str1), stdin);
    //         str1[strcspn(str1, "\n")] = '\0';
    //         printf("Enter substring: ");
    //         fgets(str2, sizeof(str2), stdin);
    //         str2[strcspn(str2, "\n")] = '\0';
    //         {
    //             char *res = strstr(str1, str2);
    //             printf("Result: %s\n", res ? res : "Not found");
    //         }
    //         break;

    //     case 'o': // strtok
    //         printf("Enter string (words separated by spaces): ");
    //         fgets(str1, sizeof(str1), stdin);
    //         str1[strcspn(str1, "\n")] = '\0';
    //         {
    //             char *token = strtok(str1, " ");
    //             while (token) {
    //                 printf("Token: %s\n", token);
    //                 token = strtok(NULL, " ");
    //             }
    //         }
    //         break;

    //     default:
    //         printf("Invalid flag\n");
    //         break;
    // }

    return 0;
}
