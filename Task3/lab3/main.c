#include "list.h"

void print_menu(void) {
    printf("\n=== Liver Management System ===\n");
    printf("1. Load data from file\n");
    printf("2. Save data to file\n");
    printf("3. Print all livers\n");
    printf("4. Add new liver\n");
    printf("5. Remove liver by ID\n");
    printf("6. Find liver by ID\n");
    printf("7. Find livers by name\n");
    printf("8. Modify liver\n");
    printf("9. Undo last N/2 operations\n");
    printf("10. Display operations stack\n");
    printf("0. Exit\n");
    printf("Choose option: ");
}

void print_error(ErrorCode error) {
    switch (error) {
        case SUCCESS:
            printf("Operation completed successfully\n");
            break;
        case ERROR_MEMORY_ALLOCATION:
            printf("Error: Memory allocation failed\n");
            break;
        case ERROR_INDEX_OUT_OF_BOUNDS:
            printf("Error: Index out of bounds\n");
            break;
        case ERROR_EMPTY_LIST:
            printf("Error: List is empty\n");
            break;
        case ERROR_INVALID_INPUT:
            printf("Error: Invalid input\n");
            break;
        case ERROR_FILE_OPERATION:
            printf("Error: File operation failed\n");
            break;
        case ERROR_INVALID_DATE:
            printf("Error: Invalid date\n");
            break;
        case ERROR_INVALID_GENDER:
            printf("Error: Invalid gender (must be 'M' or 'W')\n");
            break;
        case ERROR_DUPLICATE_ID:
            printf("Error: Duplicate ID found\n");
            break;
        default:
            printf("Error: Unknown error\n");
            break;
    }
}

void read_string(char *buffer, size_t size) {
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = 0; // Удаляем символ новой строки
    }
}

LIST_TYPE input_liver(void) {
    LIST_TYPE liver;
    char buffer[100];
    
    printf("Enter ID: ");
    scanf("%u", &liver.id);
    getchar(); // Очистка буфера
    
    printf("Enter surname: ");
    read_string(buffer, sizeof(buffer));
    strncpy(liver.surname, buffer, sizeof(liver.surname) - 1);
    liver.surname[sizeof(liver.surname) - 1] = '\0';
    
    printf("Enter name: ");
    read_string(buffer, sizeof(buffer));
    strncpy(liver.name, buffer, sizeof(liver.name) - 1);
    liver.name[sizeof(liver.name) - 1] = '\0';
    
    printf("Enter patronymic: ");
    read_string(buffer, sizeof(buffer));
    strncpy(liver.patronymic, buffer, sizeof(liver.patronymic) - 1);
    liver.patronymic[sizeof(liver.patronymic) - 1] = '\0';
    
    printf("Enter birth date (day month year): ");
    scanf("%d %d %d", &liver.birth_date.day, &liver.birth_date.month, &liver.birth_date.year);
    
    printf("Enter gender (M/W): ");
    scanf(" %c", &liver.gender);
    
    printf("Enter monthly income: ");
    scanf("%lf", &liver.income);
    
    getchar(); // Очистка буфера после числа
    
    return liver;
}

