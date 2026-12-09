# Лабораторная работа №17

МИНИСТЕРСТВО НАУКИ И ВЫСШЕГО ОБРАЗОВАНИЯ  
РОССИЙСКОЙ ФЕДЕРАЦИИ

Федеральное государственное автономное образовательное учреждение  
высшего образования

«СЕВЕРО-КАВКАЗСКИЙ ФЕДЕРАЛЬНЫЙ УНИВЕРСИТЕТ»

Институт перспективной инженерии  
Департамент цифровых робототехнических систем и электроники

## Отчёт к лабораторной работе № 17

Реализация мини-проекта с использованием алгоритмов и структур данных

Дисциплина: Алгоритмы и структуры данных  
Вариант 8

Выполнил: Рождествин Даниил Сергеевич  
2 курс, группа ПИЖ-б-о-25-2  
Направление 09.03.04 «Программная инженерия»  
  
Проверил: Новикова Е. Н.  
Заведующая Межинститутской базовой кафедрой ДЦРСЭИПИ

Ставрополь 2026

## 1 Цель работы

Разработать мини-систему с иерархией классов, полиморфизмом, контейнером STL, сортировкой и поиском. Реализовать текстовую сериализацию, обработку исключений и консольное меню.

## 2 Теоретическая часть

Сериализация переводит состояние объектов в представление для хранения; десериализация восстанавливает объекты. Для полиморфной коллекции кроме полей необходима метка конкретного типа. В работе текстовый файл содержит версию формата, число записей и тип с полями каждого персонажа. `std::quoted` сохраняет имена с пробелами, кавычками и обратными слешами. Адреса объектов и внутреннее представление `std::string` в файл не записываются.

Исключение создаётся оператором `throw`, переносит управление из `try` в подходящий `catch` и отделяет обработку ошибки от основной логики. Обработчик принимает `const std::exception&`, сохраняя информацию о конкретном типе. При раскрутке стека автоматические объекты уничтожаются: это позволяет RAII освобождать память и закрывать файлы.

Коллекция `vector<unique_ptr<Character>>` владеет объектами разных наследников. Фабричная функция создаёт нужный класс по метке. Поиск выполняется проходом коллекции с предикатом, сортировка - `stable_sort` с выбранным ключом. Виртуальный `ability()` вызывает действие конкретного персонажа через ссылку `Character`.

## 3 Постановка задачи и UML

Вариант 8 «Игровые персонажи»: Воин, Маг, Лучник. Сортировка по уровню, здоровью и силе; поиск по имени, классу и уровню. Требуются абстрактная база, минимум два наследника, контейнер STL, сохранение и загрузка текстового файла, обработка исключений и меню.

Реализованы абстрактный `Character`, наследники `Warrior`, `Mage`, `Archer` и владеющая коллекция `Roster`. Поля: имя, уровень, здоровье, сила. Допустимы 1–100 уровней, 0–10000 здоровья, 1–10000 силы, до 10000 персонажей. Имя содержит 1–120 байтов UTF-8, не состоит только из пробелов и не содержит управляющих символов. Поиск имени точный, с учётом регистра; диапазон уровней включает обе границы. Совпадающие имена допустимы, выводятся все совпадения. Сортировка по возрастанию сохраняет порядок равных ключей. Индексы от 0 относятся к текущему порядку коллекции.

![UML: Character, наследники и владеющая коллекция Roster](screenshots/uml.png)

Пустой треугольник обозначает наследование, закрашенный ромб со стороны `Roster` - композицию: коллекция владеет 0..* персонажами и определяет их время жизни.

Меню без аргументов:

| Пункт | Действие |
| --- | --- |
| 1 | Добавить персонажа: класс 1/2/3, имя, уровень, здоровье, сила |
| 2 | Показать коллекцию |
| 3 | Удалить по индексу |
| 4 | Сортировать: 1 - уровень, 2 - здоровье, 3 - сила |
| 5 | Найти по точному имени |
| 6 | Найти по классу |
| 7 | Найти по диапазону уровней |
| 8 | Выполнить способность по индексу |
| 9 | Сохранить: запрос имени файла, повтор при ошибке, пустая строка отменяет |
| 10 | Загрузить из файла |
| 0 | Выйти |

