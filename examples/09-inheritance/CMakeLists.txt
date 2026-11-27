cmake_minimum_required(VERSION 3.16)
project(inheritance LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    add_compile_options(-Wall -Wextra -pedantic)
endif()

# Файлы *-error.cpp намеренно не компилируются и в сборку не входят.
foreach(example IN ITEMS
    student-use construction-order protected-access is-a slicing
    rectangle-square square-rectangle intern-qualified intern-name
    virtual-intern
)
    add_executable(${example} ${example}.cpp)
endforeach()
