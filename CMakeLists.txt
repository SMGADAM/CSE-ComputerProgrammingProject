cmake_minimum_required(VERSION 3.16)
project(MatrixCalculator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

enable_testing()

set(CORE_SOURCES
    Matrix.cpp
    Parser.cpp
    Operations.cpp
    Formatter.cpp
)

add_executable(matrix_calculator main.cpp ${CORE_SOURCES})

function(add_matrix_test TEST_NAME SOURCE_FILE)
    add_executable(${TEST_NAME} ${SOURCE_FILE} ${CORE_SOURCES})
    target_include_directories(${TEST_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME})
endfunction()

add_matrix_test(test_parser tests/test_parser.cpp)
add_matrix_test(test_basic_operations tests/test_basic_operations.cpp)
add_matrix_test(test_advanced_operations tests/test_advanced_operations.cpp)
add_matrix_test(test_add_matrices tests/test_add_matrices.cpp)
add_matrix_test(test_subtract_matrices tests/test_subtract_matrices.cpp)
add_matrix_test(test_multiply_matrices tests/test_multiply_matrices.cpp)
add_matrix_test(test_power_matrix tests/test_power_matrix.cpp)
add_matrix_test(test_transpose_matrix tests/test_transpose_matrix.cpp)
add_matrix_test(test_determinant tests/test_determinant.cpp)
add_matrix_test(test_inverse_matrix tests/test_inverse_matrix.cpp)
add_matrix_test(test_divide_matrices tests/test_divide_matrices.cpp)
add_matrix_test(test_complex tests/test_complex.cpp)
add_matrix_test(test_formatter tests/test_formatter.cpp)
add_matrix_test(test_integration tests/test_integration.cpp)
