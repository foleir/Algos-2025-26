#include "post_office.h"

Error post_office_init(PostOffice* po, int id, int capacity) {
    if (!po) return ERROR_NULL_POINTER;

    po->id = id;
    po->capacity = capacity;
    return heap_init(&po->letters, capacity);
}

void post_office_free(PostOffice* po) {
    if (po) {
        heap_free(&po->letters);
    }
}

Error post_office_add_letter(PostOffice* po, Letter letter) {
    return heap_push(&po->letters, letter);
}

Error post_office_remove_letter(PostOffice* po, Letter* letter) {
    return heap_pop(&po->letters, letter);
}