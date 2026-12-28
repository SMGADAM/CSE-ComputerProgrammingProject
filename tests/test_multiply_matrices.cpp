// Inputs: [1 2 3;4 5 6] * [7 8;9 10;11 12]
// Expected: [58 64;139 154]. Incompatible dimensions must be rejected.
#include "TestHelper.h"
#include "Matrix.h"
#include "Operations.h"

int main() {
    Matrix first(2, 3);
    first.at(0, 0) = 1; first.at(0, 1) = 2; first.at(0, 2) = 3;
    first.at(1, 0) = 4; first.at(1, 1) = 5; first.at(1, 2) = 6;

    Matrix second(3, 2);
    second.at(0, 0) = 7; second.at(0, 1) = 8;
    second.at(1, 0) = 9; second.at(1, 1) = 10;
    second.at(2, 0) = 11; second.at(2, 1) = 12;

    Matrix result;
    require(multiplyMatrices(first, second, result), "multiplication succeeds");
    require(result.rowCount() == 2 && result.columnCount() == 2, "multiplication dimensions");
    require(complexNear(result.at(0, 0), {58, 0}) &&
            complexNear(result.at(0, 1), {64, 0}) &&
            complexNear(result.at(1, 0), {139, 0}) &&
            complexNear(result.at(1, 1), {154, 0}), "multiplication result");
    printMatrix("multiply real", result);

    Matrix incompatible(2, 2);
    require(!multiplyMatrices(first, incompatible, result), "multiplication rejects incompatible dimensions");

    Matrix complexFirst(1, 1);
    Matrix complexSecond(1, 1);
    complexFirst.at(0, 0) = {1, 2};
    complexSecond.at(0, 0) = {2, -1};
    require(multiplyMatrices(complexFirst, complexSecond, result), "complex multiplication succeeds");
    require(complexNear(result.at(0, 0), {4, 3}), "complex multiplication result");
    printMatrix("multiply complex", result);

    std::cout << "test_multiply_matrices: REAL PASS\n";
    std::cout << "test_multiply_matrices: COMPLEX PASS\n";
    return 0;
}
