#include "list.h"

// Создание пустого списка
LinkedList create_list(void) {
    LinkedList list;
    list.head = NULL;
    list.tail = NULL;
    list.size = 0;
    return list;
}

// Очистка содержимого списка
void erase_list(LinkedList *list) {
    if (list == NULL) return;
    
    Node *current = list->head;
    while (current != NULL) {
        Node *next = current->next;
        free(current);
        current = next;
    }
    
    list->head = NULL;
    list->tail = NULL;
    list->size = 0;
}

// Полное удаление списка
void delete_list(LinkedList *list) {
    erase_list(list);
}

// Добавление элемента в конец списка
ErrorCode push_back_list(LinkedList *list, LIST_TYPE value) {
    if (list == NULL) return ERROR_INVALID_INPUT;
    
    Node *new_node = (Node*)malloc(sizeof(Node));
    if (new_node == NULL) return ERROR_MEMORY_ALLOCATION;
    
    new_node->data = value;
    new_node->next = NULL;
    new_node->prev = list->tail;
    
    if (list->tail != NULL) {
        list->tail->next = new_node;
    }
    
    list->tail = new_node;
    
    if (list->head == NULL) {
        list->head = new_node;
    }
    
    list->size++;
    return SUCCESS;
}

// Добавление элемента в начало списка
ErrorCode push_front_list(LinkedList *list, LIST_TYPE value) {
    if (list == NULL) return ERROR_INVALID_INPUT;
    
    Node *new_node = (Node*)malloc(sizeof(Node));
    if (new_node == NULL) return ERROR_MEMORY_ALLOCATION;
    
    new_node->data = value;
    new_node->prev = NULL;
    new_node->next = list->head;
    
    if (list->head != NULL) {
        list->head->prev = new_node;
    }
    
    list->head = new_node;
    
    if (list->tail == NULL) {
        list->tail = new_node;
    }
    
    list->size++;
    return SUCCESS;
}

// Удаление элемента с конца списка
ErrorCode pop_back_list(LinkedList *list, LIST_TYPE *result) {
    if (list == NULL || result == NULL) return ERROR_INVALID_INPUT;
    if (list->tail == NULL) return ERROR_EMPTY_LIST;
    
    Node *last = list->tail;
    *result = last->data;
    
    if (last->prev != NULL) {
        last->prev->next = NULL;
        list->tail = last->prev;
    } else {
        list->head = NULL;
        list->tail = NULL;
    }
    
    free(last);
    list->size--;
    return SUCCESS;
}

// Удаление элемента с начала списка
ErrorCode pop_front_list(LinkedList *list, LIST_TYPE *result) {
    if (list == NULL || result == NULL) return ERROR_INVALID_INPUT;
    if (list->head == NULL) return ERROR_EMPTY_LIST;
    
    Node *first = list->head;
    *result = first->data;
    
    if (first->next != NULL) {
        first->next->prev = NULL;
        list->head = first->next;
    } else {
        list->head = NULL;
        list->tail = NULL;
    }
    
    free(first);
    list->size--;
    return SUCCESS;
}

// Вставка элемента по индексу
ErrorCode insert_at_list(LinkedList *list, size_t index, LIST_TYPE value) {
    if (list == NULL) return ERROR_INVALID_INPUT;
    if (index > list->size) return ERROR_INDEX_OUT_OF_BOUNDS;
    
    if (index == 0) {
        return push_front_list(list, value);
    } else if (index == list->size) {
        return push_back_list(list, value);
    }
    
    Node *current = list->head;
    for (size_t i = 0; i < index; i++) {
        current = current->next;
    }
    
    Node *new_node = (Node*)malloc(sizeof(Node));
    if (new_node == NULL) return ERROR_MEMORY_ALLOCATION;
    
    new_node->data = value;
    new_node->prev = current->prev;
    new_node->next = current;
    
    current->prev->next = new_node;
    current->prev = new_node;
    
    list->size++;
    return SUCCESS;
}

// Удаление элемента по индексу
ErrorCode delete_at_list(LinkedList *list, size_t index, LIST_TYPE *result) {
    if (list == NULL || result == NULL) return ERROR_INVALID_INPUT;
    if (index >= list->size) return ERROR_INDEX_OUT_OF_BOUNDS;
    
    if (index == 0) {
        return pop_front_list(list, result);
    } else if (index == list->size - 1) {
        return pop_back_list(list, result);
    }
    
    Node *current = list->head;
    for (size_t i = 0; i < index; i++) {
        current = current->next;
    }
    
    *result = current->data;
    current->prev->next = current->next;
    current->next->prev = current->prev;
    
    free(current);
    list->size--;
    return SUCCESS;
}

