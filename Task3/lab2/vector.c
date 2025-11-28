#include "vector.h"

Vector create_vector(size_t initial_capacity, VECTOR_TYPE (*CopyFunc)(VECTOR_TYPE), void (*DeleteFunc)(VECTOR_TYPE)) {
    Vector v;
    v.size = 0;
    v.capacity = initial_capacity > 0 ? initial_capacity : 1;
    v.CopyVoidPtr = CopyFunc;
    v.DeleteVoidPtr = DeleteFunc;
    
    v.data = (VECTOR_TYPE*)malloc(v.capacity * sizeof(VECTOR_TYPE));
    if (!v.data) {
        // В случае ошибки выделения памяти
        v.capacity = 0;
    }
    
    return v;
}

void erase_vector(Vector *v) {
    if (v && v->data) {
        // Удаляем все элементы с помощью функции удаления
        for (size_t i = 0; i < v->size; i++) {
            if (v->DeleteVoidPtr) {
                v->DeleteVoidPtr(v->data[i]);
            }
        }
        
        free(v->data);
        v->data = NULL;
        v->size = 0;
        v->capacity = 0;
    }
}

int is_equal_vector(const Vector *v1, const Vector *v2) {
    if (!v1 || !v2) return 0;
    if (v1->size != v2->size) return 0;
    for (size_t i = 0; i < v1->size; ++i) {
        if (v1->data[i] != v2->data[i]) return 0;
    }
    return 1;
}

void copy_vector(Vector *dest, const Vector *src) {
    if (!dest || !src) return;
    
    // Очищаем целевой вектор
    erase_vector(dest);
    
    // Копируем функции
    dest->CopyVoidPtr = src->CopyVoidPtr;
    dest->DeleteVoidPtr = src->DeleteVoidPtr;
    
    // Выделяем память
    dest->capacity = src->capacity;
    dest->size = src->size;
    dest->data = (VECTOR_TYPE*)malloc(dest->capacity * sizeof(VECTOR_TYPE));
    
    if (!dest->data) {
        dest->capacity = 0;
        dest->size = 0;
        return;
    }
    
    // Копируем элементы
    for (size_t i = 0; i < src->size; i++) {
        if (src->CopyVoidPtr) {
            dest->data[i] = src->CopyVoidPtr(src->data[i]);
        } else {
            dest->data[i] = src->data[i];  // Поверхностное копирование
        }
    }
}

// Создание нового вектора в динамической памяти и копирование содержимого
Vector *copy_vector_new(const Vector *src) {
    if (!src) return NULL;
    
    Vector *new_vec = (Vector*)malloc(sizeof(Vector));
    if (!new_vec) return NULL;
    
    // Инициализируем новый вектор
    new_vec->size = src->size;
    new_vec->capacity = src->capacity;
    new_vec->CopyVoidPtr = src->CopyVoidPtr;
    new_vec->DeleteVoidPtr = src->DeleteVoidPtr;
    
    // Выделяем память для данных
    new_vec->data = (VECTOR_TYPE*)malloc(new_vec->capacity * sizeof(VECTOR_TYPE));
    if (!new_vec->data) {
        free(new_vec);
        return NULL;
    }
    
    // Копируем элементы
    for (size_t i = 0; i < src->size; i++) {
        if (src->CopyVoidPtr) {
            new_vec->data[i] = src->CopyVoidPtr(src->data[i]);
        } else {
            new_vec->data[i] = src->data[i];  // Поверхностное копирование
        }
    }
    
    return new_vec;
}

static void _resize_vector(Vector *v) {
    if (!v) return;
    
    size_t new_capacity = v->capacity * 2;
    if (new_capacity == 0) new_capacity = 1;
    
    VECTOR_TYPE *new_data = (VECTOR_TYPE*)realloc(v->data, new_capacity * sizeof(VECTOR_TYPE));
    if (new_data) {
        v->data = new_data;
        v->capacity = new_capacity;
    }
}

void push_back_vector(Vector *v, VECTOR_TYPE value) {
    if (!v) return;
    
    // Проверяем, нужно ли увеличить емкость
    if (v->size >= v->capacity) {
        _resize_vector(v);
    }
    
    // Копируем значение, если есть функция копирования
    if (v->CopyVoidPtr) {
        v->data[v->size] = v->CopyVoidPtr(value);
    } else {
        v->data[v->size] = value;  // Поверхностное копирование
    }
    
    v->size++;
}

void delete_at_vector(Vector *v, size_t index) {
    if (!v || index >= v->size) return;
    
    // Удаляем элемент с помощью функции удаления
    if (v->DeleteVoidPtr) {
        v->DeleteVoidPtr(v->data[index]);
    }
    
    // Сдвигаем оставшиеся элементы
    for (size_t i = index; i < v->size - 1; i++) {
        v->data[i] = v->data[i + 1];
    }
    
    v->size--;
}

VECTOR_TYPE get_at_vector(const Vector *v, size_t index) {
    if (!v || index >= v->size) {
        // Возвращаем NULL для VECTOR_TYPE
        return (VECTOR_TYPE)0;
    }
    return v->data[index];
}

void delete_vector(Vector *v) {
    if (v) {
        erase_vector(v);
        // Сама структура Vector не освобождается, так как она может быть на стеке
    }
}