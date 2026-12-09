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
