# Лабораторная работа №15

МИНИСТЕРСТВО НАУКИ И ВЫСШЕГО ОБРАЗОВАНИЯ  
РОССИЙСКОЙ ФЕДЕРАЦИИ

Федеральное государственное автономное образовательное учреждение  
высшего образования

«СЕВЕРО-КАВКАЗСКИЙ ФЕДЕРАЛЬНЫЙ УНИВЕРСИТЕТ»

Институт перспективной инженерии  
Департамент цифровых робототехнических систем и электроники

## Отчёт к лабораторной работе № 15

Алгоритм Кнута-Морриса-Пратта. STL (обзор)

Дисциплина: Алгоритмы и структуры данных  
Вариант 8

Выполнил: Рождествин Даниил Сергеевич  
2 курс, группа ПИЖ-б-о-25-2  
Направление 09.03.04 «Программная инженерия»  
  
Проверил: Новикова Е. Н.  
Заведующая Межинститутской базовой кафедрой ДЦРСЭИПИ

Ставрополь 2026

## 1 Цель работы

Изучить префикс-функцию и поиск Кнута-Морриса-Пратта, реализовать регистронезависимый поиск всех вхождений и применить контейнер STL для подсчёта уникальных элементов.

## 2 Теоретическая часть

Пусть T - текст длины n, P - образец длины m. Требуется найти все начальные позиции P в T. Наивный поиск заново сравнивает образец в каждой позиции и требует O(nm) сравнений в худшем случае.

Префикс-функция π[i] равна длине наибольшего собственного префикса P[0..i], совпадающего с её суффиксом. При вычислении начинаем с j=π[i−1]. Пока символы не совпадают, заменяем j на π[j−1]. При совпадении увеличиваем j. Для варианта 8 все сравнения выполняются после приведения латинских букв к нижнему регистру.

| i | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
| --- | --- | --- | --- | --- | --- | --- | --- |
| P[i] | a | b | a | b | a | c | a |
| π[i] | 0 | 0 | 1 | 2 | 3 | 0 | 1 |

КМП хранит j - число совпавших символов образца. При несовпадении использует π для перехода к подходящему префиксу, не возвращаясь по тексту назад. После полного совпадения сохраняет позицию i+1−m и присваивает j=π[m−1]. Так находятся и перекрывающиеся вхождения.

STL объединяет контейнеры, итераторы и алгоритмы. `vector` хранит элементы непрерывно, `list` - в узлах списка, `set` и `map` поддерживают упорядоченные ключи, `unordered_set` и `unordered_map` используют хеширование. В этой работе `unordered_set<int>` создаётся из массива; повторная вставка равного значения не увеличивает размер множества.

## 3 Постановка задачи

Вариант 8:

1. Реализовать префикс-функцию и регистронезависимый поиск КМП.
2. Найти все позиции вхождений, включая перекрывающиеся, и вывести их с нумерацией от 0.
3. Подсчитать уникальные элементы числового массива через `unordered_set`.
4. Считывать текст, образец и массив с клавиатуры.

Без аргументов и с `--demo` выполняется фиксированный пример. С `--interactive` вводятся три строки: текст, образец, целые числа через пробел. Пробелы в тексте и образце учитываются. Пустой образец возвращает пустой список, как в алгоритме задания. Пустой массив допустим. Регистронезависимость относится к латинским буквам ASCII; остальные байты сравниваются точно, позиции измеряются в байтах. Обработка регистра кириллицы относится к варианту 9. Успешное завершение имеет код 0, ошибка ввода - 1.

Пример ввода:

```text
aBaBaBA
AbA
5 2 5 -1 2 9 -1
```

## 4 Полный листинг программы с комментариями

### kmp.hpp