Каждое поле вводится отдельной строкой. `--demo` показывает фиксированную коллекцию, все сортировки, поиски и способности. Загрузка заменяет коллекцию только после полной проверки файла; ошибка сохраняет текущие данные. Пустая коллекция может быть сохранена и загружена. Файлы данных создаются по указанному пользователем пути во время работы программы.

Формат файла:

```text
ROSTER 1
3
Warrior "Aragorn" 10 150 40
Mage "Gandalf" 20 80 70
Archer "Legolas" 15 100 50
```

## 4 Полный листинг программы с комментариями

### characters.hpp

```cpp
#pragma once
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace lab17 {
inline void checkName(const std::string& name) {
    if (name.empty() || name.size() > 120 || name.find_first_not_of(' ') == std::string::npos)
        throw std::invalid_argument("Name must contain 1..120 bytes and not be blank");
    for (unsigned char c : name)
        if (c < 32 || c == 127) throw std::invalid_argument("Control character in name");
}
inline void checkRange(int value, int lo, int hi) {
    if (value < lo || value > hi) throw std::out_of_range("Value outside allowed range");
}

class Character {
    std::string name;
    int level, health, strength;
public:
    Character(std::string n, int l, int h, int s)
        : name(std::move(n)), level(l), health(h), strength(s) {
        checkName(name); checkRange(level, 1, 100);
        checkRange(health, 0, 10000); checkRange(strength, 1, 10000);
    }
    virtual ~Character() = default;
    virtual const char* getType() const = 0;
    virtual std::string ability() const = 0;
    const std::string& getName() const { return name; }
    int getLevel() const { return level; }
    int getHealth() const { return health; }
    int getStrength() const { return strength; }
    void print(std::ostream& out) const {
        out << getType() << ' ' << std::quoted(name) << " level=" << level
            << " health=" << health << " strength=" << strength << '\n';
    }
    // Метка динамического типа позволяет восстановить нужного наследника.
    void save(std::ostream& out) const {
        out << getType() << ' ' << std::quoted(name) << ' ' << level
            << ' ' << health << ' ' << strength << '\n';
    }
};
class Warrior final : public Character {
public:
    using Character::Character;
    const char* getType() const override { return "Warrior"; }
    std::string slash() const { return getName() + ": sword slash"; }
    std::string ability() const override { return slash(); }
};
class Mage final : public Character {
public:
    using Character::Character;
    const char* getType() const override { return "Mage"; }
    std::string castSpell() const { return getName() + ": cast spell"; }
    std::string ability() const override { return castSpell(); }
};
class Archer final : public Character {
public:
    using Character::Character;
    const char* getType() const override { return "Archer"; }
    std::string shoot() const { return getName() + ": bow shot"; }
    std::string ability() const override { return shoot(); }
};
inline bool validType(const std::string& type) {
    return type == "Warrior" || type == "Mage" || type == "Archer";
}
inline std::unique_ptr<Character> makeCharacter(const std::string& type,
        const std::string& name, int level, int health, int strength) {
    if (type == "Warrior") return std::make_unique<Warrior>(name,level,health,strength);
    if (type == "Mage") return std::make_unique<Mage>(name,level,health,strength);
    if (type == "Archer") return std::make_unique<Archer>(name,level,health,strength);
    throw std::invalid_argument("Unknown class: " + type);
}

enum class SortKey { Level = 1, Health = 2, Strength = 3 };

class Roster {
    std::vector<std::unique_ptr<Character>> items;
    void requireItems() const {
        if (items.empty()) throw std::logic_error("Collection is empty");
    }
    template<class Predicate>
    std::vector<const Character*> find(Predicate matches) const {
        requireItems();
        std::vector<const Character*> result;
        for (const auto& item : items) if (matches(*item)) result.push_back(item.get());
        return result;
    }
public:
    std::size_t size() const { return items.size(); }
    void add(std::unique_ptr<Character> item) {
        if (!item) throw std::invalid_argument("Null character");
        if (items.size() >= 10000) throw std::out_of_range("At most 10000 characters");
        items.push_back(std::move(item));
    }
    const Character& at(int index) const {
        requireItems();
        if (index < 0 || static_cast<std::size_t>(index) >= items.size())
            throw std::out_of_range("Character index does not exist");
        return *items[index];
    }
    void remove(int index) {
        if (index < 0 || static_cast<std::size_t>(index) >= items.size())
            throw std::out_of_range("Character index does not exist");
        items.erase(items.begin() + index);
    }
    void show(std::ostream& out) const {
        requireItems();
        for (std::size_t i = 0; i < items.size(); ++i) {
            out << i << ": "; items[i]->print(out);
        }
    }
    void sort(SortKey key) {
        if (key != SortKey::Level && key != SortKey::Health && key != SortKey::Strength)
            throw std::invalid_argument("Unknown sorting criterion");
        requireItems();
        // Стабильная сортировка сохраняет порядок персонажей с равным ключом.
        std::stable_sort(items.begin(), items.end(), [key](const auto& a, const auto& b) {
            if (key == SortKey::Level) return a->getLevel() < b->getLevel();
            if (key == SortKey::Health) return a->getHealth() < b->getHealth();
            return a->getStrength() < b->getStrength();
        });
    }
    std::vector<const Character*> findByName(const std::string& name) const {
        checkName(name);
        return find([&](const Character& c) { return c.getName() == name; });
    }
    std::vector<const Character*> findByType(const std::string& type) const {
        if (!validType(type)) throw std::invalid_argument("Unknown class: " + type);
        return find([&](const Character& c) { return c.getType() == type; });
    }
    std::vector<const Character*> findByLevel(int lo, int hi) const {
        checkRange(lo,1,100); checkRange(hi,1,100);
        if (lo > hi) throw std::invalid_argument("Minimum exceeds maximum");
        return find([&](const Character& c) { return lo <= c.getLevel() && c.getLevel() <= hi; });
    }
    void save(const std::string& filename) const {
        std::ofstream out(std::filesystem::u8path(filename));
        if (!out) throw std::runtime_error("Cannot open file for writing: " + filename);
        out << "ROSTER 1\n" << items.size() << '\n';
        for (const auto& item : items) item->save(out);
        // Проверяем также ошибки буферизованной записи при закрытии файла.
        out.close();
        if (!out) throw std::runtime_error("File write failed: " + filename);
    }
    void load(const std::string& filename) {
        std::ifstream in(std::filesystem::u8path(filename));
        if (!in) throw std::runtime_error("Cannot open file for reading: " + filename);
        std::string row;
        if (!std::getline(in,row) || row != "ROSTER 1")
            throw std::runtime_error("Invalid file header");
        if (!std::getline(in,row)) throw std::runtime_error("Missing record count");
        std::istringstream countLine(row);
        int count; char extra;
        if (!(countLine >> count) || (countLine >> extra) || count < 0 || count > 10000)
            throw std::runtime_error("Invalid record count");
        // Загружаем во временную коллекцию: повреждённый файл не меняет текущую.
        Roster loaded;
        for (int i = 0; i < count; ++i) {
            if (!std::getline(in,row)) throw std::runtime_error("Truncated file");
            std::istringstream record(row);
            std::string type, name;
            int level, health, strength;
            record >> type >> std::ws;
            if (record.peek() != '"' ||
                !(record >> std::quoted(name) >> level >> health >> strength) || (record >> extra))
                throw std::runtime_error("Invalid character record");
            try {
                loaded.add(makeCharacter(type,name,level,health,strength));
            } catch (const std::logic_error& e) {
                throw std::runtime_error(std::string("Invalid file data: ") + e.what());
            }
        }
        while (std::getline(in,row))
            if (row.find_first_not_of(" \t\r") != std::string::npos)
                throw std::runtime_error("Unexpected trailing file data");
        if (in.bad()) throw std::runtime_error("File read failed");
        items.swap(loaded.items);
    }
};
} // namespace lab17
```

