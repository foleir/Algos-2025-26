#ifndef HEAP_H
#define HEAP_H

#include "errors.h"

typedef struct {
    int priority;
    int letter_id;
} Letter;

typedef struct {
    Letter* data;
    int size;
    int capacity;
} Heap;

Error heap_init(Heap* h, int capacity);
void heap_free(Heap* h);
Error heap_push(Heap* h, Letter letter);
Error heap_pop(Heap* h, Letter* letter);
int heap_empty(Heap* h);

#endif