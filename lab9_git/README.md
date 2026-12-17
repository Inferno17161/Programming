# Лабораторная работа №9. Работа с GitHub

## 1. Начальная настройка
Выполнена инициализация локального репозитория с главной веткой `master`, настройка глобальных параметров пользователя (`user.name`, `user.email`), привязка удалённого репозитория `origin` на GitHub и создание рабочей директории `lab9_git`.

## 2. (`add`, `commit`, `status`, `push`)
* Проверено состояние репозитория с помощью `git status` и история изменений через `git log`.
* Создан файл `sort.c` с функцией сортировки пузырьком (`bubble_sort`).
* На практике проверена работа области подготовленных файлов (**Staging Area**): при внесении правок после `git add` в коммит попадает только версия из индекса, а последующие изменения фиксируются отдельным коммитом.

## 3. Работа с ветками (`branch`, `switch`, `diff`)
* Создана ветка `mybranch` (`git checkout -b mybranch`), в которой добавлен файл `file1.txt`.
* В главной ветке `master` создан файл `file2.txt`. При переключении между ветками рабочая директория обновляется в соответствии с коммитами выбранной ветки.
* Различия между ветками проанализированы командами `git diff mybranch master` и `git log --oneline --graph --all`. Обе ветки отправлены на GitHub.

## 4. Сравнение изменений и откат (`diff`, `restore`)
* В ветке `mybranch` в `sort.c` добавлена точка входа `main()`.
* Проверено поведение `git diff` (неиндексированные правки) и `git diff --staged` (правки в индексе).
* Отработана отмена индексации через `git restore --staged sort.c` и полный откат несохранённых изменений рабочей директории через `git restore sort.c`.

## 5. Слияние веток (`Fast-Forward` и `Merge Conflicts`)
* **Fast-Forward Merge:** в ветке `feature/uppercase` содержимое `greeting.txt` переведено в верхний регистр (`HELLO`), ветка слита в основную и удалена (`git branch -d`).
* **Конфликт в `file.txt`:** при слиянии веток `branch1` и `master`, изменивших одну строку по-разному, возник конфликт слияния. Удалены служебные маркеры конфликта и выполнен завершающий коммит.
* **Конфликт в `mergesort.py`:** выполнено слияние ветки `Mergesort-Impl` (`righty.py`) в `master` (`lefty.py`), разрешено расхождение в именовании переменной (`fourth` / `last`) и порядке инициализации срезов, после чего итоговый код отправлен на GitHub.

## 6. Граф ветвлений и слияний
<img width="1000" height="801" alt="image" src="https://github.com/user-attachments/assets/ed2f49d5-9c9d-4561-9eb2-cde869008bb0" />

## 7. Все остальные скриншоты о которых спрашивали в лабораторной 
<img width="915" height="427" alt="image" src="https://github.com/user-attachments/assets/d21877c9-9b9d-41ae-b1a1-555309bf64f6" />
<img width="917" height="497" alt="image" src="https://github.com/user-attachments/assets/e2bbca92-6975-4b77-ac16-e393fd0e26b8" />
<img width="916" height="492" alt="image" src="https://github.com/user-attachments/assets/e7db7625-9150-4854-b38f-9563ba6b30d3" />
<img width="886" height="430" alt="image" src="https://github.com/user-attachments/assets/f22a2a62-12ae-4ea1-bddd-86c3191c3c57" />
<img width="925" height="427" alt="image" src="https://github.com/user-attachments/assets/afa4886c-86b3-4d3c-9e9f-b5d0859e7299" />




