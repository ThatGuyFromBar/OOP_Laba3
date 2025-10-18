cmake_minimum_required(VERSION 3.10)
project(laba3)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

# Основное
add_executable(laba3 
    src/main.cpp
    src/point.cpp
    src/Figure.cpp  
    src/pentagon.cpp
    src/hexagon.cpp
    src/octagon.cpp
    src/Array.cpp
)

# Гугл тесты
include(FetchContent)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

# Тесты (отдельный исполняемый файл)
add_executable(tests 
    test/test_solution.cpp
    src/point.cpp
    src/Figure.cpp
    src/pentagon.cpp
    src/hexagon.cpp
    src/octagon.cpp
    src/Array.cpp
)

target_link_libraries(tests gtest_main)
target_include_directories(tests PRIVATE include)
add_test(NAME AllTests COMMAND tests)