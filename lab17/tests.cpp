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
