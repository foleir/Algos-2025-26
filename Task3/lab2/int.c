#include "vector.h"
#include <stdio.h>

/* === Прототипы функций === */
void test_create_and_push();
void test_get_and_delete();
void test_copy_and_compare();
void test_copy_vector_new();
void test_erase_and_delete();

/* === Главная функция === */
int main(void) {
    printf("=== Demo vector<int> ===\n\n");

    test_create_and_push();
    test_get_and_delete();
    test_copy_and_compare();
    test_copy_vector_new();
    test_erase_and_delete();
    return 0;
}

/* === 1. Создание и добавление элементов === */
void test_create_and_push() {
    printf("[TEST 1] Create and push\n");

    Vector v = create_vector(2, NULL, NULL);
    printf("Created vector: capacity=%zu, size=%zu\n", v.capacity, v.size);

    int value1 = 10, value2 = 20, value3 = 30, value4 = 40;
    push_back_vector(&v, &value1);
    push_back_vector(&v, &value2);
    push_back_vector(&v, &value3);
    push_back_vector(&v, &value4);

    printf("After adding: size=%zu, capacity=%zu\n", v.size, v.capacity);
    for (size_t i = 0; i < v.size; i++) {
        int* element = (int*)get_at_vector(&v, i);
        printf("  v[%zu] = %d\n", i, *element);
    }

    delete_vector(&v);
    printf("Completed\n\n");
}

/* === 2. Получение и удаление по индексу === */
void test_get_and_delete() {
    printf("[TEST 2] Get and delete\n");

    Vector v = create_vector(0, NULL, NULL);
    for (int i = 1; i <= 5; i++) {
        int value = i * 10;
        push_back_vector(&v, &value);
    }

    printf("Vector: ");
    for (size_t i = 0; i < v.size; i++) {
        int* element = (int*)get_at_vector(&v, i);
        printf("%d ", *element);
    }
    printf("\n");

    int* element2 = (int*)get_at_vector(&v, 2);
    int* element99 = (int*)get_at_vector(&v, 99);
    printf("item at index[2]: %d\n", element2 ? *element2 : 0);
    printf("item at index[99]: %d\n", element99 ? *element99 : 0);

    printf("Deleting item at index[1]...\n");
    delete_at_vector(&v, 1);

    printf("After deleting: ");
    for (size_t i = 0; i < v.size; i++) {
        int* element = (int*)get_at_vector(&v, i);
        printf("%d ", *element);
    }
    printf("\n");

    delete_vector(&v);
    printf("Completed\n\n");
}

/* === 3. Копирование и сравнение векторов === */
void test_copy_and_compare() {
    printf("[TEST 3] Copy and compare\n");

    Vector v1 = create_vector(0, NULL, NULL);
    int val1 = 10, val2 = 20, val3 = 30;
    push_back_vector(&v1, &val1);
    push_back_vector(&v1, &val2);
    push_back_vector(&v1, &val3);

    Vector v2 = create_vector(0, NULL, NULL);
    copy_vector(&v2, &v1);

    printf("v1: ");
    for (size_t i = 0; i < v1.size; i++) {
        int* element = (int*)get_at_vector(&v1, i);
        printf("%d ", *element);
    }
    printf("\nv2: ");
    for (size_t i = 0; i < v2.size; i++) {
        int* element = (int*)get_at_vector(&v2, i);
        printf("%d ", *element);
    }
    printf("\n");

    printf("v1 == v2? %s\n", is_equal_vector(&v1, &v2) ? "Yes" : "No");

    int val4 = 999;
    push_back_vector(&v2, &val4);
    printf("Added 999 in v2.\n");
    printf("Equals? %s\n", is_equal_vector(&v1, &v2) ? "Yes" : "No");

    delete_vector(&v1);
    delete_vector(&v2);
    printf("Completed\n\n");
}

/* === 4. Копирование с созданием нового вектора === */
void test_copy_vector_new() {
    printf("[TEST 4] Copy vector new\n");

    Vector v = create_vector(0, NULL, NULL);
    for (int i = 1; i <= 4; i++) {
        int value = i * 5;
        push_back_vector(&v, &value);
    }
    
    printf("Created new vector v:\n");
    for (size_t i = 0; i < v.size; i++) {
        int* element = (int*)get_at_vector(&v, i);
        printf("  v[%zu] = %d\n", i, *element);
    }

    Vector *v_copy = copy_vector_new(&v);
    printf("Created new vector v_copy:\n");
    for (size_t i = 0; i < v_copy->size; i++) {
        int* element = (int*)get_at_vector(v_copy, i);
        printf("  v_copy[%zu] = %d\n", i, *element);
    }

    delete_vector(&v);
    delete_vector(v_copy);
    free(v_copy);

    printf("Completed\n\n");
}

/* === 5. Очистка и удаление === */
void test_erase_and_delete() {
    printf("[TEST 5] Erase and delete\n");

    Vector v = create_vector(0, NULL, NULL);
    for (int i = 0; i < 3; i++) {
        int value = i + 1;
        push_back_vector(&v, &value);
    }

    printf("Before erasing: size=%zu, capacity=%zu\n", v.size, v.capacity);
    erase_vector(&v);
    printf("After erase_vector: size=%zu, capacity=%zu\n", v.size, v.capacity);

    delete_vector(&v);
    printf("Completed\n\n");
}