### main.cpp

```cpp
#include "characters.hpp"
#include <iostream>

using namespace lab17;

std::string readLine(const std::string& prompt) {
    std::cout << prompt << '\n';
    std::string line;
    if (!std::getline(std::cin,line)) throw std::runtime_error("Unexpected EOF");
    if (!line.empty() && line.back() == '\r') line.pop_back();
    return line;
}
int readInt(const std::string& prompt, int lo, int hi) {
    while (true) {
        // EOF выходит во внешний обработчик, а ошибочные значения повторяют запрос.
        const auto line = readLine(prompt);
        try {
            std::istringstream input(line);
            int value; char extra;
            if (!(input >> value) || (input >> extra))
                throw std::invalid_argument("Expected one integer");
            checkRange(value,lo,hi);
            return value;
        } catch (const std::invalid_argument& e) {
            std::cout << "Error: " << e.what() << "; try again\n";
        } catch (const std::out_of_range& e) {
            std::cout << "Error: " << e.what() << "; try again\n";
        }
    }
}
std::string readName() {
    while (true) {
        const auto name = readLine("Name:");
        try { checkName(name); return name; }
        catch (const std::invalid_argument& e) { std::cout << "Error: " << e.what() << '\n'; }
    }
}
std::string readType() {
    const int type = readInt("Class: 1 Warrior, 2 Mage, 3 Archer:",1,3);
    return type == 1 ? "Warrior" : type == 2 ? "Mage" : "Archer";
}
void showMatches(const std::vector<const Character*>& found) {
    std::cout << "Found: " << found.size() << '\n';
    for (const auto* c : found) c->print(std::cout);
}
void demo() {
    Roster roster;
    roster.add(makeCharacter("Warrior","Aragorn",10,150,40));
    roster.add(makeCharacter("Mage","Gandalf",20,80,70));
    roster.add(makeCharacter("Archer","Legolas",15,100,50));
    std::cout << "INITIAL COLLECTION\n"; roster.show(std::cout);
    for (int i = 0; i < 3; ++i) std::cout << roster.at(i).ability() << '\n';
    for (auto key : {SortKey::Level, SortKey::Health, SortKey::Strength}) {
        roster.sort(key);
        std::cout << "SORT " << static_cast<int>(key) << '\n'; roster.show(std::cout);
    }
    std::cout << "SEARCH NAME Gandalf\n"; showMatches(roster.findByName("Gandalf"));
    std::cout << "SEARCH CLASS Archer\n"; showMatches(roster.findByType("Archer"));
    std::cout << "SEARCH LEVEL 10..15\n"; showMatches(roster.findByLevel(10,15));
}
void menu() {
    Roster roster;
    while (true) {
        std::cout << "\n1 Add | 2 Show | 3 Delete | 4 Sort | 5 Find name\n"
                  << "6 Find class | 7 Find level | 8 Ability | 9 Save | 10 Load | 0 Exit\n";
        const int choice = readInt("Choice:",0,10);
        if (choice == 0) return;
        try {
            switch (choice) {
            case 1: {
                const auto type = readType();
                const auto name = readName();
                const int level = readInt("Level (1..100):",1,100);
                const int health = readInt("Health (0..10000):",0,10000);
                const int strength = readInt("Strength (1..10000):",1,10000);
                roster.add(makeCharacter(type,name,level,health,strength));
                std::cout << "Added\n"; break;
            }
            case 2: roster.show(std::cout); break;
            case 3: {
                const int index = readInt("Index (0-based):",0,9999);
                roster.remove(index); std::cout << "Deleted\n"; break;
            }
            case 4: {
                const auto key = static_cast<SortKey>(readInt("Sort: 1 level, 2 health, 3 strength:",1,3));
                roster.sort(key); roster.show(std::cout); break;
            }
            case 5: showMatches(roster.findByName(readName())); break;
            case 6: showMatches(roster.findByType(readType())); break;
            case 7: {
                const int lo = readInt("Minimum level:",1,100);
                const int hi = readInt("Maximum level:",lo,100);
                showMatches(roster.findByLevel(lo,hi)); break;
            }
            case 8: {
                const int index = readInt("Index (0-based):",0,9999);
                std::cout << roster.at(index).ability() << '\n'; break;
            }
            case 9: {
                // При ошибке записи предлагаем другое имя, сохраняя коллекцию.
                while (true) {
                    const auto path = readLine("Save filename (empty cancels):");
                    if (path.empty()) break;
                    try { roster.save(path); std::cout << "Saved\n"; break; }
                    catch (const std::runtime_error& e) {
                        std::cout << "Error: " << e.what() << "; enter another filename\n";
                    }
                }
                break;
            }
            case 10: roster.load(readLine("Load filename:")); std::cout << "Loaded\n"; break;
            }
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << '\n';
            if (!std::cin) throw;
        }
    }
}
int main(int argc, char* argv[]) {
    try {
        if (argc == 1) menu();
        else if (argc == 2 && std::string(argv[1]) == "--demo") demo();
        else throw std::invalid_argument("Usage: lab17 [--demo]");
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
```

