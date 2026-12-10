# Игра Wordle (C-Edition)

Консольная реализация игры **Wordle** на языке C с использованием структур (`struct`), модульной архитектуры, валидации входных данных, цветной подсветки букв и экранной клавиатуры QWERTY.

## Структура проекта
* `game.h` — описание структур данных (`GameState`, `Attempt`, `Dictionary`, `LetterState`) и прототипы функций.
* `dictionary.c` — загрузка словаря из `words.txt`, фильтрация пустых и битых строк, проверка корректности ввода.
* `ui.c` — главное меню, правила игры, отрисовка игрового поля и цветной экранной клавиатуры (ANSI-цвета).
* `main.c` — основной игровой цикл и алгоритм проверки букв с учётом дубликатов.
* `Makefile` — сценарий автоматической сборки и очистки проекта.

## Сборка и запуск
```bash
mingw32-make 
./wordle    
mingw32-make clean  
```

## Скриншоты работы программы
<img width="915" height="482" alt="image" src="https://github.com/user-attachments/assets/7eb9e1b4-cf86-4193-8a82-4b669ff921ad" />
<img width="674" height="310" alt="image" src="https://github.com/user-attachments/assets/bd0aecc4-8bb2-4c40-9538-e9ec88c092ef" />
<img width="914" height="458" alt="image" src="https://github.com/user-attachments/assets/163f5caa-1d63-4af4-ae99-6b608296f08b" />
<img width="652" height="361" alt="image" src="https://github.com/user-attachments/assets/08de2e1b-d276-451c-8cfc-16502ba13956" />
<img width="674" height="466" alt="image" src="https://github.com/user-attachments/assets/a1a3df4f-a7e2-4b97-baa9-32f720e81d2f" />
