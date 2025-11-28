#ifndef POST_OFFICE_H
#define POST_OFFICE_H

#include "heap.h"
#include "errors.h"

typedef struct {
    int id;
    Heap letters;
    int capacity;
} PostOffice;

Error post_office_init(PostOffice* po, int id, int capacity);
void post_office_free(PostOffice* po);
Error post_office_add_letter(PostOffice* po, Letter letter);
Error post_office_remove_letter(PostOffice* po, Letter* letter);

#endif