### tests.cpp

```cpp
#include "characters.hpp"
#include <filesystem>
#include <iostream>
#include <type_traits>

using namespace lab17;
void require(bool ok) { if (!ok) throw std::runtime_error("Test failed"); }
template<class E, class F> void rejects(F action) {
    try { action(); } catch (const E&) { return; }
    throw std::runtime_error("Expected exception was not thrown");
}
std::string snapshot(const Roster& r) {
    std::ostringstream out;
    if (r.size()) r.show(out);
    return out.str();
}

int main(int argc, char* argv[]) {
    if (argc != 2) throw std::invalid_argument("Pass a temporary directory");
    const auto dir = std::filesystem::u8path(argv[1]);
    std::filesystem::create_directories(dir);
    static_assert(std::is_abstract_v<Character>);
    static_assert(std::has_virtual_destructor_v<Character>);
    Roster roster;
    rejects<std::logic_error>([&] { roster.at(0); });
    rejects<std::logic_error>([&] { roster.show(std::cout); });
    rejects<std::logic_error>([&] { roster.sort(SortKey::Level); });
    rejects<std::logic_error>([&] { roster.findByName("A"); });
    rejects<std::out_of_range>([&] { roster.remove(0); });
    rejects<std::invalid_argument>([&] { roster.add(nullptr); });
    rejects<std::invalid_argument>([] { makeCharacter("Unknown","A",1,0,1); });
    rejects<std::invalid_argument>([] { Warrior(" ",1,0,1); });
    rejects<std::invalid_argument>([] { Warrior("A\nB",1,0,1); });
    rejects<std::invalid_argument>([] { Warrior(std::string(121,'A'),1,0,1); });
    rejects<std::out_of_range>([] { Mage("A",0,10,10); });
    rejects<std::out_of_range>([] { Mage("A",101,10,10); });
    rejects<std::out_of_range>([] { Archer("A",1,-1,10); });
    rejects<std::out_of_range>([] { Archer("A",1,10001,10); });
    rejects<std::out_of_range>([] { Warrior("A",1,0,0); });
    rejects<std::out_of_range>([] { Warrior("A",1,0,10001); });
    roster.add(makeCharacter("Warrior","Aragorn",10,150,40));
    roster.add(makeCharacter("Mage","Gandalf",20,80,70));
    roster.add(makeCharacter("Archer","Legolas",15,100,50));
    require(roster.at(0).ability() == "Aragorn: sword slash");
    require(roster.at(1).ability() == "Gandalf: cast spell");
    require(roster.at(2).ability() == "Legolas: bow shot");
    rejects<std::out_of_range>([&] { roster.at(-1); });
    rejects<std::out_of_range>([&] { roster.at(3); });
    rejects<std::out_of_range>([&] { roster.remove(3); });
    require(roster.findByName("Gandalf").size() == 1);
    require(roster.findByName("absent").empty());
    require(roster.findByType("Mage").front()->getName() == "Gandalf");
    require(roster.findByLevel(10,15).size() == 2);
    require(roster.findByLevel(20,20).size() == 1);
    require(roster.findByLevel(21,100).empty());
    rejects<std::invalid_argument>([&] { roster.findByType("Unknown"); });
    rejects<std::invalid_argument>([&] { roster.findByLevel(20,10); });
    rejects<std::out_of_range>([&] { roster.findByLevel(0,10); });
    rejects<std::invalid_argument>([&] { roster.sort(static_cast<SortKey>(0)); });
    roster.sort(SortKey::Level);
    require(roster.at(0).getName() == "Aragorn" && roster.at(2).getName() == "Gandalf");
    roster.sort(SortKey::Health);
    require(roster.at(0).getName() == "Gandalf" && roster.at(2).getName() == "Aragorn");
    roster.sort(SortKey::Strength);
    require(roster.at(0).getName() == "Aragorn" && roster.at(2).getName() == "Gandalf");
    roster.add(makeCharacter("Mage","Second",20,80,70));
    roster.sort(SortKey::Strength);
    require(roster.at(2).getName() == "Gandalf" && roster.at(3).getName() == "Second");
    std::cout << "PASS: validation, empty collection, indices, virtual abilities\n"
              << "PASS: all searches, range boundaries, all sorts, stable ties\n";

    // В сериализации проверяем пробелы, кавычки, обратный слеш и UTF-8.
    roster.add(makeCharacter("Archer",u8"Эльф \"A\" \\ B",100,0,10000));
    const auto file = (dir/"roundtrip.txt").u8string();
    roster.save(file);
    Roster loaded; loaded.load(file);
    require(snapshot(roster) == snapshot(loaded));
    for (int i = 0; i < static_cast<int>(roster.size()); ++i)
        require(roster.at(i).ability() == loaded.at(i).ability());
    const auto before = snapshot(loaded);
    const std::vector<std::string> bad = {
        "", "BAD\n0\n", "ROSTER 2\n0\n", "ROSTER 1\n-1\n", "ROSTER 1\n10001\n",
        "ROSTER 1\n1x\n", "ROSTER 1\n1\n", "ROSTER 1\n1\nUnknown \"A\" 1 1 1\n",
        "ROSTER 1\n1\nMage A 1 1 1\n", "ROSTER 1\n1\nMage \"A 1 1 1\n",
        "ROSTER 1\n1\nMage \"\" 1 1 1\n", "ROSTER 1\n1\nMage \"A\" 0 1 1\n",
        "ROSTER 1\n1\nMage \"A\" 1 -1 1\n", "ROSTER 1\n1\nMage \"A\" 1 1 0\n",
        "ROSTER 1\n1\nMage \"A\" 1 1 1 extra\n", "ROSTER 1\n0\nextra\n",
        "ROSTER 1\n1\nMage \"A\" 999999999999999999999 1 1\n"
    };
    const auto broken = (dir/"broken.txt").u8string();
    for (const auto& data : bad) {
        { std::ofstream out(std::filesystem::u8path(broken)); out << data; }
        rejects<std::runtime_error>([&] { loaded.load(broken); });
        require(snapshot(loaded) == before);
    }
    rejects<std::runtime_error>([&] { loaded.load((dir/"missing"/"data.txt").u8string()); });
    rejects<std::runtime_error>([&] { loaded.save((dir/"missing"/"data.txt").u8string()); });
    require(snapshot(loaded) == before);
    Roster empty; empty.save(file); loaded.load(file); require(loaded.size() == 0);
    roster.remove(0); require(roster.size() == 4 && roster.at(0).getName() == "Legolas");
    std::cout << "PASS: text roundtrip preserves values, order, dynamic types and abilities\n"
              << "PASS: 17 damaged files, missing file, write error; original data retained\n"
              << "PASS: empty roundtrip and deletion\nAll tests passed\n";
}
```

