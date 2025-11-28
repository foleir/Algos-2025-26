#ifndef STUDENT_H
#define STUDENT_H

#define MAX_NAME_LENGTH 50
#define MAX_GROUP_LENGTH 20
#define EXAMS_COUNT 5

typedef struct {
    unsigned int id;
    char first_name[MAX_NAME_LENGTH];
    char last_name[MAX_NAME_LENGTH];
    char group[MAX_GROUP_LENGTH];
    unsigned char *grades;
} Student;

// Работы со студентами
Student* read_students_from_file(const char *filename, int *count);
void free_students(Student *students, int count);
void print_student(const Student *student);
double calculate_average_grade(const Student *student);
double calculate_overall_average(Student *students, int count);

// Поиск (универсальная функция вместо 4 отдельных)
void find_students(Student *students, int count, const char *field, const char *value);

// Компараторы для сортировки
int compare_by_id(const void *a, const void *b);
int compare_by_last_name(const void *a, const void *b);
int compare_by_first_name(const void *a, const void *b);
int compare_by_group(const void *a, const void *b);

// Работы с файлами
void write_student_to_file(const char *filename, const Student *student);
void write_students_above_average(const char *filename, Student *students, int count);

// Вспомогательные функции
void to_lower_case(char *str);
int is_alpha_string(const char *str);

#endif