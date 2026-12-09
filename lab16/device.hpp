#pragma once
#include <cmath>
#include <ostream>
#include <stdexcept>
#include <string>
#include <utility>

namespace lab16 {
inline void checkText(const std::string& text) {
    if (text.empty() || text.find_first_not_of(" \t\r\n") == std::string::npos)
        throw std::invalid_argument("Text must not be empty");
}

class Device {
protected:
    std::string brand, model;
    double price;
public:
    Device(std::string b, std::string m, double p)
        : brand(std::move(b)), model(std::move(m)), price(p) {
        checkText(brand); checkText(model);
        if (!std::isfinite(price) || price < 0)
            throw std::invalid_argument("Price must be finite and nonnegative");
    }
    // Удаление наследника через указатель Device должно вызвать его деструктор.
    virtual ~Device() = default;
    virtual const char* getType() const = 0;
    virtual void printDetails(std::ostream& out) const = 0;
    void printInfo(std::ostream& out) const {
        out << getType() << ": " << brand << ' ' << model << ", price=" << price << '\n';
        // Конкретная реализация выбирается во время выполнения.
        printDetails(out);
    }
};

class Laptop final : public Device {
    std::string os = "not installed";
public:
    using Device::Device;
    const char* getType() const override { return "Laptop"; }
    void installOS(const std::string& name) { checkText(name); os = name; }
    void printDetails(std::ostream& out) const override { out << "OS: " << os << '\n'; }
};

class Smartphone final : public Device {
    std::string lastCall = "none";
public:
    using Device::Device;
    const char* getType() const override { return "Smartphone"; }
    void makeCall(const std::string& number) {
        // Разрешаем необязательный '+' и от 3 до 15 цифр номера.
        const std::size_t start = !number.empty() && number[0] == '+' ? 1 : 0;
        if (number.size() < start+3 || number.size() > start+15 ||
            number.find_first_not_of("0123456789", start) != std::string::npos)
            throw std::invalid_argument("Invalid phone number");
        lastCall = number;
    }
    void printDetails(std::ostream& out) const override { out << "Last call: " << lastCall << '\n'; }
};

class Tablet final : public Device {
    std::string note = "empty";
public:
    using Device::Device;
    const char* getType() const override { return "Tablet"; }
    void stylusWrite(const std::string& text) { checkText(text); note = text; }
    void printDetails(std::ostream& out) const override { out << "Stylus note: " << note << '\n'; }
};
} // namespace lab16
