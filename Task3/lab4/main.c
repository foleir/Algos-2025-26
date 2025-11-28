#include <stdio.h>
#include <stdlib.h>
#include "post_office.h"
#include "errors.h"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <mapping_file>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (!file) {
        fprintf(stderr, "Error: could not open file %s\n", argv[1]);
        return 1;
    }

    // Пример: считываем пары id1 id2
    int id1, id2;
    while (fscanf(file, "%d %d", &id1, &id2) == 2) {
        printf("Connection: %d -> %d\n", id1, id2);
    }

    fclose(file);

    // Пример использования кучи и отделения
    PostOffice po;
    Error err = post_office_init(&po, 1, 10);
    if (err != OK) {
        fprintf(stderr, "Error initializing post office: %d\n", err);
        return 1;
    }

    Letter l = { .priority = 1, .letter_id = 100 };
    err = post_office_add_letter(&po, l);
    if (err != OK) {
        fprintf(stderr, "Error adding letter: %d\n", err);
        post_office_free(&po);
        return 1;
    }

    Letter out;
    err = post_office_remove_letter(&po, &out);
    if (err != OK) {
        fprintf(stderr, "Error removing letter: %d\n", err);
    } else {
        printf("Removed letter: id=%d, priority=%d\n", out.letter_id, out.priority);
    }

    post_office_free(&po);
    return 0;
}