#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

// Сотрудники существуют независимо от отдела.
class Employee {
    std::string name, position;
    double salary;
    static int count;
public:
    Employee(const std::string& n, const std::string& p, double s)
        : name(n), position(p), salary(s) {
        if (n.empty() || p.empty() || !std::isfinite(s) || s < 0)
            throw std::invalid_argument("Некорректные данные сотрудника");
        ++count;
        std::cout << "Создан сотрудник: " << name << '\n';
    }
    // Копирование запрещено, чтобы не нарушить учёт живых объектов.
    Employee(const Employee&) = delete;
    Employee& operator=(const Employee&) = delete;
    ~Employee() {
        --count;
        std::cout << "Удалён сотрудник: " << name << '\n';
    }
    static int getCount() { return count; }
    void print() const {
        std::cout << name << " | " << position << " | "
                  << std::fixed << std::setprecision(2) << salary << " руб.\n";
    }
};
int Employee::count = 0;

class Department {
    std::string name;
    std::vector<Employee*> employees; // Невладеющие указатели: агрегация.
public:
    explicit Department(const std::string& n) : name(n) {
        std::cout << "Создан отдел: " << name << '\n';
    }
    ~Department() {
        // delete не вызывается: отдел не владеет сотрудниками.
        std::cout << "Удалён отдел: " << name << '\n';
    }
    bool addEmployee(Employee* employee) {
        if (employee == nullptr) {
            std::cout << "Отказ: nullptr\n";
            return false;
        }
        if (std::find(employees.begin(), employees.end(), employee)
            != employees.end()) {
            std::cout << "Отказ: сотрудник уже добавлен\n";
            return false;
        }
        employees.push_back(employee);
        return true;
    }
    void print() const {
        std::cout << "Отдел " << name << ", сотрудников: "
                  << employees.size() << '\n';
        for (const Employee* employee : employees) employee->print();
    }
};

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::cout << "До создания: " << Employee::getCount() << '\n';
    {
        Employee first("Иванов Иван", "Программист", 70000);
        Employee second("Петрова Анна", "Аналитик", 65000);
        std::cout << "После создания: " << Employee::getCount() << '\n';
        {
            Department department("Разработка");
            department.print(); // Проверка пустого отдела.
            department.addEmployee(&first);
            department.addEmployee(&second);
            department.addEmployee(nullptr);
            department.addEmployee(&first);
            department.print();
        }
        std::cout << "После удаления отдела: " << Employee::getCount() << '\n';
        first.print();
        second.print(); // Объекты доступны после уничтожения отдела.
        try {
            Employee invalid("Ошибка", "Стажёр", -1);
        } catch (const std::invalid_argument& error) {
            std::cout << "Отказ: " << error.what() << '\n';
        }
        std::cout << "После ошибочного создания: " << Employee::getCount() << '\n';
    }
    std::cout << "После удаления сотрудников: " << Employee::getCount() << '\n';
}
