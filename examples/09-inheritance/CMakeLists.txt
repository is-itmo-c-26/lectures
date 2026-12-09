cmake_minimum_required(VERSION 3.16)
project(inheritance LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    add_compile_options(-Wall -Wextra -pedantic)
endif()

foreach(example IN ITEMS
    inheritance-use
    person-slicing
    lifetime-order
    object-layout
    rectangle-square
    diamond-use
    name-ambiguity
    virtual-inheritance
    composition-use
    overload-using
)
    add_executable(${example} ${example}.cpp)
endforeach()

enable_testing()
find_package(Python3 REQUIRED COMPONENTS Interpreter)
add_test(NAME example-output
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/validate.py
            $<TARGET_FILE_DIR:inheritance-use>)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    foreach(example IN ITEMS
        access-error
        diamond-error
        final-class-error
    )
        add_test(NAME ${example}
            COMMAND ${CMAKE_CXX_COMPILER} -std=c++20 -Wall -Wextra -pedantic
                    -fsyntax-only ${CMAKE_CURRENT_SOURCE_DIR}/${example}.cpp)
        set_tests_properties(${example} PROPERTIES WILL_FAIL TRUE)
    endforeach()
endif()
