#ifndef STUDENT_H
#define STUDENT_H

#include <string>
#include <iostream>

/**
 * Represents a single student record with ID, name, marks, and department.
 */
class Student {
private:
    int id;
    std::string name;
    double marks;
    std::string department;

public:
    Student();
    Student(int id, const std::string& name, double marks, const std::string& department);

    // Getters
    int getId() const;
    const std::string& getName() const;
    double getMarks() const;
    const std::string& getDepartment() const;

    // Setters (ID is typically not changed after creation)
    void setName(const std::string& name);
    void setMarks(double marks);
    void setDepartment(const std::string& department);

    // Display a single row (used by StudentManager table)
    void displayRow(int serialNo) const;

    // Input helper for add/update operations
    static Student inputFromUser(bool includeId = true);
};

#endif // STUDENT_H
