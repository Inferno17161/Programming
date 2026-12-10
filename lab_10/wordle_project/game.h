#ifndef GAME_H
#define GAME_H

#define WORD_LEN 5
#define MAX_ATTEMPTS 6
#define MAX_WORDS 1000

typedef enum {
    STATE_UNUSED = 0,
    STATE_ABSENT = 1,
    STATE_PRESENT = 2,
    STATE_CORRECT = 3
} LetterState;

typedef struct {
    char word[WORD_LEN + 1];
    LetterState states[WORD_LEN];
} Attempt;

typedef struct {
    char secret[WORD_LEN + 1];
    Attempt attempts[MAX_ATTEMPTS];
    int current_attempt;
    LetterState keyboard[26];
    int is_won;
} GameState;

typedef struct {
    char words[MAX_WORDS][WORD_LEN + 1];
    int count;
} Dictionary;

int load_dictionary(const char *filename, Dictionary *dict);
void get_random_word(const Dictionary *dict, char *out_word);
int is_valid_guess(const char *input);
void print_banner(void);
int show_menu(void);
void show_rules(void);
void render_game(const GameState *game);
#endif

