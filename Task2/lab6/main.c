#include <stdio.h>
#include <stdlib.h>
#include "student.h"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: <file_path> [trace_file]\n");
        return 1;
    }

    const char* trace_file = (argc >= 3) ? argv[2] : "trace.txt";
    int student_count = 0;
    Student* students = read_students_from_file(argv[1], &student_count);
    if (students == NULL) {
        printf("Error reading file %s\n", argv[1]);
        return 1;
    }
    printf("Loaded %d students\n", student_count);

    int choice;
    while (choice != 0) {
        printf("\n=== Menu ===\n");
        printf("1. Search students\n");
        printf("2. Sort students\n");
        printf("3. Write student by ID to file\n");
        printf("4. Write students above average to file\n");
        printf("5. Show all students\n");
        printf("0. Exit\n");
        printf("Choose option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                int search_choice;
                printf("\n--- Search ---\n");
                printf("1. By ID\n");
                printf("2. By last name\n");
                printf("3. By first name\n");
                printf("4. By group\n");
                printf("Choose search type: ");
                scanf("%d", &search_choice);

                switch (search_choice) {
                    case 1: {
                        unsigned int id;
                        printf("Enter ID: ");
                        scanf("%u", &id);
                        char id_str[20];
                        sprintf(id_str, "%u", id);
                        find_students(students, student_count, "id", id_str);
                        break;
                    }
                    case 2: {
                        char last_name[MAX_NAME_LENGTH];
                        printf("Enter last name: ");
                        scanf("%s", last_name);
                        find_students(students, student_count, "last_name", last_name);
                        break;
                    }
                    case 3: {
                        char first_name[MAX_NAME_LENGTH];
                        printf("Enter first name: ");
                        scanf("%s", first_name);
                        find_students(students, student_count, "first_name", first_name);
                        break;
                    }
                    case 4: {
                        char group[MAX_GROUP_LENGTH];
                        printf("Enter group: ");
                        scanf("%s", group);
                        find_students(students, student_count, "group", group);
                        break;
                    }
                    default:
                        printf("Invalid choice\n");
                }
                break;
            }
            case 2: {
                int sort_choice;
                printf("\n--- Sorting ---\n");
                printf("1. By ID\n");
                printf("2. By last name\n");
                printf("3. By first name\n");
                printf("4. By group\n");
                printf("Choose sort type: ");
                scanf("%d", &sort_choice);

                switch (sort_choice) {
                    case 1:
                        qsort(students, student_count, sizeof(Student), compare_by_id);
                        printf("Sorted by ID\n");
                        break;
                    case 2:
                        qsort(students, student_count, sizeof(Student), compare_by_last_name);
                        printf("Sorted by last name\n");
                        break;
                    case 3:
                        qsort(students, student_count, sizeof(Student), compare_by_first_name);
                        printf("Sorted by first name\n");
                        break;
                    case 4:
                        qsort(students, student_count, sizeof(Student), compare_by_group);
                        printf("Sorted by group\n");
                        break;
                    default:
                        printf("Invalid choice\n");
                }
                break;
            } 
            case 3: {
                unsigned int id;
                printf("Enter student ID to write to file: ");
                scanf("%u", &id);
                
                int found = 0;
                for (int i = 0; i < student_count; i++) {
                    if (students[i].id == id) {
                        write_student_to_file(trace_file, &students[i]);
                        found = 1;
                        printf("Data written to file %s\n", trace_file);
                        break;
                    }
                }
                if (!found) {
                    printf("Student with ID %u not found\n", id);
                }
                break;
            }
            case 4: {
                write_students_above_average(trace_file, students, student_count);
                printf("Data written to file %s\n", trace_file);
                break;
            }
            case 5: {
                printf("\n--- All students ---\n");
                for (int i = 0; i < student_count; i++) {
                    print_student(&students[i]);
                }
                break;
            }
            case 0:
                printf("Exit\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    }
    free_students(students, student_count);
    FILE* file = fopen(trace_file, "w");
    fclose(file);
    return 0;
}