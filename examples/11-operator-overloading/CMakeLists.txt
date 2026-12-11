cmake_minimum_required(VERSION 3.16)
project(operator_overloading LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    add_compile_options(-Wall -Wextra -pedantic)
endif()

# Один и тот же operator+ методом и свободной функцией: только компиляция, без main.
add_library(operator-forms OBJECT member-operator.cpp free-operator.cpp)

# Операторы Rational: каждый файл реализует свою часть интерфейса rational.hpp.
add_library(rational
    rational-add.cpp rational-output.cpp rational-input.cpp
    rational-equality.cpp rational-three-way.cpp rational-increment.cpp
    rational-conversion.cpp
)
foreach(example IN ITEMS addition output input comparison increment conversion)
    add_executable(rational-${example}-use rational-${example}-use.cpp)
    target_link_libraries(rational-${example}-use PRIVATE rational)
endforeach()

add_executable(default-order default-order.cpp)
add_executable(friend-function friend-function.cpp)
add_executable(friend-output friend-output.cpp)
add_executable(int-array-use int-array-use.cpp)
add_executable(functor-use functor-use.cpp)
add_executable(point-ptr-use point-ptr-use.cpp point-ptr-access.cpp)

# Файлы *-error.cpp намеренно не компилируются и в сборку не входят.
