#include <limits.h>
#include "numbers.h"

int incrementValue(int x) {
    int carry = 1;
    while (carry) {
        int temp = x & carry;
        x ^= carry;
        carry = temp << 1;
    }
    return x;
}

int getNegative(int x) {
    return incrementValue(~x);
}

int decrementValue(int x) {
    return getNegative(incrementValue(getNegative(x)));
}

void flipCharacters(char* data, int count) {
    int start = 0;
    int end = decrementValue(count);
    while (start < end) {
        char temp = data[start];
        data[start] = data[end];
        data[end] = temp;
        start = incrementValue(start);
        end = decrementValue(end);
    }
}

void transformNumberSystem(int value, int power, char* output) {
    if (value == 0) {
        output[0] = '0';
        output[1] = '\0';
        return;
    }

    if (power < 1 || power > 5) {
        output[0] = '\0';
        return;
    }

    int bitMask = ~(INT_MAX << power);
    char symbols[] = "0123456789abcdefghijklmnopqrstuvwxyz";
    int position = 0;
    int isNegativeFlag = 1;

    if (value < 0) {
        isNegativeFlag = 0;
        if (value == INT_MIN) {
            output[position] = '0'; // всегда для int min
            position = incrementValue(position);
            value >>= power;
        }
        value = getNegative(value);
    }

    while (value) {
        int remainder = value & bitMask; // остаток
        output[position] = symbols[remainder];
        value >>= power;
        position = incrementValue(position);
    }

    if (!isNegativeFlag) {
        output[position] = '-';
        position = incrementValue(position);
    }
    
    flipCharacters(output, position);
    output[position] = '\0';
}