// Получение элемента по индексу
ErrorCode get_at_list(const LinkedList *list, size_t index, LIST_TYPE *result) {
    if (list == NULL || result == NULL) return ERROR_INVALID_INPUT;
    if (index >= list->size) return ERROR_INDEX_OUT_OF_BOUNDS;
    
    Node *current = list->head;
    for (size_t i = 0; i < index; i++) {
        current = current->next;
    }
    
    *result = current->data;
    return SUCCESS;
}

// Сравнение двух списков
int is_equal_list(const LinkedList *l1, const LinkedList *l2) {
    if (l1 == NULL || l2 == NULL) return 0;
    if (l1->size != l2->size) return 0;
    
    Node *curr1 = l1->head;
    Node *curr2 = l2->head;
    
    while (curr1 != NULL && curr2 != NULL) {
        if (memcmp(&curr1->data, &curr2->data, sizeof(LIST_TYPE)) != 0) {
            return 0;
        }
        curr1 = curr1->next;
        curr2 = curr2->next;
    }
    
    return 1;
}

// ----------------- СТЕК -----------------
void push_stack(LinkedList *stack, LIST_TYPE value) {
    push_back_list(stack, value);
}

ErrorCode pop_stack(LinkedList *stack, LIST_TYPE *result) {
    return pop_back_list(stack, result);
}

ErrorCode peek_stack(const LinkedList *stack, LIST_TYPE *result) {
    if (stack == NULL || result == NULL) return ERROR_INVALID_INPUT;
    if (stack->tail == NULL) return ERROR_EMPTY_LIST;
    
    *result = stack->tail->data;
    return SUCCESS;
}

// ----------------- ОЧЕРЕДЬ -----------------
void enqueue(LinkedList *queue, LIST_TYPE value) {
    push_back_list(queue, value);
}

ErrorCode dequeue(LinkedList *queue, LIST_TYPE *result) {
    return pop_front_list(queue, result);
}

ErrorCode peek_queue(const LinkedList *queue, LIST_TYPE *result) {
    if (queue == NULL || result == NULL) return ERROR_INVALID_INPUT;
    if (queue->head == NULL) return ERROR_EMPTY_LIST;
    
    *result = queue->head->data;
    return SUCCESS;
}

// ----------------- ОПЕРАЦИИ ОТМЕНЫ -----------------
OperationStack create_operation_stack(void) {
    OperationStack stack;
    stack.top = NULL;
    stack.size = 0;
    return stack;
}

void push_operation(OperationStack *stack, int type, LIST_TYPE data, size_t index) {
    if (stack == NULL) return;
    
    Operation *new_op = (Operation*)malloc(sizeof(Operation));
    if (new_op == NULL) return;
    
    new_op->type = type;
    new_op->data = data;
    new_op->index = index;
    new_op->next = stack->top;
    
    stack->top = new_op;
    stack->size++;
}

ErrorCode pop_operation(OperationStack *stack, int *type, LIST_TYPE *data, size_t *index) {
    if (stack == NULL || type == NULL || data == NULL || index == NULL) 
        return ERROR_INVALID_INPUT;
    if (stack->top == NULL) return ERROR_EMPTY_LIST;
    
    Operation *top_op = stack->top;
    *type = top_op->type;
    *data = top_op->data;
    *index = top_op->index;
    
    stack->top = top_op->next;
    free(top_op);
    stack->size--;
    
    return SUCCESS;
}

void delete_operation_stack(OperationStack *stack) {
    if (stack == NULL) return;
    
    Operation *current = stack->top;
    while (current != NULL) {
        Operation *next = current->next;
        free(current);
        current = next;
    }
    
    stack->top = NULL;
    stack->size = 0;
}

// ----------------- ФУНКЦИИ ДЛЯ РАБОТЫ С ЖИТЕЛЯМИ -----------------
int compare_ages(const LIST_TYPE *a, const LIST_TYPE *b) {
    if (a->birth_date.year != b->birth_date.year) {
        return a->birth_date.year - b->birth_date.year;
    }
    if (a->birth_date.month != b->birth_date.month) {
        return a->birth_date.month - b->birth_date.month;
    }
    return a->birth_date.day - b->birth_date.day;
}