### test_cli.py

```python
"""Запуск: python test_cli.py путь_к_lab17.exe временная_папка."""
from pathlib import Path
import subprocess
import sys
import tempfile

exe = str(Path(sys.argv[1]).resolve())
def run(data):
    p = subprocess.run([exe], input=data, text=True, encoding='utf-8',
                       capture_output=True, timeout=10)
    return p.returncode, p.stdout+p.stderr

with tempfile.TemporaryDirectory(dir=sys.argv[2]) as folder:
    file = str(Path(folder)/'characters.txt')
    add = ('1\n1\nAragorn\n10\n150\n40\n'
           '1\n2\nGandalf\n20\n80\n70\n'
           '1\n3\nLegolas\n15\n100\n50\n')
    data = (add+'2\n4\n1\n4\n2\n4\n3\n5\nGandalf\n6\n3\n7\n10\n15\n'
            '8\n0\n9\n'+file+'\n3\n0\n10\n'+file+'\n2\n0\n')
    code, out = run(data)
    assert code == 0 and out.count('Added') == 3, out
    assert 'Found: 2' in out and out.count('Found: 1') == 2, out
    assert all(s in out for s in ['Aragorn: sword slash', 'Saved', 'Loaded', 'Deleted']), out
    # После загрузки снова доступны все три объекта с исходными полями.
    assert '0: Warrior "Aragorn" level=10 health=150 strength=40' in out.split('Loaded')[-1]
    assert Path(file).read_text().startswith('ROSTER 1\n3\n')
    print('PASS: menu add/show/all sorts/all searches/ability/delete/save/load')
    code, out = run('oops\n99\n2\n3\n0\n8\n0\n0\n')
    assert code == 0 and all(s in out for s in
        ['Expected one integer', 'Value outside', 'Collection is empty', 'index does not exist']), out
    print('PASS: invalid menu input, range, empty collection, missing index')
    code, out = run('1\n1\n\nHero\n0\n10\nx\n-1\n100\n0\n20\n2\n0\n')
    assert code == 0 and 'Added' in out and 'health=100 strength=20' in out, out
    print('PASS: repeated field prompts after invalid values')
    invalid = str(Path(folder)/'missing'/'data.txt')
    code, out = run(add+'10\n'+invalid+'\n9\n'+invalid+'\n'+file+'\n2\n0\n')
    assert code == 0 and all(s in out for s in
        ['Cannot open file for reading', 'Cannot open file for writing',
         'enter another filename', 'Saved', 'Aragorn']), out
    print('PASS: file errors and retry with another save filename')
    Path(file).write_text('ROSTER 1\n1\nMage "bad" -1 0 1\n')
    code, out = run(add+'10\n'+file+'\n2\n0\n')
    assert code == 0 and 'Invalid file data' in out and 'Aragorn' in out.split('Invalid file data')[-1]
    print('PASS: damaged file retains current collection')
for data in ('', '1\n', '9\n'):
    code, out = run(data)
    assert code == 1 and 'Unexpected EOF' in out, out
assert subprocess.run([exe, '--unknown'], capture_output=True, timeout=10).returncode == 1
print('PASS: EOF and invalid arguments\nAll CLI tests passed')
```

