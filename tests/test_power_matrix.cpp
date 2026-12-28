// Inputs: matrix [1 2;3 4] raised to exponent 3.
// Expected: [37 54;81 118]. Zero/negative exponents and nonsquare matrices fail.
#include "TestHelper.h"
#include "Matrix.h"
#include "Operations.h"

int main() {
    Matrix matrix(2, 2);
    matrix.at(0, 0) = 1; matrix.at(0, 1) = 2;
    matrix.at(1, 0) = 3; matrix.at(1, 1) = 4;

    Matrix result;
    require(powerMatrix(matrix, 3, result), "power succeeds");
    require(complexNear(result.at(0, 0), {37, 0}) &&
            complexNear(result.at(0, 1), {54, 0}) &&
            complexNear(result.at(1, 0), {81, 0}) &&
            complexNear(result.at(1, 1), {118, 0}), "power result");
    printMatrix("power real", result);
    require(!powerMatrix(matrix, 0, result), "zero exponent rejected");
    require(!powerMatrix(matrix, -2, result), "negative exponent rejected");

    Matrix nonsquare(2, 3);
    require(!powerMatrix(nonsquare, 3, result), "nonsquare matrix rejected");

    Matrix complexMatrix(1, 1);
    complexMatrix.at(0, 0) = {1, 1};
    require(powerMatrix(complexMatrix, 2, result), "complex power succeeds");
    require(complexNear(result.at(0, 0), {0, 2}), "complex power result");
    printMatrix("power complex", result);

    std::cout << "test_power_matrix: REAL PASS\n";
    std::cout << "test_power_matrix: COMPLEX PASS\n";
    return 0;
}
