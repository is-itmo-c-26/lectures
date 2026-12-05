cmake_minimum_required(VERSION 3.16)
project(polymorphism LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    add_compile_options(-Wall -Wextra -pedantic)
endif()

foreach(example IN ITEMS
    slicing
    static-binding
    virtual-dispatch
    virtual-file-logger
    virtual-logging-client
    vptr-size
    file-logger-use
    virtual-destructor
    constructor-dispatch
    abstract-use
    polymorphic-borrowed
    polymorphic-manual
    polymorphic-owned
    non-virtual-interface
    virtual-friend
    logging-task-console
    logging-task-file
    virtual-default-arguments
    protected-destructor-use
    slicing-prevented
    polymorphic-clone
    runtime-logger-choice
    cppcon-virtual-call
    cppcon-nonvirtual-call
)
    add_executable(${example} ${example}.cpp)
endforeach()

# Only compile this example: constructing Derived would cause undefined behavior.
add_library(pure-virtual-constructor OBJECT pure-virtual-constructor.cpp)

enable_testing()
find_package(Python3 REQUIRED COMPONENTS Interpreter)
add_test(NAME example-output
    COMMAND ${Python3_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/validate.py
            $<TARGET_FILE_DIR:slicing>)

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
    foreach(example IN ITEMS
        override-error
        final-method-error
        abstract-error
        protected-destructor-error
        slicing-copy-error
    )
        add_test(NAME ${example}
            COMMAND ${CMAKE_CXX_COMPILER} -std=c++20 -Wall -Wextra -pedantic
                    -fsyntax-only ${CMAKE_CURRENT_SOURCE_DIR}/${example}.cpp)
        set_tests_properties(${example} PROPERTIES WILL_FAIL TRUE)
    endforeach()
endif()