int is_valid_name(const char *name) {
    if (name == NULL || strlen(name) == 0) return 0;
    
    for (size_t i = 0; i < strlen(name); i++) {
        if (!isalpha(name[i])) return 0;
    }
    return 1;
}

int is_valid_date(int day, int month, int year) {
    if (year < 1900 || year > 2024) return 0;
    if (month < 1 || month > 12) return 0;
    
    int days_in_month[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    
    // Проверка високосного года
    if (month == 2 && ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))) {
        if (day < 1 || day > 29) return 0;
    } else {
        if (day < 1 || day > days_in_month[month - 1]) return 0;
    }
    
    return 1;
}

int is_valid_gender(char gender) {
    return gender == 'M' || gender == 'W';
}

int is_valid_income(double income) {
    return income >= 0;
}

ErrorCode read_livers_from_file(const char *filename, LinkedList *list) {
    if (filename == NULL || list == NULL) return ERROR_INVALID_INPUT;
    
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Cannot open file %s\n", filename);
        return ERROR_FILE_OPERATION;
    }
    
    LIST_TYPE liver;
    int items_read;
    int records_count = 0;
    
    printf("Reading from file: %s\n", filename);
    
    while ((items_read = fscanf(file, "%u %49s %49s %49s %d %d %d %c %lf",
                               &liver.id, liver.surname, liver.name, liver.patronymic,
                               &liver.birth_date.day, &liver.birth_date.month, &liver.birth_date.year,
                               &liver.gender, &liver.income)) != EOF) {
        
        printf("Read %d items: ID=%u, Name=%s %s %s\n", 
               items_read, liver.id, liver.surname, liver.name, liver.patronymic);
        
        if (items_read == 9) {
            // Проверка валидности данных
            if (!is_valid_name(liver.surname)) {
                printf("Error: Invalid surname: %s\n", liver.surname);
                fclose(file);
                return ERROR_INVALID_INPUT;
            }
            if (!is_valid_name(liver.name)) {
                printf("Error: Invalid name: %s\n", liver.name);
                fclose(file);
                return ERROR_INVALID_INPUT;
            }
            if (!is_valid_name(liver.patronymic) && strlen(liver.patronymic) > 0) {
                printf("Error: Invalid patronymic: %s\n", liver.patronymic);
                fclose(file);
                return ERROR_INVALID_INPUT;
            }
            if (!is_valid_date(liver.birth_date.day, liver.birth_date.month, liver.birth_date.year)) {
                printf("Error: Invalid date: %d.%d.%d\n", 
                       liver.birth_date.day, liver.birth_date.month, liver.birth_date.year);
                fclose(file);
                return ERROR_INVALID_DATE;
            }
            if (!is_valid_gender(liver.gender)) {
                printf("Error: Invalid gender: %c\n", liver.gender);
                fclose(file);
                return ERROR_INVALID_GENDER;
            }
            if (!is_valid_income(liver.income)) {
                printf("Error: Invalid income: %.2f\n", liver.income);
                fclose(file);
                return ERROR_INVALID_INPUT;
            }
            
            printf("Valid record: ID=%u, %s %s %s, born %d.%d.%d\n",
                   liver.id, liver.surname, liver.name, liver.patronymic,
                   liver.birth_date.day, liver.birth_date.month, liver.birth_date.year);
            
            // Вставка в отсортированном порядке
            ErrorCode result = insert_liver_sorted(list, liver);
            if (result != SUCCESS) {
                printf("Error inserting record: ");
                print_error(result);
                fclose(file);
                return result;
            }
            records_count++;
        } else {
            printf("Warning: Incomplete record, expected 9 items but got %d\n", items_read);
            // Пропускаем оставшуюся часть строки
            char buffer[256];
            fgets(buffer, sizeof(buffer), file);
        }
    }
    
    fclose(file);
    printf("Successfully read %d records from file\n", records_count);
    return SUCCESS;
}

ErrorCode write_livers_to_file(const char *filename, const LinkedList *list) {
    if (filename == NULL || list == NULL) return ERROR_INVALID_INPUT;
    
    FILE *file = fopen(filename, "w");
    if (file == NULL) return ERROR_FILE_OPERATION;
    
    Node *current = list->head;
    while (current != NULL) {
        fprintf(file, "%u %s %s %s %d %d %d %c %.2f\n",
                current->data.id, current->data.surname, current->data.name, 
                current->data.patronymic, current->data.birth_date.day, 
                current->data.birth_date.month, current->data.birth_date.year,
                current->data.gender, current->data.income);
        current = current->next;
    }
    
    fclose(file);
    return SUCCESS;
}