int main(void) {
    LinkedList list = create_list();
    OperationStack undo_stack = create_operation_stack();
    size_t modification_count = 0;
    int choice;
    
    do {
        print_menu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1: {
                char filename[100];
                printf("Enter filename to load: ");
                scanf("%99s", filename);
                
                ErrorCode result = read_livers_from_file(filename, &list);
                if (result == SUCCESS) {
                    printf("Data loaded successfully. %zu records read.\n", list.size);
                } else {
                    print_error(result);
                }
                break;
            }
            
            case 2: {
                char filename[100];
                printf("Enter filename to save: ");
                scanf("%99s", filename);
                
                ErrorCode result = write_livers_to_file(filename, &list);
                if (result == SUCCESS) {
                    printf("Data saved successfully.\n");
                } else {
                    print_error(result);
                }
                break;
            }
            
            case 3:
                print_list(&list);
                break;
            
            case 4: {
                LIST_TYPE new_liver = input_liver();
                
                // Валидация данных
                if (!is_valid_name(new_liver.surname) || !is_valid_name(new_liver.name) || 
                    !is_valid_name(new_liver.patronymic)) {
                    printf("Error: Invalid name format\n");
                    break;
                }
                if (!is_valid_date(new_liver.birth_date.day, new_liver.birth_date.month, new_liver.birth_date.year)) {
                    printf("Error: Invalid date\n");
                    break;
                }
                if (!is_valid_gender(new_liver.gender)) {
                    printf("Error: Invalid gender\n");
                    break;
                }
                if (!is_valid_income(new_liver.income)) {
                    printf("Error: Invalid income\n");
                    break;
                }
                
                ErrorCode result = insert_liver_sorted(&list, new_liver);
                if (result == SUCCESS) {
                    modification_count++;
                    push_operation(&undo_stack, 0, new_liver, list.size - 1); // 0 - добавление
                    printf("Liver added successfully\n");
                } else {
                    print_error(result);
                }
                break;
            }
            
            case 5: {
                unsigned int id;
                printf("Enter ID to remove: ");
                scanf("%u", &id);
                
                size_t index;
                ErrorCode result = find_liver_by_id(&list, id, &index);
                if (result == SUCCESS) {
                    LIST_TYPE removed_liver;
                    result = delete_at_list(&list, index, &removed_liver);
                    if (result == SUCCESS) {
                        modification_count++;
                        push_operation(&undo_stack, 1, removed_liver, index); // 1 - удаление
                        printf("Liver removed successfully\n");
                    } else {
                        print_error(result);
                    }
                } else {
                    printf("Liver with ID %u not found\n", id);
                }
                break;
            }
            
            case 6: {
                unsigned int id;
                printf("Enter ID to find: ");
                scanf("%u", &id);
                
                size_t index;
                ErrorCode result = find_liver_by_id(&list, id, &index);
                if (result == SUCCESS) {
                    LIST_TYPE liver;
                    get_at_list(&list, index, &liver);
                    print_liver(&liver);
                } else {
                    printf("Liver with ID %u not found\n", id);
                }
                break;
            }
            
            case 7: {
                char surname[50], name[50];
                printf("Enter surname: ");
                scanf("%49s", surname);
                printf("Enter name: ");
                scanf("%49s", name);
                
                LinkedList results = create_list();
                ErrorCode result = find_livers_by_name(&list, surname, name, &results);
                if (result == SUCCESS) {
                    if (results.size > 0) {
                        printf("Found %zu matching livers:\n", results.size);
                        print_list(&results);
                    } else {
                        printf("No livers found with name %s %s\n", surname, name);
                    }
                } else {
                    print_error(result);
                }
                delete_list(&results);
                break;
            }
            
            case 8: {
                unsigned int id;
                printf("Enter ID of liver to modify: ");
                scanf("%u", &id);
                
                size_t index;
                ErrorCode result = find_liver_by_id(&list, id, &index);
                if (result == SUCCESS) {
                    LIST_TYPE new_data = input_liver();
                    new_data.id = id; // Сохраняем оригинальный ID
                    
                    result = modify_liver(&list, index, new_data, &undo_stack);
                    if (result == SUCCESS) {
                        modification_count++;
                        printf("Liver modified successfully\n");
                    } else {
                        print_error(result);
                    }
                } else {
                    printf("Liver with ID %u not found\n", id);
                }
                break;
            }
            
            case 9: {
                size_t n = modification_count / 2;
                if (n > 0) {
                    printf("Undoing last %zu operations...\n", n);
                    ErrorCode result = undo_operations(&list, &undo_stack, n);
                    if (result == SUCCESS) {
                        modification_count = 0; // Сбрасываем счетчик после отмены
                        printf("Undo completed successfully\n");
                    } else {
                        print_error(result);
                    }
                } else {
                    printf("No operations to undo\n");
                }
                break;
            }
            
            case 10:
                printf("Operations stack size: %zu\n", undo_stack.size);
                break;
            
            case 0:
                printf("Exiting...\n");
                break;
            
            default:
                printf("Invalid option\n");
                break;
        }
    } while (choice != 0);
    
    // Очистка памяти
    delete_list(&list);
    delete_operation_stack(&undo_stack);
    
    return 0;
}