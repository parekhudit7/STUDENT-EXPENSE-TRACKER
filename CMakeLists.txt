cmake_minimum_required(VERSION 3.14)
project(StudentRecordManager VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(student_record_manager
    src/main.cpp
    src/Student.cpp
    src/StudentManager.cpp
)

target_include_directories(student_record_manager PRIVATE include)

if(MSVC)
    target_compile_options(student_record_manager PRIVATE /W4)
else()
    target_compile_options(student_record_manager PRIVATE -Wall -Wextra -pedantic)
endif()
