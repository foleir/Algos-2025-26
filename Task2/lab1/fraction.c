#include "fraction.h"
#include <stdio.h>
#include <math.h>

static long long gcd(long long a, long long b) {
    while (b != 0) {
        long long r = a % b;
        a = b;
        b = r;
    }
    return a;
}

Status checkFractions(int base, const double* arr, size_t n, double eps) {
    if (arr == NULL)
        return STATUS_NULL;
    if (n == 0)
        return STATUS_NO_DATA;
    if (base <= 1)
        return STATUS_INVALID_BASE;

    printf("Base: %d\n", base);

    for (size_t i = 0; i < n; ++i) {
        double x = arr[i];
        if (x <= 0.0 || x >= 1.0) {
            printf("Value %.10f out of range (0;1)\n", x);
            continue;
        }

        int finite_flag = 0;
        Status st = isFiniteFraction(x, base, eps, &finite_flag);

        if (st != STATUS_OK) {
            printf("Error during processing %.10f: %d\n", x, st);
            continue;
        }

        printf("Number %g - %s representation\n", x,
       finite_flag ? "has a finite" : "has an infinite");
    }
    return STATUS_OK;
}

Status isFiniteFraction(double x, int base, double eps, int* finite_flag) {
    if (!finite_flag)
        return STATUS_NULL;
    if (x <= 0.0 || x >= 1.0)
        return STATUS_INVALID_FRACTION;
    if (base <= 1)
        return STATUS_INVALID_BASE;

    long long q = 1;
    while (fabs(x * q - round(x * q)) > eps && q < 1000000)
        q *= 10;
    if (q >= 1000000)
        return STATUS_CALC_ERR;

    long long p = (long long)round(x * q);
    long long g = gcd(p, q);
    if (g == 0) {
        return STATUS_CALC_ERR;
    }
    q /= g;

    // Разложение основания на простые множители
    int primes[64];
    int count = 0;
    int tmp = base;
    for (int i = 2; i * i <= tmp; ++i) {
        if (tmp % i == 0) {
            primes[count++] = i;
            while (tmp % i == 0)
                tmp /= i;
        }
    }
    if (tmp > 1)
        primes[count++] = tmp;

    // Удаляем из знаменателя все простые множители основания
    for (int i = 0; i < count; ++i) {
        while (q % primes[i] == 0)
            q /= primes[i];
    }

    *finite_flag = (q == 1);
    return STATUS_OK;
}
