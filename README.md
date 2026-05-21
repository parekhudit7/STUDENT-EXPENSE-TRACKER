# Student Record Manager

![C++](https://img.shields.io/badge/C%2B%2B-17-blue)
![CMake](https://img.shields.io/badge/Build-CMake-green)
![License](https://img.shields.io/badge/License-MIT-yellow)
![STL](https://img.shields.io/badge/STL-Extensive-orange)
![OOP](https://img.shields.io/badge/Style-OOP-purple)

A console-based **Student Record Manager** built with **C++**, **Object-Oriented Programming**, and core **Data Structures & Algorithms**. Designed as a beginner-friendly portfolio project that demonstrates clean architecture, STL usage, and practical DSA concepts.

---

## Project Overview

This application lets you manage student records through a menu-driven CLI. Records are stored in memory using a `vector` for sequential storage and an `unordered_map` for fast ID lookups. Sorting uses STL `sort` with custom comparators, and binary search is applied on ID-sorted records.

No database or GUI — pure **C++ + STL + OOP + DSA**.

---

## Features

| # | Feature | Description |
|---|---------|-------------|
| 1 | **Add Student** | Add ID, Name, Marks, Department with duplicate ID validation |
| 2 | **Display Students** | Formatted table of all records |
| 3 | **Search by ID** | O(1) average lookup via `unordered_map` |
| 4 | **Sort Students** | Sort by Marks, Name, or ID using STL `sort` |
| 5 | **Update Student** | Modify fields by ID (keep current values on Enter) |
| 6 | **Delete Student** | Remove record by ID with graceful error handling |
| 7 | **Binary Search** | Search ID-sorted vector in O(log n) |
| 8 | **Sample Data** | Pre-loaded demo records for quick testing |

---

## DSA Concepts Used

| Concept | Implementation |
|---------|----------------|
| **Dynamic Array** | `std::vector<Student>` stores all records |
| **Hash Map** | `std::unordered_map<int, size_t>` maps ID → vector index |
| **Sorting** | `std::sort` with custom comparator functions |
| **Binary Search** | `std::lower_bound` on ID-sorted vector |
| **Encapsulation** | `Student` and `StudentManager` classes |

---

## Project Structure

```
StudentRecordManager/
│
├── include/
│   ├── Student.h           # Student class declaration
│   └── StudentManager.h    # Manager class declaration
│
├── src/
│   ├── main.cpp            # Menu-driven UI (no business logic)
│   ├── Student.cpp         # Student implementation
│   └── StudentManager.cpp  # CRUD, sort, search logic
│
├── CMakeLists.txt          # CMake build configuration
├── README.md
└── .gitignore
```

---

## How to Compile and Run

### Option 1: CMake (Recommended)

```bash
cd StudentRecordManager
mkdir build
cd build
cmake ..
cmake --build .
```

**Windows (Visual Studio generator):**
```powershell
cd StudentRecordManager
mkdir build
cd build
cmake ..
cmake --build . --config Release
.\Release\student_record_manager.exe
```

**Linux / macOS:**
```bash
./student_record_manager
```

### Option 2: g++ Direct Compile

```bash
cd StudentRecordManager
g++ -std=c++17 -Wall -Wextra -I include src/main.cpp src/Student.cpp src/StudentManager.cpp -o student_record_manager
```

**Run:**
```bash
./student_record_manager        # Linux/macOS
student_record_manager.exe      # Windows
```

---

## Sample Output

```
============================================================
          STUDENT RECORD MANAGER (C++ / STL)
============================================================
Tip: Load sample data (option 8) to explore features quickly.

+---------------------------+
|         MAIN MENU         |
+---------------------------+
|  1. Add Student           |
|  2. Display All Students  |
|  3. Search by ID          |
|  4. Sort Students         |
|  5. Update Student        |
|  6. Delete Student        |
|  7. Binary Search (ID)    |
|  8. Load Sample Data      |
|  0. Exit                  |
+---------------------------+
Enter choice: 8

[Success] Loaded 5 sample student records.

------------------------------------------------------------------------
S.No  ID      Name                  Marks     Department
------------------------------------------------------------------------
1     101     Alice Johnson         88.50     Computer Science
2     102     Bob Smith             76.00     Electronics
3     103     Carol Davis           92.30     Mechanical
4     104     David Wilson          65.80     Civil
5     105     Eva Martinez          81.20     Computer Science
------------------------------------------------------------------------
Total Records: 5
```

### Screenshots

> _Add screenshots here after running the project._
>
> Suggested captures:
> - Main menu
> - Display table after loading sample data
> - Sort by Marks result
> - Binary search success message

---

## Sample Test Data

Loaded via menu option **8**:

| ID  | Name           | Marks | Department        |
|-----|----------------|-------|-------------------|
| 101 | Alice Johnson  | 88.5  | Computer Science  |
| 102 | Bob Smith      | 76.0  | Electronics       |
| 103 | Carol Davis    | 92.3  | Mechanical        |
| 104 | David Wilson   | 65.8  | Civil             |
| 105 | Eva Martinez   | 81.2  | Computer Science  |

**Suggested test flow:**
1. Load sample data (8)
2. Display all (2)
3. Search ID 103 (3)
4. Sort by Marks (4 → 1), then display (2)
5. Sort by ID (4 → 3)
6. Binary search ID 104 (7)
7. Update ID 102 (5)
8. Delete ID 104 (6)

---

## Class Design

### `Student`
- Private fields: `id`, `name`, `marks`, `department`
- Getters/setters and formatted row display

### `StudentManager`
- `vector<Student>` — primary storage
- `unordered_map<int, size_t>` — fast ID lookup
- Separated from UI; `main.cpp` only handles menus and input

---

## Future Improvements

- [ ] Persist records to CSV or JSON file
- [ ] Pagination for large record sets
- [ ] Search by name using `map` or trie
- [ ] Undo delete operation
- [ ] Unit tests with Google Test
- [ ] Export sorted reports to text file
- [ ] Input validation for marks range (0–100)

---

## Author & Learning Goals

Ideal for:
- Learning **OOP in C++**
- Practicing **STL containers and algorithms**
- Building a **resume / GitHub portfolio** project
- Understanding **vector + hash map** hybrid storage

---

## License

MIT License — free to use, modify, and share for learning and portfolio purposes.
