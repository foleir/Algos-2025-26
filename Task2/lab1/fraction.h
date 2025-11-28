#ifndef FRACTION_H
#define FRACTION_H
#include <stddef.h>

typedef enum {
    STATUS_OK = 0,
    STATUS_INVALID_BASE,
    STATUS_INVALID_FRACTION,
    STATUS_NULL,
    STATUS_NO_DATA,
    STATUS_MEMORY_ERR,
    STATUS_CALC_ERR
} Status;

Status isFiniteFraction(double x, int base, double eps, int* finite_flag);
Status checkFractions(int base, const double* arr, size_t n, double eps);

#endif