ErrorCode insert_liver_sorted(LinkedList *list, LIST_TYPE liver) {
    if (list == NULL) return ERROR_INVALID_INPUT;
    
    // Проверка на дубликат ID
    Node *current = list->head;
    while (current != NULL) {
        if (current->data.id == liver.id) {
            return ERROR_DUPLICATE_ID;
        }
        current = current->next;
    }
    
    // Вставка в отсортированном порядке по возрасту
    if (list->head == NULL || compare_ages(&liver, &list->head->data) <= 0) {
        return push_front_list(list, liver);
    }
    
    current = list->head;
    size_t index = 0;
    
    while (current->next != NULL && compare_ages(&liver, &current->next->data) > 0) {
        current = current->next;
        index++;
    }
    
    return insert_at_list(list, index + 1, liver);
}

void print_liver(const LIST_TYPE *liver) {
    if (liver == NULL) return;
    
    printf("ID: %u, Name: %s %s %s, Birth: %02d.%02d.%d, Gender: %c, Income: %.2f\n",
           liver->id, liver->surname, liver->name, liver->patronymic,
           liver->birth_date.day, liver->birth_date.month, liver->birth_date.year,
           liver->gender, liver->income);
}

void print_list(const LinkedList *list) {
    if (list == NULL) return;
    
    Node *current = list->head;
    size_t index = 0;
    
    printf("List contents (%zu elements):\n", list->size);
    while (current != NULL) {
        printf("[%zu] ", index++);
        print_liver(&current->data);
        current = current->next;
    }
}

ErrorCode find_liver_by_id(const LinkedList *list, unsigned int id, size_t *index) {
    if (list == NULL || index == NULL) return ERROR_INVALID_INPUT;
    
    Node *current = list->head;
    size_t i = 0;
    
    while (current != NULL) {
        if (current->data.id == id) {
            *index = i;
            return SUCCESS;
        }
        current = current->next;
        i++;
    }
    
    return ERROR_INVALID_INPUT; // Не найден
}

ErrorCode find_livers_by_name(const LinkedList *list, const char *surname, const char *name, LinkedList *result) {
    if (list == NULL || surname == NULL || name == NULL || result == NULL) 
        return ERROR_INVALID_INPUT;
    
    Node *current = list->head;
    
    while (current != NULL) {
        if (strcmp(current->data.surname, surname) == 0 && strcmp(current->data.name, name) == 0) {
            push_back_list(result, current->data);
        }
        current = current->next;
    }
    
    return SUCCESS;
}

ErrorCode modify_liver(LinkedList *list, size_t index, LIST_TYPE new_data, OperationStack *undo_stack) {
    if (list == NULL || undo_stack == NULL) return ERROR_INVALID_INPUT;
    if (index >= list->size) return ERROR_INDEX_OUT_OF_BOUNDS;
    
    // Получаем старые данные
    LIST_TYPE old_data;
    ErrorCode result = get_at_list(list, index, &old_data);
    if (result != SUCCESS) return result;
    
    // Сохраняем операцию в стек отмены
    push_operation(undo_stack, 2, old_data, index); // 2 - изменение
    
    // Заменяем данные
    Node *current = list->head;
    for (size_t i = 0; i < index; i++) {
        current = current->next;
    }
    current->data = new_data;
    
    return SUCCESS;
}

ErrorCode undo_operations(LinkedList *list, OperationStack *undo_stack, size_t n) {
    if (list == NULL || undo_stack == NULL) return ERROR_INVALID_INPUT;
    
    size_t operations_to_undo = n;
    if (operations_to_undo > undo_stack->size) {
        operations_to_undo = undo_stack->size;
    }
    
    for (size_t i = 0; i < operations_to_undo; i++) {
        int type;
        LIST_TYPE data;
        size_t index;
        
        ErrorCode result = pop_operation(undo_stack, &type, &data, &index);
        if (result != SUCCESS) return result;
        
        switch (type) {
            case 0: // Отмена добавления - удаляем элемент
                delete_at_list(list, index, &data);
                break;
            case 1: // Отмена удаления - вставляем элемент обратно
                insert_at_list(list, index, data);
                break;
            case 2: // Отмена изменения - восстанавливаем старые данные
                modify_liver(list, index, data, undo_stack);
                // Удаляем запись об этом откате из стека
                pop_operation(undo_stack, &type, &data, &index);
                break;
        }
    }
    
    return SUCCESS;
}