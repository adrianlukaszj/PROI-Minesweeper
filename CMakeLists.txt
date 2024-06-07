cmake_minimum_required(VERSION 3.11.0)
project(stack VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

include(FetchContent)
FetchContent_Declare(
   googletest
   GIT_REPOSITORY https://github.com/google/googletest.git
   GIT_TAG main
)
FetchContent_MakeAvailable(googletest)

find_package(Curses REQUIRED)
include_directories(${CURSES_INCLUDE_DIR})

set(PROJECT_SOURCES ms_board.h ms_board.cpp ms_draw.h ms_draw.cpp ms_game.h ms_game.cpp)

add_executable(main ms_main.cpp ${PROJECT_SOURCES})
target_link_libraries(main ${CURSES_LIBRARIES})

add_executable(ms_gtests ms_tests.cpp ${PROJECT_SOURCES})

target_link_libraries(ms_gtests PUBLIC gtest_main ${CURSES_LIBRARIES})
