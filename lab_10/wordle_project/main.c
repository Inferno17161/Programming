#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "game.h"

#ifdef _WIN32
#include <windows.h>
#endif

// Логика проверки слова с корректным учетом повторяющихся букв
void evaluate_guess(GameState *game, const char *guess) {
    int idx = game->current_attempt;
    strcpy(game->attempts[idx].word, guess);

    int secret_used[WORD_LEN] = {0};

    // 1-й проход: ищем точные совпадения (Зеленый)
    for (int i = 0; i < WORD_LEN; i++) {
        if (guess[i] == game->secret[i]) {
            game->attempts[idx].states[i] = STATE_CORRECT;
            secret_used[i] = 1;
            game->keyboard[guess[i] - 'A'] = STATE_CORRECT;
        } else {
            game->attempts[idx].states[i] = STATE_ABSENT;
        }
    }

    // 2-й проход: ищем буквы не на своем месте (Желтый)
    for (int i = 0; i < WORD_LEN; i++) {
        if (game->attempts[idx].states[i] == STATE_CORRECT) {
            continue;
        }
        for (int j = 0; j < WORD_LEN; j++) {
            if (!secret_used[j] && guess[i] == game->secret[j]) {
                game->attempts[idx].states[i] = STATE_PRESENT;
                secret_used[j] = 1;
                if (game->keyboard[guess[i] - 'A'] < STATE_PRESENT) {
                    game->keyboard[guess[i] - 'A'] = STATE_PRESENT;
                }
                break;
            }
        }
        if (game->attempts[idx].states[i] == STATE_ABSENT &&
            game->keyboard[guess[i] - 'A'] == STATE_UNUSED) {
            game->keyboard[guess[i] - 'A'] = STATE_ABSENT;
        }
    }

    if (strcmp(guess, game->secret) == 0) {
        game->is_won = 1;
    }
    game->current_attempt++;
}

void play_round(const Dictionary *dict) {
    GameState game;
    memset(&game, 0, sizeof(GameState));
    get_random_word(dict, game.secret);

    char input[128];

    while (game.current_attempt < MAX_ATTEMPTS && !game.is_won) {
        render_game(&game);
        printf("  Введите слово из 5 букв: ");

        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        input[strcspn(input, "\r\n")] = '\0';

        if (!is_valid_guess(input)) {
            printf("\033[1;31m  [Ошибка] Введите ровно 5 латинских букв без цифр и пробелов!\033[0m\n");
            continue;
        }

        for (int i = 0; i < WORD_LEN; i++) {
            input[i] = (char)toupper((unsigned char)input[i]);
        }

        evaluate_guess(&game, input);
    }

    render_game(&game);
    if (game.is_won) {
        printf("\033[1;32m  ПОБЕДА! Вы угадали слово %s за %d попыток!\033[0m\n\n",
               game.secret, game.current_attempt);
    } else {
        printf("\033[1;31m  ПОРАЖЕНИЕ! Загаданное слово было: %s\033[0m\n\n", game.secret);
    }
}

int main(void) {
#ifdef _WIN32
    // Включаем поддержку UTF-8 и ANSI-цветов в консоли Windows
    SetConsoleOutputCP(CP_UTF8);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif

    srand((unsigned int)time(NULL));

    Dictionary dict;
    if (!load_dictionary("words.txt", &dict)) {
        printf("Завершение работы из-за ошибки словаря.\n");
        return 1;
    }

    int running = 1;
    while (running) {
        int choice = show_menu();
        switch (choice) {
            case 1:
                play_round(&dict);
                break;
            case 2:
                show_rules();
                break;
            case 3:
                printf("  До встречи!\n");
                running = 0;
                break;
            default:
                printf("\033[1;31m  [Ошибка] Введите число от 1 до 3!\033[0m\n");
                break;
        }
    }

    return 0;
}

