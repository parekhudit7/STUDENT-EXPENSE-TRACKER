#include "Student.h"
#include <iomanip>
#include <limits>

Student::Student() : id(0), name(""), marks(0.0), department("") {}

Student::Student(int id, const std::string& name, double marks, const std::string& department)
    : id(id), name(name), marks(marks), department(department) {}

int Student::getId() const { return id; }
const std::string& Student::getName() const { return name; }
double Student::getMarks() const { return marks; }
const std::string& Student::getDepartment() const { return department; }

void Student::setName(const std::string& newName) { name = newName; }
void Student::setMarks(double newMarks) { marks = newMarks; }
void Student::setDepartment(const std::string& newDept) { department = newDept; }

void Student::displayRow(int serialNo) const {
    std::cout << std::left
              << std::setw(6)  << serialNo
              << std::setw(8)  << id
              << std::setw(22) << name.substr(0, 20)
              << std::setw(10) << std::fixed << std::setprecision(2) << marks
              << std::setw(18) << department.substr(0, 16)
              << "\n";
}

Student Student::inputFromUser(bool includeId) {
    Student s;
    int inputId = 0;
    std::string inputName, inputDept;
    double inputMarks = 0.0;

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    if (includeId) {
        std::cout << "Enter Student ID: ";
        std::cin >> inputId;
    }

    std::cout << "Enter Name: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, inputName);

    std::cout << "Enter Marks: ";
    std::cin >> inputMarks;

    std::cout << "Enter Department: ";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(std::cin, inputDept);

    if (includeId) {
        return Student(inputId, inputName, inputMarks, inputDept);
    }
    return Student(0, inputName, inputMarks, inputDept);
}
