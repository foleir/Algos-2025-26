#ifndef LIST_H
#define LIST_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

// Тип данных для списка
typedef struct Liver {
    unsigned int id;
    char surname[50];
    char name[50];
    char patronymic[50];
    struct {
        int day;
        int month;
        int year;
    } birth_date;
    char gender;
    double income;
} LIST_TYPE;

// Узел двусвязного списка
typedef struct Node {
    LIST_TYPE data;
    struct Node *prev;
    struct Node *next;
} Node;

// Двусвязный список
typedef struct {
    Node *head;
    Node *tail;
    size_t size;
} LinkedList;

// Ошибки
typedef enum {
    SUCCESS = 0,
    ERROR_MEMORY_ALLOCATION,
    ERROR_INDEX_OUT_OF_BOUNDS,
    ERROR_EMPTY_LIST,
    ERROR_INVALID_INPUT,
    ERROR_FILE_OPERATION,
    ERROR_INVALID_DATE,
    ERROR_INVALID_GENDER,
    ERROR_DUPLICATE_ID
} ErrorCode;

// Структура для хранения операций отмены
typedef struct Operation {
    int type; // 0 - добавление, 1 - удаление, 2 - изменение
    LIST_TYPE data;
    size_t index;
    struct Operation *next;
} Operation;

// Стек операций для отмены
typedef struct {
    Operation *top;
    size_t size;
} OperationStack;

// ----------------- БАЗОВЫЕ ОПЕРАЦИИ ----------------
LinkedList create_list(void);
void erase_list(LinkedList *list);
void delete_list(LinkedList *list);
ErrorCode push_back_list(LinkedList *list, LIST_TYPE value);
ErrorCode push_front_list(LinkedList *list, LIST_TYPE value);
ErrorCode pop_back_list(LinkedList *list, LIST_TYPE *result);
ErrorCode pop_front_list(LinkedList *list, LIST_TYPE *result);
ErrorCode insert_at_list(LinkedList *list, size_t index, LIST_TYPE value);
ErrorCode delete_at_list(LinkedList *list, size_t index, LIST_TYPE *result);
ErrorCode get_at_list(const LinkedList *list, size_t index, LIST_TYPE *result);
int is_equal_list(const LinkedList *l1, const LinkedList *l2);

// ----------------- СТЕК -----------------
void push_stack(LinkedList *stack, LIST_TYPE value);
ErrorCode pop_stack(LinkedList *stack, LIST_TYPE *result);
ErrorCode peek_stack(const LinkedList *stack, LIST_TYPE *result);

// ----------------- ОЧЕРЕДЬ -----------------
void enqueue(LinkedList *queue, LIST_TYPE value);
ErrorCode dequeue(LinkedList *queue, LIST_TYPE *result);
ErrorCode peek_queue(const LinkedList *queue, LIST_TYPE *result);

// ----------------- ОПЕРАЦИИ ОТМЕНЫ -----------------
OperationStack create_operation_stack(void);
void push_operation(OperationStack *stack, int type, LIST_TYPE data, size_t index);
ErrorCode pop_operation(OperationStack *stack, int *type, LIST_TYPE *data, size_t *index);
void delete_operation_stack(OperationStack *stack);

// ----------------- ФУНКЦИИ ДЛЯ РАБОТЫ С ЖИТЕЛЯМИ -----------------
int compare_ages(const LIST_TYPE *a, const LIST_TYPE *b);
int is_valid_name(const char *name);
int is_valid_date(int day, int month, int year);
int is_valid_gender(char gender);
int is_valid_income(double income);
ErrorCode read_livers_from_file(const char *filename, LinkedList *list);
ErrorCode write_livers_to_file(const char *filename, const LinkedList *list);
ErrorCode insert_liver_sorted(LinkedList *list, LIST_TYPE liver);
void print_liver(const LIST_TYPE *liver);
void print_list(const LinkedList *list);
ErrorCode find_liver_by_id(const LinkedList *list, unsigned int id, size_t *index);
ErrorCode find_livers_by_name(const LinkedList *list, const char *surname, const char *name, LinkedList *result);
ErrorCode modify_liver(LinkedList *list, size_t index, LIST_TYPE new_data, OperationStack *undo_stack);
ErrorCode undo_operations(LinkedList *list, OperationStack *undo_stack, size_t n);
void print_error(ErrorCode error);

#endif