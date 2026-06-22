cmake_minimum_required(VERSION 3.10)
project(BattleshipStrategy LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(battleship
        src/main.cpp
        src/positions.cpp
        src/knowledge.cpp
        src/tree.cpp
        src/strategy.cpp
        )

target_include_directories(battleship PRIVATE include)

# tests

include(FetchContent)

FetchContent_Declare  (
        googletest
        URL https://github.com/google/googletest/archive/refs/heads/main.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(positions_tests
        tests/positionstest.cpp
        src/positions.cpp
)
target_include_directories(positions_tests PRIVATE include)

target_link_libraries(positions_tests
        GTest::gtest_main
)

add_executable(knowledge_tests
        tests/knowledgetest.cpp
        src/positions.cpp
        src/knowledge.cpp
)
target_include_directories(knowledge_tests PRIVATE include)
target_link_libraries(knowledge_tests
        GTest::gtest_main
)

add_executable(tree_tests
        tests/treetest.cpp
        src/positions.cpp
        src/knowledge.cpp
        src/tree.cpp
)
target_include_directories(tree_tests PRIVATE include)
target_link_libraries(tree_tests
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(positions_tests)
gtest_discover_tests(knowledge_tests)
gtest_discover_tests(tree_tests)

add_executable(strategy_tests
        tests/strategytest.cpp
        src/positions.cpp
        src/knowledge.cpp
        src/strategy.cpp
)

target_include_directories(strategy_tests PRIVATE include)

target_link_libraries(strategy_tests
        GTest::gtest_main
)

gtest_discover_tests(strategy_tests)