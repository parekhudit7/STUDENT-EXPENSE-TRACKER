#include "StudentManager.h"
#include <iostream>
#include <limits>
#include <string>

namespace {

void printBanner() {
    std::cout << "\n";
    std::cout << "============================================================\n";
    std::cout << "          STUDENT RECORD MANAGER (C++ / STL)               \n";
    std::cout << "============================================================\n";
}

void printMenu() {
    std::cout << "\n+---------------------------+\n";
    std::cout << "|         MAIN MENU         |\n";
    std::cout << "+---------------------------+\n";
    std::cout << "|  1. Add Student           |\n";
    std::cout << "|  2. Display All Students  |\n";
    std::cout << "|  3. Search by ID          |\n";
    std::cout << "|  4. Sort Students         |\n";
    std::cout << "|  5. Update Student        |\n";
    std::cout << "|  6. Delete Student        |\n";
    std::cout << "|  7. Binary Search (ID)    |\n";
    std::cout << "|  8. Load Sample Data      |\n";
    std::cout << "|  0. Exit                  |\n";
    std::cout << "+---------------------------+\n";
    std::cout << "Enter choice: ";
}

void clearInputError() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int readInt(const std::string& prompt) {
    int value = 0;
    std::cout << prompt;
    while (!(std::cin >> value)) {
        std::cout << "[Invalid input] Enter a number: ";
        clearInputError();
    }
    return value;
}

void handleSort(StudentManager& manager) {
    std::cout << "\nSort by:\n";
    std::cout << "  1. Marks (descending)\n";
    std::cout << "  2. Name (A-Z)\n";
    std::cout << "  3. ID (ascending — required for binary search)\n";
    int choice = readInt("Enter option (1-3): ");

    switch (choice) {
        case 1: manager.sortStudents("marks"); break;
        case 2: manager.sortStudents("name"); break;
        case 3: manager.sortStudents("id"); break;
        default:
            std::cout << "\n[Error] Invalid sort option.\n";
    }
}

} // namespace

int main() {
    StudentManager manager;
    int choice = -1;

    printBanner();
    std::cout << "Tip: Load sample data (option 8) to explore features quickly.\n";

    while (choice != 0) {
        printMenu();

        if (!(std::cin >> choice)) {
            clearInputError();
            std::cout << "\n[Error] Please enter a valid menu number.\n";
            continue;
        }

        switch (choice) {
            case 1: {
                std::cout << "\n--- Add New Student ---\n";
                Student newStudent = Student::inputFromUser(true);
                manager.addStudent(newStudent);
                break;
            }
            case 2:
                manager.displayAll();
                break;
            case 3: {
                int id = readInt("\nEnter Student ID to search: ");
                manager.searchById(id);
                break;
            }
            case 4:
                handleSort(manager);
                break;
            case 5: {
                int id = readInt("\nEnter Student ID to update: ");
                manager.updateStudent(id);
                break;
            }
            case 6: {
                int id = readInt("\nEnter Student ID to delete: ");
                manager.deleteStudent(id);
                break;
            }
            case 7: {
                int id = readInt("\nEnter Student ID for binary search: ");
                manager.binarySearchById(id);
                break;
            }
            case 8:
                manager.loadSampleData();
                break;
            case 0:
                std::cout << "\nThank you for using Student Record Manager. Goodbye!\n\n";
                break;
            default:
                std::cout << "\n[Error] Invalid choice. Please select 0-8.\n";
        }
    }

    return 0;
}
