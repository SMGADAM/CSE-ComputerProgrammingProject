// Inputs: [5 6;7 8] - [1 2;3 4]
// Expected: [4 4;4 4]. Different-sized matrices must be rejected.
#include "TestHelper.h"
#include "Matrix.h"
#include "Operations.h"

int main() {
    Matrix first(2, 2);
    first.at(0, 0) = 5; first.at(0, 1) = 6;
    first.at(1, 0) = 7; first.at(1, 1) = 8;

    Matrix second(2, 2);
    second.at(0, 0) = 1; second.at(0, 1) = 2;
    second.at(1, 0) = 3; second.at(1, 1) = 4;

    Matrix result;
    require(subtractMatrices(first, second, result), "subtraction succeeds");
    require(complexNear(result.at(0, 0), {4, 0}) &&
            complexNear(result.at(0, 1), {4, 0}) &&
            complexNear(result.at(1, 0), {4, 0}) &&
            complexNear(result.at(1, 1), {4, 0}), "subtraction result");
    printMatrix("subtract real", result);

    Matrix differentSize(2, 1);
    require(!subtractMatrices(first, differentSize, result), "subtraction rejects different dimensions");

    Matrix complexFirst(1, 1);
    Matrix complexSecond(1, 1);
    complexFirst.at(0, 0) = {1, 2};
    complexSecond.at(0, 0) = {2, -1};
    require(subtractMatrices(complexFirst, complexSecond, result), "complex subtraction succeeds");
    require(complexNear(result.at(0, 0), {-1, 3}), "complex subtraction result");
    printMatrix("subtract complex", result);

    std::cout << "test_subtract_matrices: REAL PASS\n";
    std::cout << "test_subtract_matrices: COMPLEX PASS\n";
    return 0;
}