```cpp
#pragma once
#include <string>
#include <unordered_set>
#include <vector>

namespace lab15 {
// В варианте 8 регистр меняется для латинских букв ASCII.
inline char lowerAscii(char c) {
    return c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a') : c;
}

inline std::vector<std::size_t> prefixFunction(const std::string& pattern) {
    std::vector<std::size_t> pi(pattern.size(), 0);
    for (std::size_t i = 1; i < pattern.size(); ++i) {
        std::size_t j = pi[i - 1];
        // Переходим к следующему собственному префиксу, не проверяя всё заново.
        while (j > 0 && lowerAscii(pattern[i]) != lowerAscii(pattern[j]))
            j = pi[j - 1];
        if (lowerAscii(pattern[i]) == lowerAscii(pattern[j])) ++j;
        pi[i] = j;
    }
    return pi;
}

inline std::vector<std::size_t> kmpSearch(const std::string& text,
                                          const std::string& pattern) {
    std::vector<std::size_t> positions;
    // Как в задании, пустой образец не даёт вхождений.
    if (pattern.empty() || pattern.size() > text.size()) return positions;
    const auto pi = prefixFunction(pattern);
    std::size_t j = 0;
    for (std::size_t i = 0; i < text.size(); ++i) {
        while (j > 0 && lowerAscii(text[i]) != lowerAscii(pattern[j]))
            j = pi[j - 1];
        if (lowerAscii(text[i]) == lowerAscii(pattern[j])) ++j;
        if (j == pattern.size()) {
            positions.push_back(i + 1 - pattern.size());
            // Сохраняем совпавший суффикс, чтобы находить перекрывающиеся вхождения.
            j = pi[j - 1];
        }
    }
    return positions;
}

inline std::size_t countUnique(const std::vector<int>& values) {
    // Хеш-множество хранит каждое значение только один раз.
    const std::unordered_set<int> unique(values.begin(), values.end());
    return unique.size();
}
} // namespace lab15
```

### main.cpp

```cpp
#include "kmp.hpp"
#include <iostream>
#include <sstream>
#include <stdexcept>

std::string readLine() {
    std::string s;
    if (!std::getline(std::cin, s)) throw std::runtime_error("Unexpected EOF");
    if (!s.empty() && s.back() == '\r') s.pop_back();
    return s;
}

void process(const std::string& text, const std::string& pattern,
             const std::vector<int>& values) {
    std::cout << "Text: " << text << "\nPattern: " << pattern << "\nPrefix function:";
    for (auto x : lab15::prefixFunction(pattern)) std::cout << ' ' << x;
    std::cout << "\nPositions (0-based):";
    const auto positions = lab15::kmpSearch(text, pattern);
    for (auto x : positions) std::cout << ' ' << x;
    std::cout << "\nMatches: " << positions.size() << "\nElements:";
    for (int x : values) std::cout << ' ' << x;
    std::cout << "\nUnique elements: " << lab15::countUnique(values) << '\n';
}

int main(int argc, char* argv[]) {
    try {
        if (argc == 1 || (argc == 2 && std::string(argv[1]) == "--demo")) {
            process("aBaBaBA", "AbA", {5, 2, 5, -1, 2, 9, -1});
        } else if (argc == 2 && std::string(argv[1]) == "--interactive") {
            std::cout << "Enter text:\n";
            const auto text = readLine();
            std::cout << "Enter pattern:\n";
            const auto pattern = readLine();
            std::cout << "Enter integer elements on one line:\n";
            std::istringstream input(readLine());
            std::vector<int> values;
            std::string token;
            while (input >> token) {
                // Проверяем весь токен: строка 12abc не должна превращаться в 12.
                std::istringstream field(token);
                int value; char extra;
                if (!(field >> value) || (field >> extra))
                    throw std::invalid_argument("Expected integer elements");
                values.push_back(value);
            }
            process(text, pattern, values);
        } else throw std::invalid_argument("Usage: lab15 [--demo|--interactive]");
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
```

### tests.cpp

