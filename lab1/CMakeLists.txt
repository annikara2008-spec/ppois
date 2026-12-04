cmake_minimum_required(VERSION 3.14)
project(Lab1_Set CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Основная программа с консольным меню
add_executable(lab1_app src/main.cpp src/Set.cpp src/Multiset.cpp)
target_include_directories(lab1_app PRIVATE src)

# Скачивание библиотеки GoogleTest для тестов
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG v1.14.0
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(lab1_tests tests/test_set.cpp src/Set.cpp src/Multiset.cpp)
target_include_directories(lab1_tests PRIVATE src)
target_link_libraries(lab1_tests GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(lab1_tests)
