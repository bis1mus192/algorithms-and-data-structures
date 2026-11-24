#include <iostream>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif

// Дополнение по базовому уровню, вариант 8: квартира и окно.
class Window {
    double width, height;
    std::string material;
public:
    Window(double w, double h, const std::string& m)
        : width(w), height(h), material(m) {
        std::cout << "Создано окно\n";
    }
    ~Window() { std::cout << "Удалено окно\n"; }
    void print() const {
        std::cout << "Окно: " << width << " x " << height
                  << " м, материал: " << material << '\n';
    }
};
class Apartment {
    Window window; // Поле-объект: композиция, время жизни управляется квартирой.
public:
    Apartment() : window(1.2, 1.5, "ПВХ") {
        std::cout << "Создана квартира\n";
    }
    ~Apartment() { std::cout << "Удалена квартира\n"; }
    void print() const { window.print(); }
};
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    Apartment apartment;
    apartment.print();
}
