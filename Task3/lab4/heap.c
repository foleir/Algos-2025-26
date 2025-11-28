#include "heap.h"
#include <stdlib.h>

static void heap_sift_up(Heap* h, int index) {
    while (index > 0) {
        int parent = (index - 1) / 2;
        if (h->data[parent].priority <= h->data[index].priority) break;
        Letter temp = h->data[parent];
        h->data[parent] = h->data[index];
        h->data[index] = temp;
        index = parent;
    }
}

static void heap_sift_down(Heap* h, int index) {
    while (1) {
        int left = 2 * index + 1;
        int right = 2 * index + 2;
        int smallest = index;

        if (left < h->size && h->data[left].priority < h->data[smallest].priority) {
            smallest = left;
        }
        if (right < h->size && h->data[right].priority < h->data[smallest].priority) {
            smallest = right;
        }

        if (smallest == index) break;

        Letter temp = h->data[smallest];
        h->data[smallest] = h->data[index];
        h->data[index] = temp;
        index = smallest;
    }
}

Error heap_init(Heap* h, int capacity) {
    if (!h || capacity <= 0) return ERROR_INVALID_INPUT;

    h->data = malloc(capacity * sizeof(Letter));
    if (!h->data) return ERROR_OUT_OF_MEMORY;

    h->size = 0;
    h->capacity = capacity;
    return OK;
}

void heap_free(Heap* h) {
    if (h && h->data) {
        free(h->data);
        h->data = NULL;
        h->size = 0;
        h->capacity = 0;
    }
}

Error heap_push(Heap* h, Letter letter) {
    if (!h || h->size >= h->capacity) return ERROR_CAPACITY_EXCEEDED;

    h->data[h->size] = letter;
    heap_sift_up(h, h->size);
    h->size++;
    return OK;
}

Error heap_pop(Heap* h, Letter* letter) {
    if (!h || heap_empty(h)) return ERROR_INVALID_INPUT;

    *letter = h->data[0];
    h->data[0] = h->data[h->size - 1];
    h->size--;
    if (h->size > 0) heap_sift_down(h, 0);
    return OK;
}

int heap_empty(Heap* h) {
    return h->size == 0;
}