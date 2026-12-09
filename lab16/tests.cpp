#include "device.hpp"
#include <iostream>
#include <limits>
#include <memory>
#include <sstream>
#include <type_traits>

void require(bool ok) { if (!ok) throw std::runtime_error("Test failed"); }
template<class F> void rejects(F action) {
    try { action(); } catch (const std::invalid_argument&) { return; }
    throw std::runtime_error("Expected invalid_argument");
}

int main() {
    using namespace lab16;
    static_assert(std::is_abstract_v<Device>);
    static_assert(std::has_virtual_destructor_v<Device>);
    Laptop laptop("Lenovo", "ThinkPad", 85000);
    Smartphone phone("Samsung", "Galaxy", 50000);
    Tablet tablet("Apple", "iPad", 65000);
    laptop.installOS("Linux"); phone.makeCall("+79001234567"); tablet.stylusWrite("Hello");
    std::ostringstream out;
    // Проверяем позднее связывание через общий базовый интерфейс.
    const Device* devices[] = {&laptop, &phone, &tablet};
    for (const Device* p : devices) p->printInfo(out);
    require(out.str().find("Laptop: Lenovo ThinkPad") != std::string::npos);
    require(out.str().find("OS: Linux") != std::string::npos);
    require(out.str().find("Last call: +79001234567") != std::string::npos);
    require(out.str().find("Stylus note: Hello") != std::string::npos);
    rejects([] { Laptop("", "X", 1); });
    rejects([] { Tablet("X", " ", 1); });
    rejects([] { Smartphone("X", "Y", -1); });
    rejects([] { Laptop("X", "Y", std::numeric_limits<double>::infinity()); });
    rejects([] { Laptop("X", "Y", std::numeric_limits<double>::quiet_NaN()); });
    rejects([&] { laptop.installOS(""); });
    rejects([&] { tablet.stylusWrite(" "); });
    for (const auto* number : {"", "+", "12", "abc", "123x", "1234567890123456"})
        rejects([&] { phone.makeCall(number); });
    phone.makeCall("123");
    Laptop freeDevice("A", "B", 0);
    // Деструктор наследника должен вызываться при удалении через Device.
    bool destroyed = false;
    struct Probe : Device {
        bool& flag;
        explicit Probe(bool& f) : Device("A", "B", 0), flag(f) {}
        ~Probe() override { flag = true; }
        const char* getType() const override { return "Probe"; }
        void printDetails(std::ostream&) const override {}
    };
    { std::unique_ptr<Device> p = std::make_unique<Probe>(destroyed); }
    require(destroyed);
    std::cout << "PASS: abstract base and virtual destructor\n"
              << "PASS: polymorphic output and all three specific methods\n"
              << "PASS: invalid price, text, phone; zero price\n"
              << "PASS: destruction through base pointer\nAll tests passed\n";
}
