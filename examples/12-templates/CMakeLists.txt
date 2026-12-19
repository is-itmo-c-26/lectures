cmake_minimum_required(VERSION 3.16)
project(templates LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    add_compile_options(-Wall -Wextra -pedantic)
endif()

add_library(rational-support
    ../11-operator-overloading/rational-less.cpp
    ../11-operator-overloading/rational-order.cpp
    ../11-operator-overloading/rational-output.cpp
)
foreach(example IN ITEMS max-overloads max-rational)
    add_executable(${example} ${example}.cpp)
    target_link_libraries(${example} PRIVATE rational-support)
endforeach()

foreach(example IN ITEMS
    max-macro max-deduction max-explicit max-strings max-lifetime for-each-use
    pair-use pair-assignment pair-conversion pair-ctad box-use
    array-use std-array-use sort-use default-argument-use factorial-use fibonacci-use
    compile-time-limits less-c-strings order-options request-counters
    optional-transform score-field circle ordered-pair type-pack
)
    add_executable(${example} ${example}.cpp)
endforeach()
add_executable(explicit-max-use explicit-max-use.cpp explicit-max.cpp)

enable_testing()
find_package(Python3 REQUIRED COMPONENTS Interpreter)
add_test(NAME example-output
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/validate.py
            $<TARGET_FILE_DIR:max-deduction>)
add_executable(validation validation.cpp)
add_test(NAME template-behavior COMMAND validation)
add_executable(pair-conversion-validation pair-conversion-validation.cpp)
add_test(NAME pair-conversion-behavior COMMAND pair-conversion-validation)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    foreach(example IN ITEMS
        mixed-max-error pair-assignment-error ctad-default-error
        array-runtime-size-error array-zero-size-error
        factorial-overflow-error fibonacci-overflow-error
    )
        add_test(NAME ${example}
            COMMAND ${CMAKE_CXX_COMPILER} -std=c++23 -Wall -Wextra -pedantic
                    -fsyntax-only ${CMAKE_CURRENT_SOURCE_DIR}/${example}.cpp)
        set_tests_properties(${example} PROPERTIES WILL_FAIL TRUE)
    endforeach()
    add_test(NAME box-reset-error
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/check-commented-error.py
                ${CMAKE_CXX_COMPILER} ${CMAKE_CURRENT_SOURCE_DIR}/box-use.cpp
                "number.reset();" "clear")
    add_test(NAME default-argument-error
        COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/check-commented-error.py
                ${CMAKE_CXX_COMPILER} ${CMAKE_CURRENT_SOURCE_DIR}/default-argument-use.cpp
                "print_value();" "print_value")
endif()