```cpp
#include "kmp.hpp"
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>

void require(bool ok) {
    if (!ok) throw std::runtime_error("Test failed");
}

// Независимый эталон: сравниваем каждую позицию простым перебором.
std::vector<std::size_t> naive(const std::string& t, const std::string& p) {
    std::vector<std::size_t> result;
    if (p.empty() || p.size() > t.size()) return result;
    for (std::size_t i = 0; i <= t.size() - p.size(); ++i) {
        std::size_t j = 0;
        while (j < p.size() && lab15::lowerAscii(t[i+j]) == lab15::lowerAscii(p[j])) ++j;
        if (j == p.size()) result.push_back(i);
    }
    return result;
}

int main() {
    using namespace lab15;
    require(prefixFunction("aBaBaCa") == std::vector<std::size_t>({0,0,1,2,3,0,1}));
    require(prefixFunction("").empty());
    require(kmpSearch("aBaBaBA", "AbA") == std::vector<std::size_t>({0,2,4}));
    require(kmpSearch("aaaa", "AA") == std::vector<std::size_t>({0,1,2}));
    require(kmpSearch("abc", "").empty());
    require(kmpSearch("", "abc").empty());
    require(kmpSearch("ab", "abc").empty());
    require(kmpSearch("abc", "x").empty());
    require(kmpSearch("a b A B", "A B") == std::vector<std::size_t>({0,4}));
    require(countUnique({}) == 0);
    require(countUnique({5,2,5,-1,2,9,-1}) == 4);
    require(countUnique({std::numeric_limits<int>::min(), 0,
                         std::numeric_limits<int>::max(), 0}) == 3);
    std::cout << "PASS: prefix, case, overlaps, empty, absent, spaces, unique\n";
    std::mt19937 rng(15);
    const std::string alphabet = "abAB !";
    for (int test = 0; test < 3000; ++test) {
        std::string t(rng()%80, ' '), p(rng()%15, ' ');
        for (char& c : t) c = alphabet[rng()%alphabet.size()];
        for (char& c : p) c = alphabet[rng()%alphabet.size()];
        require(kmpSearch(t,p) == naive(t,p));
        // Проверяем определение префикс-функции прямым перебором длин.
        const auto pi = prefixFunction(p);
        for (std::size_t i = 0; i < p.size(); ++i) {
            std::size_t best = 0;
            for (std::size_t len = 1; len <= i; ++len) {
                bool equal = true;
                for (std::size_t j = 0; j < len; ++j)
                    equal = equal && lowerAscii(p[j]) == lowerAscii(p[i+1-len+j]);
                if (equal) best = len;
            }
            require(pi[i] == best);
        }
    }
    require(kmpSearch(std::string(100000, 'A'), std::string(999, 'a')+'b').empty());
    std::cout << "PASS: 3000 random cases against naive search and prefix definition\n"
              << "PASS: long repetitive text\nAll tests passed\n";
}
```

### test_cli.py

```python
"""Запуск: python test_cli.py путь_к_lab15.exe."""
import subprocess
import sys

exe = sys.argv[1]
# Каждый сценарий проверяет код завершения и значимые фрагменты вывода.
cases = [
    ('mixed case and overlaps', 'aBaBaBA\nAbA\n5 2 5 -1 2 9 -1\n', 0,
     ['Positions (0-based): 0 2 4', 'Unique elements: 4']),
    ('spaces', 'A B a b\na B\n\n', 0, ['Positions (0-based): 0 4', 'Unique elements: 0']),
    ('all empty', '\n\n\n', 0, ['Matches: 0', 'Unique elements: 0']),
    ('absent', 'abc\nx\n1 1 1\n', 0, ['Matches: 0', 'Unique elements: 1']),
    ('long pattern', 'a\nabc\n\n', 0, ['Matches: 0']),
    ('bad integer', 'a\na\n12abc\n', 1, ['Expected integer']),
    ('overflow', 'a\na\n999999999999999999999\n', 1, ['Expected integer']),
    ('EOF', '', 1, ['Unexpected EOF']),
]
# Передаём строки через stdin, включая пустые строки и недопустимые числа.
for name, data, code, fragments in cases:
    p = subprocess.run([exe, '--interactive'], input=data, text=True,
                       capture_output=True, timeout=10)
    assert p.returncode == code and all(s in p.stdout+p.stderr for s in fragments), (name, p)
    print('PASS:', name)
for args in (['--unknown'], ['--demo', 'extra']):
    assert subprocess.run([exe]+args, capture_output=True, timeout=10).returncode == 1
print('PASS: invalid command line\nAll CLI tests passed')
```

## 5 Результаты работы

| Проверка | Вход | Результат |
| --- | --- | --- |
| Разный регистр и перекрытия | aBaBaBA, AbA | Позиции 0, 2, 4; 3 вхождения |
| Префикс-функция образца | AbA | 0, 0, 1 |
| Уникальные элементы | 5, 2, 5, −1, 2, 9, −1 | 4 |
| Пробелы и регистр | A B a b, a B | Позиции 0, 4 |
| Нет совпадений | abc, x | 0 вхождений |
| Пустой образец | abc, пустая строка | 0 вхождений |
| Пустой массив | пустая строка чисел | 0 уникальных элементов |

![Регистронезависимый поиск и подсчёт уникальных элементов](screenshots/demo.png)

![Ввод с клавиатуры: текст с пробелами](screenshots/interactive.png)

В `tests.cpp` выполнено 3000 сравнений КМП с независимым наивным поиском. Префикс-функция проверена перебором всех собственных префиксов, отдельно проверен длинный повторяющийся текст. Консольные проверки охватывают корректный ввод, пустые строки, переполнение целого числа, недопустимые токены, EOF и неизвестные аргументы. Все проверки прошли.

