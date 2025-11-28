#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "student.h"

Student* read_students_from_file(const char* filename, int *count) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        return NULL;
    }
    int temp_count = 0;
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), file)) {
        temp_count++;
    }
    rewind(file);
    Student* students = malloc(temp_count * sizeof(Student));
    if (!students) {
        fclose(file);
        return NULL;
    }

    for (int i = 0; i < temp_count; ++i) {
        if (fscanf(file, "%u %49s %49s %19s", &students[i].id, students[i].first_name, students[i].last_name, students[i].group) != 4) {
            free(students);
            fclose(file);
            return NULL;
        }

        if (!is_alpha_string(students[i].first_name) || !is_alpha_string(students[i].last_name)) {
            printf("Error: contains not latins chars\n");
            free(students);
            fclose(file);
            return NULL;
        }

        students[i].grades = malloc(EXAMS_COUNT * sizeof(unsigned char));
        if (!students[i].grades) {
            for (int j = 0; j < i; ++j) {
                free(students[j].grades);
            }
            free(students);
            fclose(file);
            return NULL;
        }

        for (int j = 0; j < EXAMS_COUNT; j++) {
            char grade_char;
            // Считываем оценку как символ (букву)
            if (fscanf(file, " %c", &grade_char) != 1) {
                for (int k = 0; k <= i; ++k) {
                    free(students[k].grades);
                }
                free(students);
                fclose(file);
                return NULL;
            }
            // Преобразуем буквенную оценку в числовое значение
            // A=5, B=4, C=3, D=2, E=1, F=0 или другие системы
            switch(toupper(grade_char)) {
                case 'A': students[i].grades[j] = 5; break;
                case 'B': students[i].grades[j] = 4; break;
                case 'C': students[i].grades[j] = 3; break;
                case 'D': students[i].grades[j] = 2; break;
                case 'F': students[i].grades[j] = 1; break;
                default: 
                    if (isdigit(grade_char)) {
                        // Для числовых оценок (например, '85')
                        // Нужно дочитать остаток числа если это многозначное число
                        fseek(file, -1, SEEK_CUR); // Возвращаемся на один символ назад
                        unsigned int numeric_grade;
                        if (fscanf(file, "%u", &numeric_grade) != 1 || numeric_grade > 100) {
                            for (int k = 0; k <= i; ++k) {
                                free(students[k].grades);
                            }
                            free(students);
                            fclose(file);
                            return NULL;
                        }
                        students[i].grades[j] = (unsigned char)numeric_grade;
                    } else {
                        printf("Error: invalid grade format '%c'\n", grade_char);
                        for (int k = 0; k <= i; ++k) {
                            free(students[k].grades);
                        }
                        free(students);
                        fclose(file);
                        return NULL;
                    }
            }
        }
    }
    fclose(file);
    *count = temp_count;
    return students;
}


void free_students(Student* students, int count) {
    for (int i = 0; i < count; ++i) {
        free(students[i].grades);
    }
    free(students);
}

void print_student(const Student* student) {
    printf("ID: %u, Last Name: %s, First Name: %s, Group: %s, Grades: ", student->id, student->last_name, student->first_name, student->group);
    for (int i = 0; i < EXAMS_COUNT; ++i) {
        printf("%u ", student->grades[i]);
    }
    printf(", Average: %.2f\n", calculate_average_grade(student));
}

double calculate_average_grade(const Student* student) {
    double sum = 0;
    for (int i = 0; i < EXAMS_COUNT; ++i) {
        sum += student->grades[i];
    }
    return sum / EXAMS_COUNT;
}

double calculate_overall_average(Student* students, int count) {
    if (count == 0) {
        return 0;
    }
    double total_sum = 0;
    for (int i = 0; i < count; ++i) {
        total_sum += calculate_average_grade(&students[i]);
    }
    return total_sum / count;
}

void find_students(Student* students, int count, const char* field, const char* value) {
    int found = 0;
    
    for (int i = 0; i < count; ++i) {
        int match = 0;
        
        if (strcmp(field, "id") == 0) {
            match = (students[i].id == atoi(value));
        }
        else if (strcmp(field, "last_name") == 0) {
            char search_name[MAX_NAME_LENGTH];
            char student_name[MAX_NAME_LENGTH];
            strcpy(search_name, value);
            strcpy(student_name, students[i].last_name);
            to_lower_case(search_name);
            to_lower_case(student_name);
            match = (strcmp(student_name, search_name) == 0);
        }
        else if (strcmp(field, "first_name") == 0) {
            char search_name[MAX_NAME_LENGTH];
            char student_name[MAX_NAME_LENGTH];
            strcpy(search_name, value);
            strcpy(student_name, students[i].first_name);
            to_lower_case(search_name);
            to_lower_case(student_name);
            match = (strcmp(student_name, search_name) == 0);
        }
        else if (strcmp(field, "group") == 0) {
            match = (strcmp(students[i].group, value) == 0);
        }
        
        if (match) {
            print_student(&students[i]);
            found = 1;
        }
    }
    
    if (!found) {
        printf("Students with %s '%s' not found\n", field, value);
    }
}

// Компараторы
int compare_by_id(const void* a, const void* b) {
    const Student* studentA = (const Student* )a;
    const Student* studentB = (const Student* )b;
    return (studentA->id > studentB->id) - (studentA->id < studentB->id);
}

int compare_by_last_name(const void* a, const void* b) {
    const Student* studentA = (const Student* )a;
    const Student* studentB = (const Student* )b;
    return strcmp(studentA->last_name, studentB->last_name);
}

int compare_by_first_name(const void* a, const void* b) {
    const Student* studentA = (const Student* )a;
    const Student* studentB = (const Student* )b;
    return strcmp(studentA->first_name, studentB->first_name);
}

int compare_by_group(const void* a, const void* b) {
    const Student* studentA = (const Student* )a;
    const Student* studentB = (const Student* )b;
    return strcmp(studentA->group, studentB->group);
}

void write_student_to_file(const char* filename, const Student* student) {
    FILE *file = fopen(filename, "a");
    if (!file) {
        printf("Error opening file %s\n", filename);
        return;
    }

    double avg_grade = calculate_average_grade(student);
    fprintf(file, "ID: %u\n", student->id);
    fprintf(file, "Full Name: %s %s\n", student->last_name, student->first_name);
    fprintf(file, "Group: %s\n", student->group);
    fprintf(file, "Average grade: %.2f\n", avg_grade);
    fprintf(file, "---\n");
    
    fclose(file);
}

void write_students_above_average(const char* filename, Student* students, int count) {
    FILE *file = fopen(filename, "a");
    if (!file) {
        printf("Error opening file %s\n", filename);
        return;
    }

    double overall_avg = calculate_overall_average(students, count);
    fprintf(file, "=== Students with grade above average (%.2f) ===\n", overall_avg);
    
    for (int i = 0; i < count; ++i) {
        double student_avg = calculate_average_grade(&students[i]);
        if (student_avg > overall_avg) {
            fprintf(file, "%s %s (average: %.2f)\n", 
                    students[i].last_name, students[i].first_name, student_avg);
        }
    }
    fprintf(file, "---\n");
    fclose(file);
}

// Вспомогательные функции
void to_lower_case(char* str) {
    for (int i = 0; str[i]; ++i) {
        str[i] = tolower(str[i]);
    }
}

int is_alpha_string(const char* str) {
    for (int i = 0; str[i]; ++i) {
        if (!isalpha(str[i])) {
            return 0;
        }
    }
    return 1;
}