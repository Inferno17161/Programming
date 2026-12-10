#include <stdio.h>
#include <stdlib.h>
#include "game.h"

#define COLOR_RESET   "\033[0m"
#define BG_GREEN      "\033[42;30;1m"
#define BG_YELLOW     "\033[43;30;1m"
#define BG_GRAY       "\033[100;37m"
#define BG_DEFAULT    "\033[47;30m"
#define TEXT_CYAN     "\033[1;36m"
#define TEXT_YELLOW   "\033[1;33m"

void print_banner(void) {
    printf("\n" TEXT_CYAN);
    printf("  =========================================\n");
    printf("  ||       W O R D L E   C - E D I T I O N ||\n");
    printf("  =========================================\n");
    printf(COLOR_RESET);
}

int show_menu(void) {
    int choice = 0;
    char buf[64];

    print_banner();
    printf("  1. Начать новую игру\n");
    printf("  2. Правила игры\n");
    printf("  3. Выход\n");
    printf("  -----------------------------------------\n");
    printf("  Выберите пункт (1-3): ");

    if (fgets(buf, sizeof(buf), stdin) != NULL) {
        if (sscanf(buf, "%d", &choice) != 1) {
            return -1;
        }
    }
    return choice;
}

void show_rules(void) {
    printf("\n" TEXT_YELLOW "  --- ПРАВИЛА ИГРЫ ---\n" COLOR_RESET);
    printf("  Угадайте загаданное английское слово из 5 букв за 6 попыток.\n");
    printf("  После каждой попытки буквы подсвечиваются:\n");
    printf("  " BG_GREEN " A " COLOR_RESET " — буква угадана и стоит на правильном месте;\n");
    printf("  " BG_YELLOW " B " COLOR_RESET " — буква есть в слове, но в другом месте;\n");
    printf("  " BG_GRAY " C " COLOR_RESET " — такой буквы в загаданном слове нет.\n\n");
}

static void print_colored_letter(char ch, LetterState state) {
    switch (state) {
        case STATE_CORRECT:
            printf(BG_GREEN " %c " COLOR_RESET " ", ch);
            break;
        case STATE_PRESENT:
            printf(BG_YELLOW " %c " COLOR_RESET " ", ch);
            break;
        case STATE_ABSENT:
            printf(BG_GRAY " %c " COLOR_RESET " ", ch);
            break;
        default:
            printf(BG_DEFAULT " %c " COLOR_RESET " ", ch);
            break;
    }
}

static void render_keyboard(const LetterState keyboard[26]) {
    const char *rows[3] = {"QWERTYUIOP", "ASDFGHJKL", "ZXCVBNM"};
    const char *indents[3] = {"  ", "    ", "       "};

    printf("\n  --- ЭКРАННАЯ КЛАВИАТУРА ---\n");
    for (int r = 0; r < 3; r++) {
        printf("%s", indents[r]);
        for (int i = 0; rows[r][i] != '\0'; i++) {
            char ch = rows[r][i];
            print_colored_letter(ch, keyboard[ch - 'A']);
        }
        printf("\n\n");
    }
}

void render_game(const GameState *game) {
    printf("\n  Попытка %d из %d:\n", game->current_attempt, MAX_ATTEMPTS);
    printf("  +--------------------+\n");
    for (int i = 0; i < MAX_ATTEMPTS; i++) {
        printf("  | ");
        if (i < game->current_attempt) {
            for (int j = 0; j < WORD_LEN; j++) {
                print_colored_letter(game->attempts[i].word[j], game->attempts[i].states[j]);
            }
        } else {
            for (int j = 0; j < WORD_LEN; j++) {
                printf("[ ] ");
            }
        }
        printf("|\n");
    }
    printf("  +--------------------+\n");
    render_keyboard(game->keyboard);
}

