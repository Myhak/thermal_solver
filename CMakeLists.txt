# CMakeLists.txt
cmake_minimum_required(VERSION 3.14)
project(ThermalSolver LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Включение OpenMP (опционально)
find_package(OpenMP REQUIRED)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${OpenMP_CXX_FLAGS}")

# Google Test
include(FetchContent)
FetchContent_Declare(
    googletest
    URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

# Основной исполняемый файл
add_executable(thermal_solver main.cpp src/ThermalSolver.cpp)
target_include_directories(thermal_solver PRIVATE src)
target_link_libraries(thermal_solver pthread)

# Тесты
add_executable(thermal_solver_tests tests/ThermalSolverTest.cpp src/ThermalSolver.cpp)
target_link_libraries(thermal_solver_tests GTest::gtest GTest::gtest_main pthread)
target_include_directories(thermal_solver_tests PRIVATE src)

enable_testing()
add_test(NAME ThermalSolverTests COMMAND thermal_solver_tests)