![Результаты автоматических проверок](screenshots/tests.png)

## 6 Анализ сложности и запуск

В префикс-функции индекс i только увеличивается, j увеличивается не более m раз, а каждый откат уменьшает j. Суммарное число откатов линейно. Поиск аналогично выполняет O(n) переходов; построение π требует O(m).

| Операция | Время | Дополнительная память |
| --- | --- | --- |
| Префикс-функция | O(m) | O(m) |
| КМП вместе с подготовкой | O(n+m) | O(m+k), включая k позиций ответа |
| Подсчёт уникальных из q чисел | В среднем O(q), в худшем O(q²) при коллизиях | O(u), u - число уникальных |

Сборка и проверки из папки `lab15`:

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp -o lab15.exe
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests.cpp -o tests.exe
./lab15.exe --demo
./lab15.exe --interactive
./tests.exe
python test_cli.py ./lab15.exe
```

## 7 Ответы на контрольные вопросы

1. **В чём идея КМП?**

   Использовать уже совпавшую часть образца: префикс-функция указывает, какое сравнение продолжить после несовпадения.

2. **Что такое префикс-функция и как она вычисляется?**

   Это длины собственных префиксов, совпадающих с суффиксами. Для очередного символа продолжают предыдущий результат и при несовпадении переходят к π[j−1].

3. **Какова временная сложность КМП и почему?**

   O(n+m). Индекс текста не уменьшается, а число уменьшений j ограничено числом его предыдущих увеличений.

4. **Как выполняется восстановление при несовпадении?**

   Переход j=π[j−1] оставляет наибольшую подходящую границу уже совпавшего фрагмента. Переход повторяют до совпадения или j=0.

5. **В чём преимущество перед наивным поиском?**

   КМП гарантирует линейное время, в том числе на длинных повторяющихся строках, где наивный поиск повторяет много сравнений.

6. **Какие контейнеры STL и когда использовать?**

   `vector` - для индексируемой последовательности, `deque` - для добавления с двух концов, `list` - для изменения по известным итераторам, множества и словари - для ключей, `queue` и `stack` - для заданного порядка доступа.

7. **В чём разница vector и list?**

   `vector` имеет произвольный доступ O(1), но сдвигает элементы при вставке в середину. `list` не имеет индексного доступа; вставка и удаление по известному итератору выполняются за O(1).

8. **В чём разница set и unordered_set?**

   `set` упорядочен, основные операции O(log n). `unordered_set` не задаёт порядок и даёт в среднем O(1), в худшем O(n) на операцию.

9. **В чём разница map и unordered_map?**

   Оба связывают уникальный ключ со значением. `map` хранит порядок ключей и работает за O(log n), `unordered_map` использует хеширование со средней стоимостью O(1).

10. **Как работают итераторы?**

   Итератор обозначает позицию элемента. Диапазон [begin,end) включает начало и исключает конец; end нельзя разыменовывать. Допустимые операции зависят от категории итератора.

11. **Какие алгоритмы STL известны?**

   `sort` сортирует, `find` ищет, `count_if` считает по условию, `transform` преобразует, `reverse` меняет порядок, `accumulate` вычисляет свёртку.

12. **Что такое лямбда-выражение?**

   Анонимный функциональный объект с параметрами и захватом окружения, например `[](int x){ return x%2==0; }` как предикат для `count_if`.

13. **Как удалять элементы во время итерации?**

   Использовать возвращённый `erase` итератор: `it=container.erase(it)`. При сохранении элемента выполняют `++it`; правила инвалидирования зависят от контейнера.

14. **Что такое erase-remove?**

   `remove` перемещает сохраняемые элементы в начало и возвращает новый логический конец. `erase` удаляет оставшийся хвост контейнера.

15. **Как изменить порядок обхода?**

   Использовать обратные итераторы `rbegin/rend`, `reverse` для последовательности или сортировку с нужным компаратором. Для неупорядоченного множества заданный порядок напрямую не гарантируется.

## 8 Выводы

Реализован линейный регистронезависимый поиск с префикс-функцией и поддержкой перекрытий. Контейнер unordered_set применён для подсчёта различных значений. Корректность подтверждена независимым перебором и проверками пользовательского ввода.

## 9 Ссылка на Git-репозиторий

[Лабораторная работа №15 на GitHub](https://github.com/bis1mus192/algorithms-and-data-structures/tree/main/lab15)
