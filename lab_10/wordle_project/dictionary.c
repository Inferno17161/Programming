#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "game.h"

int is_valid_guess(const char *input) {
    if (strlen(input) != WORD_LEN) {
        return 0;
    }
    for (int i = 0; i < WORD_LEN; i++) {
        if (!isalpha((unsigned char)input[i])) {
            return 0;
        }
    }
    return 1;
}

int load_dictionary(const char *filename, Dictionary *dict) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("\033[1;31m[Ошибка]\033[0m Не удалось открыть файл '%s'!\n", filename);
        return 0;
    }

    dict->count = 0;
    char buffer[256];
    int line_num = 0;

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        line_num++;
        buffer[strcspn(buffer, "\r\n")] = '\0';
        if (strlen(buffer) == 0) {
            continue;
        }
        if (!is_valid_guess(buffer)) {
            printf("\033[1;33m[Предупреждение]\033[0m Строка %d ('%s') пропущена: некорректный формат.\n", line_num, buffer);
            continue;
        }

        if (dict->count < MAX_WORDS) {
            for (int i = 0; i < WORD_LEN; i++) {
                dict->words[dict->count][i] = (char)toupper((unsigned char)buffer[i]);
            }
            dict->words[dict->count][WORD_LEN] = '\0';
            dict->count++;
        }
    }
    fclose(file);
    if (dict->count == 0) {
        printf("\033[1;31m[Ошибка]\033[0m Файл '%s' пуст или не содержит корректных 5-буквенных слов!\n", filename);
        return 0;
    }
    return 1;
}
void get_random_word(const Dictionary *dict, char *out_word) {
    int idx = rand() % dict->count;
    strcpy(out_word, dict->words[idx]);
}

