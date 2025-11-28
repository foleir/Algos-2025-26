#include "vector.h"
#include <stdio.h>

/* === Прототипы тестов === */
void test_create_and_push_float();
void test_get_and_delete_float();
void test_copy_and_compare_float();
void test_copy_vector_new_float();
void test_erase_and_delete_float();

/* === Главная функция === */
int main(void) {
    printf("=== Demo vector<float> ===\n\n");

    test_create_and_push_float();
    test_get_and_delete_float();
    test_copy_and_compare_float();
    test_copy_vector_new_float();
    test_erase_and_delete_float();

    return 0;
}

/* === 1. Создание и добавление элементов === */
void test_create_and_push_float() {
    printf("[TEST 1] Create and push float\n");

    Vector v = create_vector(2, NULL, NULL);
    printf("Created vector: capacity=%zu, size=%zu\n", v.capacity, v.size);

    float value1 = 1.0f, value2 = 2.5f, value3 = 3.75f, value4 = 4.125f;
    push_back_vector(&v, &value1);
    push_back_vector(&v, &value2);
    push_back_vector(&v, &value3);
    push_back_vector(&v, &value4);

    printf("After adding: size=%zu, capacity=%zu\n", v.size, v.capacity);
    for (size_t i = 0; i < v.size; i++) {
        float* element = (float*)get_at_vector(&v, i);
        printf("  v[%zu] = %.3f\n", i, *element);
    }

    delete_vector(&v);
    printf("Completed\n\n");
}

/* === 2. Получение и удаление по индексу === */
void test_get_and_delete_float() {
    printf("[TEST 2] Get and delete float\n");

    Vector v = create_vector(0, NULL, NULL);
    for (int i = 1; i <= 5; i++) {
        float value = i * 1.25f;
        push_back_vector(&v, &value);
    }

    printf("Vector: ");
    for (size_t i = 0; i < v.size; i++) {
        float* element = (float*)get_at_vector(&v, i);
        printf("%.2f ", *element);
    }
    printf("\n");

    float* element2 = (float*)get_at_vector(&v, 2);
    float* element99 = (float*)get_at_vector(&v, 99);
    printf("item at index[2]: %.2f\n", element2 ? *element2 : 0.0f);
    printf("item at index[99]: %.2f\n", element99 ? *element99 : 0.0f);

    printf("Deleting item at index[1] ...\n");
    delete_at_vector(&v, 1);

    printf("Deleted: ");
    for (size_t i = 0; i < v.size; i++) {
        float* element = (float*)get_at_vector(&v, i);
        printf("%.2f ", *element);
    }
    printf("\n");

    delete_vector(&v);
    printf("Completed\n\n");
}

/* === 3. Копирование и сравнение векторов === */
void test_copy_and_compare_float() {
    printf("[TEST 3] Copy and compare float\n");

    Vector v1 = create_vector(0, NULL, NULL);
    float val1 = 1.1f, val2 = 2.2f, val3 = 3.3f;
    push_back_vector(&v1, &val1);
    push_back_vector(&v1, &val2);
    push_back_vector(&v1, &val3);

    Vector v2 = create_vector(0, NULL, NULL);
    copy_vector(&v2, &v1);

    printf("v1: ");
    for (size_t i = 0; i < v1.size; i++) {
        float* element = (float*)get_at_vector(&v1, i);
        printf("%.2f ", *element);
    }
    printf("\nv2: ");
    for (size_t i = 0; i < v2.size; i++) {
        float* element = (float*)get_at_vector(&v2, i);
        printf("%.2f ", *element);
    }
    printf("\n");

    printf("v1 == v2? %s\n", is_equal_vector(&v1, &v2) ? "yes" : "no");

    float val4 = 9.99f;
    push_back_vector(&v2, &val4);
    printf("Added 9.99 in v2.\n");
    printf("Equal? %s\n", is_equal_vector(&v1, &v2) ? "Yes" : "No");

    delete_vector(&v1);
    delete_vector(&v2);
    printf("Completed\n\n");
}

/* === 4. Копирование с созданием нового вектора === */
void test_copy_vector_new_float() {
    printf("[TEST 4] Copy vector new float\n");

    Vector v = create_vector(0, NULL, NULL);
    for (int i = 1; i <= 4; i++) {
        float value = i * 2.0f;
        push_back_vector(&v, &value);
    }
    
    printf("Created new vector v:\n");
    for (size_t i = 0; i < v.size; i++) {
        float* element = (float*)get_at_vector(&v, i);
        printf("  v[%zu] = %.2f\n", i, *element);
    }
    
    Vector *v_copy = copy_vector_new(&v);
    printf("Created v_copy:\n");
    for (size_t i = 0; i < v_copy->size; i++) {
        float* element = (float*)get_at_vector(v_copy, i);
        printf("  v_copy[%zu] = %.2f\n", i, *element);
    }

    delete_vector(&v);
    delete_vector(v_copy);
    free(v_copy);

    printf("Completed\n\n");
}

/* === 5. Очистка и удаление === */
void test_erase_and_delete_float() {
    printf("[TEST 5] Erase and delete float\n");

    Vector v = create_vector(0, NULL, NULL);
    float val1 = 5.55f, val2 = 6.66f, val3 = 7.77f;
    push_back_vector(&v, &val1);
    push_back_vector(&v, &val2);
    push_back_vector(&v, &val3);

    printf("Before erase: size=%zu, capacity=%zu\n", v.size, v.capacity);
    erase_vector(&v);
    printf("After erase_vector: size=%zu, capacity=%zu\n", v.size, v.capacity);

    delete_vector(&v);
    printf("Completed\n\n");
}