## 5 Результаты работы

| Персонаж | Класс | Уровень | Здоровье | Сила | Способность |
| --- | --- | --- | --- | --- | --- |
| Aragorn | Warrior | 10 | 150 | 40 | sword slash |
| Gandalf | Mage | 20 | 80 | 70 | cast spell |
| Legolas | Archer | 15 | 100 | 50 | bow shot |

| Критерий | Полученный порядок |
| --- | --- |
| Уровень | Aragorn, Legolas, Gandalf |
| Здоровье | Gandalf, Legolas, Aragorn |
| Сила | Aragorn, Legolas, Gandalf |

![Способности и три сортировки](screenshots/sorts.png)

| Поиск | Результат |
| --- | --- |
| Имя Gandalf | Mage Gandalf |
| Класс Archer | Archer Legolas |
| Уровень 10–15 | Aragorn, Legolas |

![Поиск по трём критериям](screenshots/search.png)

Сеанс меню сохраняет двух персонажей, удаляет первого, затем загружает файл. После загрузки снова доступны оба персонажа с прежними типами и значениями.

![Сохранение, удаление, загрузка и показ восстановленных объектов](screenshots/persistence.png)

Проверки охватывают все классы, границы полей, виртуальные способности, три сортировки и их стабильность, три поиска, удаление, пустую коллекцию, сохранение и загрузку, UTF-8, кавычки и обратные слеши. Проверены 17 вариантов повреждённых файлов, отсутствие файла, недоступная папка для записи и сохранность текущей коллекции после ошибки загрузки. Проверки меню охватывают повтор ввода, файловые ошибки, повтор имени файла и EOF. Все проверки прошли.

