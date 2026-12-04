cmake_minimum_required(VERSION 3.16)
project(polymorphism LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    add_compile_options(-Wall -Wextra -pedantic)
endif()

# Файлы *-error.cpp намеренно не компилируются и в сборку не входят.
foreach(example IN ITEMS
    static-binding dynamic-binding runtime-choice slicing-virtual report
    vptr-size default-arguments non-virtual-destructor virtual-destructor
    virtual-in-constructor shapes-collection logger-nvi shape-print
)
    add_executable(${example} ${example}.cpp)
endforeach()
