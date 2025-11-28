#include "vector.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* === Пользовательские функции для работы с char === */

// Копирование char (для CopyFunc)
void* copy_char(void* src) {
    if (!src) return NULL;
    char* copy = malloc(sizeof(char));
    if (!copy) {
        fprintf(stderr, "Error. Can't copy char.\n");
        exit(EXIT_FAILURE);
    }
    *copy = *(char*)src;
    return copy;
}

// Удаление char (для DeleteFunc)
void delete_char(void* ch) {
    free(ch);
}

/* === Прототипы тестов === */
void test_create_and_push_char();
void test_get_and_delete_char();
void test_copy_and_compare_char();
void test_copy_vector_new_char();
void test_erase_and_delete_char();

/* === Главная функция === */
int main(void) {
    printf("=== Demo vector<char> ===\n\n");

    test_create_and_push_char();
    test_get_and_delete_char();
    test_copy_and_compare_char();
    test_copy_vector_new_char();
    test_erase_and_delete_char();

    return 0;
}

/* === 1. Создание и добавление элементов === */
void test_create_and_push_char() {
    printf("[TEST 1] Create and push char\n");

    Vector v = create_vector(2, copy_char, delete_char);
    printf("Created vector: capacity=%zu, size=%zu\n", v.capacity, v.size);

    char a = 'A';
    char b = 'B';
    char c = 'C';
    char d = 'D';
    
    push_back_vector(&v, &a);
    push_back_vector(&v, &b);
    push_back_vector(&v, &c);
    push_back_vector(&v, &d);

    printf("After adding: size=%zu, capacity=%zu\n", v.size, v.capacity);
    for (size_t i = 0; i < v.size; i++) {
        char* element = (char*)get_at_vector(&v, i);
        printf("  v[%zu] = '%c'\n", i, *element);
    }

    delete_vector(&v);
    printf("Completed\n\n");
}

/* === 2. Получение и удаление по индексу === */
void test_get_and_delete_char() {
    printf("[TEST 2] Get and delete char\n");

    Vector v = create_vector(0, copy_char, delete_char);
    
    char one = '1';
    char two = '2';
    char three = '3';
    char four = '4';
    
    push_back_vector(&v, &one);
    push_back_vector(&v, &two);
    push_back_vector(&v, &three);
    push_back_vector(&v, &four);

    printf("Vector:\n");
    for (size_t i = 0; i < v.size; i++) {
        char* element = (char*)get_at_vector(&v, i);
        printf("  v[%zu] = '%c'\n", i, *element);
    }

    printf("Deleting item at index[1]...\n");
    delete_at_vector(&v, 1);

    printf("After deleting:\n");
    for (size_t i = 0; i < v.size; i++) {
        char* element = (char*)get_at_vector(&v, i);
        printf("  v[%zu] = '%c'\n", i, *element);
    }

    delete_vector(&v);
    printf("Completed\n\n");
}

/* === 3. Копирование и сравнение векторов === */
void test_copy_and_compare_char() {
    printf("[TEST 3] Copy and compare char\n");

    Vector v1 = create_vector(0, copy_char, delete_char);
    
    char a = 'a';
    char b = 'b';
    char c = 'c';
    
    push_back_vector(&v1, &a);
    push_back_vector(&v1, &b);
    push_back_vector(&v1, &c);

    Vector v2 = create_vector(0, copy_char, delete_char);
    copy_vector(&v2, &v1);

    printf("v1:\n");
    for (size_t i = 0; i < v1.size; i++) {
        char* element = (char*)get_at_vector(&v1, i);
        printf("  '%c'\n", *element);
    }
    printf("v2:\n");
    for (size_t i = 0; i < v2.size; i++) {
        char* element = (char*)get_at_vector(&v2, i);
        printf("  '%c'\n", *element);
    }

    printf("v1 == v2? %s\n", is_equal_vector(&v1, &v2) ? "Yes" : "No");

    char d = 'd';
    push_back_vector(&v2, &d);
    printf("New item 'd' is added in v2.\n");
    printf("Equals? %s\n", is_equal_vector(&v1, &v2) ? "Yes" : "No");

    delete_vector(&v1);
    delete_vector(&v2);
    printf("Completed\n\n");
}

/* === 4. Копирование с созданием нового вектора === */
void test_copy_vector_new_char() {
    printf("[TEST 4] Copy vector new char\n");

    Vector v = create_vector(0, copy_char, delete_char);
    
    char one = '1';
    char two = '2';
    char three = '3';
    
    push_back_vector(&v, &one);
    push_back_vector(&v, &two);
    push_back_vector(&v, &three);
    
    printf("Created new vector v:\n");
    for (size_t i = 0; i < v.size; i++) {
        char* element = (char*)get_at_vector(&v, i);
        printf("  v[%zu] = '%c'\n", i, *element);
    }

    Vector *v_copy = copy_vector_new(&v);
    printf("Created new vector v_copy:\n");
    for (size_t i = 0; i < v_copy->size; i++) {
        char* element = (char*)get_at_vector(v_copy, i);
        printf("  v_copy[%zu] = '%c'\n", i, *element);
    }

    delete_vector(&v);
    delete_vector(v_copy);
    free(v_copy);

    printf("Completed\n\n");
}

/* === 5. Очистка и удаление === */
void test_erase_and_delete_char() {
    printf("[TEST 5] Erase and delete char\n");

    Vector v = create_vector(0, copy_char, delete_char);
    
    char alpha = 'A';
    char beta = 'B';
    char gamma = 'C';
    
    push_back_vector(&v, &alpha);
    push_back_vector(&v, &beta);
    push_back_vector(&v, &gamma);

    printf("Before erasing: size=%zu, capacity=%zu\n", v.size, v.capacity);
    erase_vector(&v);
    printf("After erase_vector: size=%zu, capacity=%zu\n", v.size, v.capacity);

    delete_vector(&v);
    printf("Completed\n\n");
}