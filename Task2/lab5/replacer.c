#include "replacer.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

void justify_line(char *line, int target_len) {
    int len = strlen(line);
    if (len >= target_len) {
        line[target_len] = '\0';
        return;
    }

    char temp[MAX_OUTPUT_LINE + 1];
    strcpy(temp, line);
    char *words[80];
    int space_blocks[80] = {0};
    int word_count = 0;
    int in_word = 0, current_spaces = 0;

    for (int i = 0; i <= len; i++) {
        if (i < len && !isspace((unsigned char)temp[i])) {
            if (!in_word) {
                in_word = 1;
                words[word_count] = &temp[i];
                if (word_count > 0)
                    space_blocks[word_count - 1] = current_spaces;
                current_spaces = 0;
                word_count++;
            }
        } else {
            if (in_word) {
                in_word = 0;
                temp[i] = '\0';
            }
            if (i < len) current_spaces++;
        }
    }

    if (word_count <= 1) {
        while (len < target_len) line[len++] = ' ';
        line[target_len] = '\0';
        return;
    }

    int total_words_len = 0;
    for (int i = 0; i < word_count; i++)
        total_words_len += strlen(words[i]);

    int total_spaces_needed = target_len - total_words_len;
    int current_total_spaces = 0;
    for (int i = 0; i < word_count - 1; i++)
        current_total_spaces += space_blocks[i];

    int spaces_to_add = total_spaces_needed - current_total_spaces;
    if (spaces_to_add <= 0) {
        line[target_len] = '\0';
        return;
    }

    int base_add = spaces_to_add / (word_count - 1);
    int extra_add = spaces_to_add % (word_count - 1);

    char justified[MAX_OUTPUT_LINE + 1] = {0};
    int pos = strlen(strcpy(justified, words[0]));

    for (int i = 0; i < word_count - 1 && pos < target_len; i++) {
        int new_spaces = space_blocks[i] + base_add + (extra_add-- > 0 ? 1 : 0);
        for (int j = 0; j < new_spaces && pos < target_len; j++)
            justified[pos++] = ' ';
        int word_len = strlen(words[i + 1]);
        if (pos + word_len <= target_len) {
            strcpy(justified + pos, words[i + 1]);
            pos += word_len;
        }
    }
    justified[target_len] = '\0';
    strcpy(line, justified);
}

void clean_string(char *str) {
    char *start = str;
    char *end = str + strlen(str) - 1;
    while (*start && isspace((unsigned char)*start)) start++;
    while (end > start && isspace((unsigned char)*end)) end--;
    size_t len = end - start + 1;
    memmove(str, start, len);
    str[len] = '\0';
}

int count_words(const char *str) {
    int count = 0, in_word = 0;
    for (int i = 0; str[i]; i++) {
        if (isspace((unsigned char)str[i])) {
            in_word = 0;
        } else if (!in_word) {
            count++;
            in_word = 1;
        }
    }
    return count;
}

void validate(char *line, FILE *output_file) {
    clean_string(line);
    int len = strlen(line);
    if (len == 0) {
        fprintf(output_file, "\n");
        return;
    }
    if (count_words(line) > 1 && len < MAX_OUTPUT_LINE)
        justify_line(line, MAX_OUTPUT_LINE);
    fprintf(output_file, "%s\n", line);
}


