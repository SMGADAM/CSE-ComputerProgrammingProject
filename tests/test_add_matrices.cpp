// Inputs: [1 2;3 4] + [5 6;7 8]
// Expected: [6 8;10 12]. Different-sized matrices must be rejected.
#include "TestHelper.h"
#include "Matrix.h"
#include "Operations.h"

int main() {
    Matrix first(2, 2);
    first.at(0, 0) = 1; first.at(0, 1) = 2;
    first.at(1, 0) = 3; first.at(1, 1) = 4;

    Matrix second(2, 2);
    second.at(0, 0) = 5; second.at(0, 1) = 6;
    second.at(1, 0) = 7; second.at(1, 1) = 8;

    Matrix result;
    require(addMatrices(first, second, result), "addition succeeds");
    require(result.rowCount() == 2 && result.columnCount() == 2, "addition dimensions");
    require(complexNear(result.at(0, 0), {6, 0}) &&
            complexNear(result.at(0, 1), {8, 0}) &&
            complexNear(result.at(1, 0), {10, 0}) &&
            complexNear(result.at(1, 1), {12, 0}), "addition result");

    Matrix differentSize(1, 2);
    require(!addMatrices(first, differentSize, result), "addition rejects different dimensions");

    Matrix complexFirst(1, 1);
    Matrix complexSecond(1, 1);
    complexFirst.at(0, 0) = {1, 2};
    complexSecond.at(0, 0) = {2, -1};
    require(addMatrices(complexFirst, complexSecond, result), "complex addition succeeds");
    require(complexNear(result.at(0, 0), {3, 1}), "complex addition result");

    std::cout << "test_add_matrices: PASS\n";
    return 0;
}