![Результаты автоматических проверок](screenshots/tests.png)

## 6 Исключения, сложность и запуск

| Ситуация | Исключение | Обработка |
| --- | --- | --- |
| Файл загрузки отсутствует или недоступен | runtime_error | Сообщение, возврат к меню, текущая коллекция сохранена |
| Ошибка открытия или записи файла | runtime_error | Предложение другого имени файла; можно отменить |
| Повреждённый формат или неизвестный тип в файле | runtime_error | Файл отклоняется целиком |
| Нечисловой ввод, лишние символы, переполнение int | invalid_argument | Повтор текущего запроса |
| Число вне допустимого диапазона | out_of_range | Повтор текущего запроса |
| Удаление несуществующего индекса | out_of_range | Сообщение и возврат к меню |
| Доступ, показ, поиск или сортировка пустой коллекции | logic_error | Сообщение и возврат к меню |
| Пустое имя, неизвестный класс, nullptr | invalid_argument | Повтор имени либо сообщение вызывающему коду |
| Неожиданный EOF во время ввода | runtime_error | Завершение с кодом 1 без зацикливания |

![Ошибки ввода, пустой коллекции и загрузки файла](screenshots/errors.png)

Проверка данных предшествует добавлению объекта. В `load` записи создаются во временном `Roster`; `swap` выполняется только после проверки всего файла. Это обеспечивает строгую гарантию сохранения коллекции при ошибке загрузки. Файлы и объекты управляются RAII. В обработчиках исключения принимаются по константной ссылке, деструкторы не выбрасывают исключений.