ErrorCode format_text(const char *input_path, const char *output_path) {
    FILE *input_file = fopen(input_path, "r");
    if (!input_file) return ERR_INPUT_FILE;

    FILE *output_file = fopen(output_path, "w");
    if (!output_file) {
        fclose(input_file);
        return ERR_OUTPUT_FILE;
    }

    char *line = (char*)malloc((MAX_LINE_LEN) * sizeof(char));
    if (!line) {
        fclose(input_file);
        fclose(output_file);
        return ERR_MEMORY;
    }

    char output_buffer[MAX_OUTPUT_LINE + 1];

    while (fgets(line, MAX_LINE_LEN, input_file)) {
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n')
            line[--len] = '\0';

        int fragment_num = 1;

        // Обработка пустой строки
        if (len == 0) {
            fprintf(output_file, "\n");
            continue;
        }

        // Если строка помещается целиком — выводим как есть (с начальными пробелами!)
        if (len <= MAX_OUTPUT_LINE) {
            fprintf(output_file, "%s\n", line);
            continue;
        }

        size_t pos = 0;

        // === Обработка первой части: сохраняем начальные пробелы и выравниваем до MAX_OUTPUT_LINE ===
        {
            // 1. Находим длину начального отступа
            size_t indent = 0;
            while (indent < len && isspace((unsigned char)line[indent])) {
                indent++;
            }

            // Если строка состоит только из пробелов
            if (indent >= len) {
                // Выводим как есть (или обрезаем до MAX_OUTPUT_LINE)
                fprintf(output_file, "%.*s\n", (int)MAX_OUTPUT_LINE, line);
                pos = len; // вся строка обработана
                fragment_num++; // формально 1 фрагмент
                continue;
            }

            // 2. Сколько места осталось под содержимое
            size_t max_content_len = (MAX_OUTPUT_LINE > indent) ? (MAX_OUTPUT_LINE - indent) : 0;

            if (max_content_len == 0) {
                fprintf(output_file, "%.*s\n", (int)MAX_OUTPUT_LINE, line);
                pos = MAX_OUTPUT_LINE;
            } else {
                const char *content = line + indent;
                size_t content_len = len - indent;

                size_t copy_content_len = max_content_len;
                if (content_len > max_content_len && !isspace((unsigned char)content[max_content_len])) {
                    size_t last_space = max_content_len;
                    while (last_space > 0 && !isspace((unsigned char)content[last_space])) {
                        last_space--;
                    }
                    copy_content_len = (last_space == 0) ? max_content_len : last_space;
                } else if (content_len <= max_content_len) {
                    copy_content_len = content_len;
                }

                // 4. Копируем тело и удаляем trailing пробелы
                char body[MAX_OUTPUT_LINE + 1];
                strncpy(body, content, copy_content_len);
                body[copy_content_len] = '\0';

                int body_len = (int)strlen(body);
                while (body_len > 0 && isspace((unsigned char)body[body_len - 1])) {
                    body_len--;
                }
                body[body_len] = '\0';

                // 5. Выравнивание или дополнение пробелами
                int word_cnt = count_words(body);
                if (body_len > 0 && word_cnt > 1 && body_len < (int)max_content_len) {
                    justify_line(body, (int)max_content_len);
                } else {
                    // Заполняем до max_content_len
                    while (body_len < (int)max_content_len) {
                        body[body_len++] = ' ';
                    }
                    body[body_len] = '\0';
                }

                // 6. Собираем финальную строку
                char final_line[MAX_OUTPUT_LINE + 1];
                int final_pos = 0;

                // Отступ
                for (size_t i = 0; i < indent && final_pos < MAX_OUTPUT_LINE; i++) {
                    final_line[final_pos++] = line[i];
                }

                // Тело
                int body_used = (final_pos + (int)strlen(body) <= MAX_OUTPUT_LINE) 
                    ? (int)strlen(body) 
                    : (MAX_OUTPUT_LINE - final_pos);
                strncpy(final_line + final_pos, body, body_used);
                final_pos += body_used;

                // Дополняем до MAX_OUTPUT_LINE (на всякий случай)
                while (final_pos < MAX_OUTPUT_LINE) {
                    final_line[final_pos++] = ' ';
                }
                final_line[MAX_OUTPUT_LINE] = '\0';

                fprintf(output_file, "%s\n", final_line);
                pos = indent + copy_content_len;
            }

            fragment_num++;
            while (pos < len && isspace((unsigned char)line[pos])) {
                pos++;
            }
        }

        // === Обработка оставшихся частей (без начальных пробелов) ===
        while (pos < len) {
            // Пропускаем пробелы (уже сделано выше, но на всякий случай)
            while (pos < len && isspace((unsigned char)line[pos])) pos++;
            if (pos >= len) break;

            size_t word_end = pos;
            while (word_end < len && !isspace((unsigned char)line[word_end])) word_end++;

            // Слишком длинное слово
            if (word_end - pos > MAX_OUTPUT_LINE) {
                fprintf(output_file, "%.*s\n", (int)(word_end - pos), line + pos);
                fragment_num++;
                pos = word_end;
                continue;
            }

            // Последний фрагмент
            if (len - pos <= MAX_OUTPUT_LINE) {
                strncpy(output_buffer, line + pos, len - pos);
                output_buffer[len - pos] = '\0';
                clean_string(output_buffer);
                int buf_len = strlen(output_buffer);
                if (buf_len == 0) {
                    fprintf(output_file, "\n");
                } else {
                    fprintf(output_file, "%s\n", output_buffer);
                }
                break;
            }

            // Разбиваем по MAX_OUTPUT_LINE
            size_t break_pos = pos + MAX_OUTPUT_LINE;
            size_t last_space = break_pos;

            if (break_pos < len && isspace((unsigned char)line[break_pos])) {
                strncpy(output_buffer, line + pos, MAX_OUTPUT_LINE);
                output_buffer[MAX_OUTPUT_LINE] = '\0';
                clean_string(output_buffer);
                int buf_len = strlen(output_buffer);
                int word_cnt = count_words(output_buffer);
                if (buf_len > 0 && word_cnt > 1 && buf_len < MAX_OUTPUT_LINE) {
                    justify_line(output_buffer, MAX_OUTPUT_LINE);
                }
                fprintf(output_file, "%s\n", buf_len > 0 ? output_buffer : "");
                fragment_num++;
                pos = break_pos + 1;
            } else {
                while (last_space > pos && !isspace((unsigned char)line[last_space]))
                    last_space--;
                if (last_space > pos) {
                    strncpy(output_buffer, line + pos, last_space - pos);
                    output_buffer[last_space - pos] = '\0';
                    clean_string(output_buffer);
                    int buf_len = strlen(output_buffer);
                    int word_cnt = count_words(output_buffer);
                    if (buf_len > 0 && word_cnt > 1 && buf_len < MAX_OUTPUT_LINE) {
                        justify_line(output_buffer, MAX_OUTPUT_LINE);
                    }
                    fprintf(output_file, "%s\n", buf_len > 0 ? output_buffer : "");
                    fragment_num++;
                    pos = last_space + 1;
                } else {
                    // Fallback
                    strncpy(output_buffer, line + pos, MAX_OUTPUT_LINE);
                    output_buffer[MAX_OUTPUT_LINE] = '\0';
                    fprintf(output_file, "%s\n", output_buffer);
                    fragment_num++;
                    pos += MAX_OUTPUT_LINE;
                }
            }
        }
    }

    free(line);
    fclose(input_file);
    fclose(output_file);
    return ERR_OK;
}