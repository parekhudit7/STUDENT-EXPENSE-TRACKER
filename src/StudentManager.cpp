#include "StudentManager.h"
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>

StudentManager::StudentManager() : sortedById(true) {}

void StudentManager::rebuildIndex() {
    idIndex.clear();
    for (size_t i = 0; i < students.size(); ++i) {
        idIndex[students[i].getId()] = i;
    }
}

bool StudentManager::compareByMarks(const Student& a, const Student& b) {
    return a.getMarks() > b.getMarks();  // Descending: highest marks first
}

bool StudentManager::compareByName(const Student& a, const Student& b) {
    return a.getName() < b.getName();    // Ascending alphabetical
}

bool StudentManager::compareById(const Student& a, const Student& b) {
    return a.getId() < b.getId();        // Ascending ID
}

bool StudentManager::addStudent(const Student& student) {
    if (idIndex.find(student.getId()) != idIndex.end()) {
        std::cout << "\n[Error] Student ID " << student.getId() << " already exists. Duplicate IDs are not allowed.\n";
        return false;
    }

    students.push_back(student);
    idIndex[student.getId()] = students.size() - 1;
    sortedById = false;  // New entry may break ID sort order
    std::cout << "\n[Success] Student added successfully.\n";
    return true;
}

void StudentManager::displayAll() const {
    if (students.empty()) {
        std::cout << "\nNo student records found. Add students or load sample data.\n";
        return;
    }

    std::cout << "\n";
    std::cout << std::string(72, '-') << "\n";
    std::cout << std::left
              << std::setw(6)  << "S.No"
              << std::setw(8)  << "ID"
              << std::setw(22) << "Name"
              << std::setw(10) << "Marks"
              << std::setw(18) << "Department"
              << "\n";
    std::cout << std::string(72, '-') << "\n";

    for (size_t i = 0; i < students.size(); ++i) {
        students[i].displayRow(static_cast<int>(i + 1));
    }

    std::cout << std::string(72, '-') << "\n";
    std::cout << "Total Records: " << students.size() << "\n";
}

bool StudentManager::searchById(int id) const {
    auto it = idIndex.find(id);
    if (it == idIndex.end()) {
        std::cout << "\n[Not Found] No student with ID " << id << ".\n";
        return false;
    }

    const Student& found = students[it->second];
    std::cout << "\n--- Student Found ---\n";
    std::cout << "ID         : " << found.getId() << "\n";
    std::cout << "Name       : " << found.getName() << "\n";
    std::cout << "Marks      : " << std::fixed << std::setprecision(2) << found.getMarks() << "\n";
    std::cout << "Department : " << found.getDepartment() << "\n";
    return true;
}

void StudentManager::sortStudents(const std::string& criterion) {
    if (students.size() < 2) {
        std::cout << "\nNeed at least 2 records to sort.\n";
        return;
    }

    if (criterion == "marks" || criterion == "Marks" || criterion == "1") {
        std::sort(students.begin(), students.end(), compareByMarks);
        sortedById = false;
        std::cout << "\n[Success] Students sorted by Marks (highest first).\n";
    } else if (criterion == "name" || criterion == "Name" || criterion == "2") {
        std::sort(students.begin(), students.end(), compareByName);
        sortedById = false;
        std::cout << "\n[Success] Students sorted by Name (A-Z).\n";
    } else if (criterion == "id" || criterion == "ID" || criterion == "3") {
        std::sort(students.begin(), students.end(), compareById);
        sortedById = true;
        rebuildIndex();  // Indices changed after reorder
        std::cout << "\n[Success] Students sorted by ID (ascending). Ready for binary search.\n";
    } else {
        std::cout << "\n[Error] Invalid sort option.\n";
    }
}

bool StudentManager::updateStudent(int id) {
    auto it = idIndex.find(id);
    if (it == idIndex.end()) {
        std::cout << "\n[Not Found] Cannot update — no student with ID " << id << ".\n";
        return false;
    }

    Student& s = students[it->second];
    std::cout << "\n--- Updating Student ID " << id << " ---\n";
    std::cout << "(Press Enter to keep current value)\n";

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Current Name: " << s.getName() << "\nNew Name: ";
    std::string newName;
    std::getline(std::cin, newName);
    if (!newName.empty()) {
        s.setName(newName);
    }

    std::cout << "Current Marks: " << s.getMarks() << "\nNew Marks: ";
    std::string marksInput;
    std::getline(std::cin, marksInput);
    if (!marksInput.empty()) {
        s.setMarks(std::stod(marksInput));
    }

    std::cout << "Current Department: " << s.getDepartment() << "\nNew Department: ";
    std::string newDept;
    std::getline(std::cin, newDept);
    if (!newDept.empty()) {
        s.setDepartment(newDept);
    }

    std::cout << "\n[Success] Student record updated.\n";
    return true;
}

bool StudentManager::deleteStudent(int id) {
    auto it = idIndex.find(id);
    if (it == idIndex.end()) {
        std::cout << "\n[Not Found] Cannot delete — no student with ID " << id << ".\n";
        return false;
    }

    size_t index = it->second;
    students.erase(students.begin() + static_cast<std::ptrdiff_t>(index));
    rebuildIndex();
    sortedById = false;

    std::cout << "\n[Success] Student with ID " << id << " deleted.\n";
    return true;
}

bool StudentManager::binarySearchById(int id) const {
    if (students.empty()) {
        std::cout << "\nNo records available for binary search.\n";
        return false;
    }

    if (!sortedById) {
        std::cout << "\n[Warning] Records are not sorted by ID. Sort by ID first (Menu option 4 -> 3).\n";
        return false;
    }

    // Binary search on ID-sorted vector using lower_bound (O(log n))
    auto it = std::lower_bound(
        students.begin(), students.end(), id,
        [](const Student& s, int searchId) { return s.getId() < searchId; });

    if (it == students.end() || it->getId() != id) {
        std::cout << "\n[Binary Search] Student ID " << id << " not found.\n";
        return false;
    }

    size_t foundIndex = static_cast<size_t>(it - students.begin());
    const Student& found = students[foundIndex];
    std::cout << "\n[Binary Search] Student found at index " << foundIndex << ":\n";
    std::cout << "ID         : " << found.getId() << "\n";
    std::cout << "Name       : " << found.getName() << "\n";
    std::cout << "Marks      : " << std::fixed << std::setprecision(2) << found.getMarks() << "\n";
    std::cout << "Department : " << found.getDepartment() << "\n";
    return true;
}

size_t StudentManager::getCount() const {
    return students.size();
}

void StudentManager::loadSampleData() {
    if (!students.empty()) {
        std::cout << "\nRecords already exist. Clear not implemented — sample data skipped.\n";
        return;
    }

    students = {
        Student(101, "Alice Johnson", 88.5, "Computer Science"),
        Student(102, "Bob Smith", 76.0, "Electronics"),
        Student(103, "Carol Davis", 92.3, "Mechanical"),
        Student(104, "David Wilson", 65.8, "Civil"),
        Student(105, "Eva Martinez", 81.2, "Computer Science")
    };

    rebuildIndex();
    sortedById = false;

    std::cout << "\n[Success] Loaded " << students.size() << " sample student records.\n";
}