Для N персонажей добавление в vector амортизированно O(1), доступ по индексу O(1), удаление и поиск O(N). `stable_sort` требует O(N log N) сравнений при наличии дополнительной памяти O(N); без неё допускается O(N log² N). Сохранение и загрузка линейны по общему размеру текста; загрузка дополнительно хранит новую коллекцию до замены. Поиск имени также учитывает длину сравниваемых строк.

Сборка из папки `lab17`:

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp -o lab17.exe
g++ -std=c++17 -O2 -Wall -Wextra -pedantic tests.cpp -o tests.exe
./lab17.exe
./lab17.exe --demo
mkdir ../tmp/lab17-check
./tests.exe ../tmp/lab17-check
python test_cli.py ./lab17.exe ../tmp/lab17-check
```

## 7 Ответы на контрольные вопросы

1. **Что такое сериализация и зачем она нужна?**

   Преобразование состояния объектов в сохраняемое представление. Позволяет восстановить данные после завершения программы или передать их другой системе.

2. **Какие способы сериализации есть в C++?**

   Текстовые форматы, бинарные форматы и библиотеки сериализации. Стандартные потоки дают средства записи, но формат объектов проектирует программа или библиотека.

3. **Преимущества и недостатки текстовой сериализации?**

   Текст удобно просматривать и переносить между платформами; нужны правила экранирования, проверки и версии формата. Обычно он занимает больше места и медленнее разбирается, чем бинарный формат.

4. **Преимущества и недостатки бинарной сериализации?**

   Компактность и скорость при согласованной схеме; сложнее просмотр, важны порядок байтов, размеры типов и совместимость версий. Побайтовая запись std::string или полиморфного объекта недопустима.

5. **Что такое исключение?**

   Сообщение об ошибке, которое прерывает текущую операцию и передаёт управление обработчику, позволяя отделить нормальную логику от восстановления.

6. **Для чего нужны try, catch и throw?**

   `try` ограничивает контролируемый блок, `throw` создаёт или повторно передаёт исключение, `catch` обрабатывает исключение подходящего типа.

7. **Чем catch(const std::exception& e) отличается от catch(...)?**

   Первый обрабатывает наследников std::exception и предоставляет what(). Второй принимает любое исключение, но не даёт типизированного доступа к его данным.

8. **Какие стандартные исключения известны?**

   `invalid_argument`, `out_of_range`, `logic_error`, `runtime_error`, `domain_error`, `bad_alloc`, `bad_cast`, `ios_base::failure`.

9. **Как создать своё исключение?**

   Унаследовать класс от std::runtime_error или другого подходящего стандартного исключения и передавать описание в конструктор базы. В этой работе достаточны стандартные типы.

10. **Почему деструкторы не должны выбрасывать исключения?**

   Второе исключение во время раскрутки стека приводит к std::terminate. Освобождение ресурсов должно завершаться без передачи исключения из деструктора.

11. **Как обрабатывать неверный ввод?**

   Читать строку целиком, проверять преобразование, лишние символы и диапазон. При invalid_argument или out_of_range сообщать причину и повторять текущий запрос.

12. **Как обрабатывать файловые ошибки?**

   Проверять открытие, результаты чтения, записи и закрытия; выбрасывать runtime_error. При загрузке предварительно проверять данные во временной коллекции, при ошибке записи запрашивать другое имя.

13. **Что такое RAII и как оно связано с исключениями?**

   Ресурс принадлежит объекту, который освобождает его в деструкторе. При исключении раскрутка стека автоматически вызывает деструкторы unique_ptr и файловых потоков.

14. **Как обрабатывать std::bad_alloc?**

   Перехватить на границе операции или приложения, сообщить о нехватке памяти, освободить необязательные ресурсы либо завершиться. Нельзя продолжать операцию с частично подготовленными данными; bad_alloc также попадает в общий catch std::exception.

15. **Где в проекте применены исключения?**

   В проверке полей и диапазонов, доступе к коллекции, удалении, выборе типов, чтении меню, сохранении, загрузке и разборе повреждённых файлов.

## 8 Выводы

Разработана консольная система игровых персонажей с полиморфными действиями, сортировкой и поиском по заданным критериям. Текстовая сериализация сохраняет данные и динамические типы объектов. Обработка исключений обеспечивает повтор ввода, продолжение работы после файловых ошибок и сохранность коллекции при некорректной загрузке.

## 9 Ссылка на Git-репозиторий

[Лабораторная работа №17 на GitHub](https://github.com/bis1mus192/algorithms-and-data-structures/tree/main/lab17)
