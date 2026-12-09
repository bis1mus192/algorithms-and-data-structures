#include "device.hpp"
#include <iomanip>
#include <iostream>
#include <memory>
#include <vector>

int main() {
    try {
        using namespace lab16;
        auto laptop = std::make_unique<Laptop>("Lenovo", "ThinkPad", 85000);
        auto phone = std::make_unique<Smartphone>("Samsung", "Galaxy", 50000);
        auto tablet = std::make_unique<Tablet>("Apple", "iPad", 65000);
        laptop->installOS("Linux");
        phone->makeCall("+79001234567");
        tablet->stylusWrite("Algorithms and data structures");

        // Одна коллекция владеет объектами разных производных типов.
        std::vector<std::unique_ptr<Device>> devices;
        devices.push_back(std::move(laptop));
        devices.push_back(std::move(phone));
        devices.push_back(std::move(tablet));
        std::cout << std::fixed << std::setprecision(2);
        for (const auto& device : devices) {
            device->printInfo(std::cout);
            std::cout << '\n';
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
}
