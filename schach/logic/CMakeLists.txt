cmake_minimum_required(VERSION 3.10)
project(schach_test)

set(CMAKE_CXX_STANDARD 17)

find_package(GTest REQUIRED)

add_library(schach_lib
    src/board.cpp
    src/game_logic.cpp
    src/move_validation.cpp
    ../shared/chess_types.cpp
)

target_include_directories(schach_lib PUBLIC include/ ../shared/)

add_executable(tests
    tests/test_board.cpp
    tests/test_game_logic.cpp
    tests/test_move_validation.cpp
)

target_link_libraries(tests
    GTest::GTest
    GTest::Main
    schach_lib
)

enable_testing()
add_test(NAME SchachTests COMMAND tests)
