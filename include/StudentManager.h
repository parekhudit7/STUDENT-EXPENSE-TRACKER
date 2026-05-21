#ifndef STUDENT_MANAGER_H
#define STUDENT_MANAGER_H

#include "Student.h"
#include <vector>
#include <unordered_map>
#include <string>

/**
 * Manages a collection of students using vector + unordered_map.
 * Handles CRUD, sorting, and binary search on ID-sorted records.
 */
class StudentManager {
private:
    std::vector<Student> students;
    std::unordered_map<int, size_t> idIndex;  // ID -> index in vector for O(1) lookup
    bool sortedById;                          // Tracks if vector is sorted by ID (for binary search)

    // Rebuild ID index after vector mutations that change order/size
    void rebuildIndex();

    // Comparator helpers for STL sort (static for use with std::sort)
    static bool compareByMarks(const Student& a, const Student& b);
    static bool compareByName(const Student& a, const Student& b);
    static bool compareById(const Student& a, const Student& b);

public:
    StudentManager();

    bool addStudent(const Student& student);
    void displayAll() const;
    bool searchById(int id) const;
    void sortStudents(const std::string& criterion);
    bool updateStudent(int id);
    bool deleteStudent(int id);
    bool binarySearchById(int id) const;

    size_t getCount() const;
    void loadSampleData();
};

#endif // STUDENT_MANAGER_H
