cmake_minimum_required(VERSION 3.10)
project(scrabble VERSION 0.3.0 LANGUAGES CXX)

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG main
)
FetchContent_MakeAvailable(googletest)

set(PROJECT_SOURCES
    main.cpp
    game.cpp
    board.cpp
    tile.cpp
    player.cpp
    dictionary.cpp
    interface.cpp
    game.h
    board.h
    tile.h
    player.h
    dictionary.h
    interface.h
)

set(TEST_SOURCES
    player.cpp
    dictionary.cpp
    board.cpp
    tile.cpp
    interface.cpp
    game.cpp
    player.h
    dictionary.h
    board.h
    tile.h
    interface.h
    game.h
)

add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})

# Adding the test executable
add_executable(${PROJECT_NAME}-unittests
    unittests.cpp
    ${TEST_SOURCES}
)

target_link_libraries(${PROJECT_NAME}-unittests
    gtest_main
)

enable_testing()
include(GoogleTest)
gtest_discover_tests(${PROJECT_NAME}-unittests)
