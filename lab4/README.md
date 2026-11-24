# Лабораторная работа 4

Односвязный и двусвязный списки. Вариант 8, средний уровень.
Рождествин Даниил Сергеевич, ПИЖ-б-о-25-2.

Основное задание: DoublyLinkedList<T>::isPalindrome(), встречный обход,
O(n) времени и O(1) дополнительной памяти. Пустой список — палиндром.
Базовая часть: SinglyLinkedList<T>, push_front, find, remove и удаление
всех чётных элементов через remove_if за один проход.

## Сборка

```sh
g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp -o lab4
./lab4
```

MSVC: `cl /utf-8 /std:c++17 /EHsc main.cpp /Fe:lab4.exe`.

Встроенные assert включены независимо от NDEBUG. output.txt содержит
фактический вывод, screenshots/results.png — изображение этого вывода.
Отчёт Word включает листинг, сложности и ответы на 15 вопросов.

Копирование и перемещение контейнеров не предоставлены. Каждый список
единолично владеет своими узлами. insert_after/erase принимают nullptr
или живой узел этого же списка; проверка принадлежности не выполняется.
Не изменяйте связи узлов извне. После erase указатель на узел недействителен.
remove удаляет первое совпадение, remove_if — все подходящие значения.
insert_after(nullptr, value) вставляет в начало, erase(nullptr) ничего не делает.
pop_front/pop_back пустого двусвязного списка вызывают underflow_error.

Репозиторий проекта: https://github.com/bis1mus192/algorithms-and-data-structures
Лабораторная работа: https://github.com/bis1mus192/algorithms-and-data-structures/tree/main/lab4
