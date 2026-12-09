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
