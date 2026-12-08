cmake_minimum_required(VERSION 3.21)
project(Arvauspeli LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

# The game itself (run this one with "Run in terminal" to play)
add_executable(arvauspeli main.cpp Game.cpp Game.h)

# Automatic tests (Qt Creator: Tools > Tests > Run All Tests)
enable_testing()
find_package(Qt6 REQUIRED COMPONENTS Test)

add_executable(testing tests/testing.cpp Game.cpp Game.h)
target_include_directories(testing PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(testing PRIVATE Qt6::Test)

# Each test case is registered separately so that CTest reports them one by one.
# Format: COMMAND testing "function:data tag" (data tags are in tests/testing.cpp)
add_test(NAME "classStructure"                     COMMAND testing "classStructure")
add_test(NAME "fullGame: max 10, ascending"        COMMAND testing "fullGame:max 10, guesses 1,2,3...")
add_test(NAME "fullGame: max 10, descending"       COMMAND testing "fullGame:max 10, guesses 10,9,8...")
add_test(NAME "fullGame: max 2"                    COMMAND testing "fullGame:max 2, guesses 2,1")
add_test(NAME "fullGame: max 100, ascending"       COMMAND testing "fullGame:max 100, guesses 1,2,3...")
add_test(NAME "fullGame: max 37, descending"       COMMAND testing "fullGame:max 37, guesses 37,36,35...")
add_test(NAME "invalidMax: setMaxNumber not called" COMMAND testing "invalidMax:setMaxNumber not called")
add_test(NAME "invalidMax: setMaxNumber(1)"        COMMAND testing "invalidMax:setMaxNumber(1)")
add_test(NAME "invalidMax: setMaxNumber(-5)"       COMMAND testing "invalidMax:setMaxNumber(-5)")
add_test(NAME "getResult: max 10, ascending"       COMMAND testing "getResult:max 10, guesses 1,2,3...")
add_test(NAME "getResult: max 37, descending"      COMMAND testing "getResult:max 37, guesses 37,36,35...")
add_test(NAME "getResult: max 2"                   COMMAND testing "getResult:max 2, guesses 1,2")

# Extra tests that exist only in the teacher's grader repo (not in student repos).
include(${CMAKE_CURRENT_SOURCE_DIR}/hidden/tests.cmake OPTIONAL)
