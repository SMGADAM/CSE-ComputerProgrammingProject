// Input: [1 2;3 4]
// Expected determinant: -2. A singular matrix returns zero; nonsquare input fails.
#include "TestHelper.h"
#include "Matrix.h"
#include "Operations.h"

int main() {
    Matrix matrix(2, 2);
    matrix.at(0, 0) = 1; matrix.at(0, 1) = 2;
    matrix.at(1, 0) = 3; matrix.at(1, 1) = 4;

    std::complex<double> result;
    require(determinant(matrix, result), "determinant succeeds");
    require(complexNear(result, {-2, 0}), "determinant result");
    printComplex("determinant real", result);

    Matrix singular(2, 2);
    singular.at(0, 0) = 1; singular.at(0, 1) = 2;
    singular.at(1, 0) = 2; singular.at(1, 1) = 4;
    require(determinant(singular, result), "singular determinant succeeds");
    require(complexNear(result, {0, 0}), "singular determinant is zero");

    Matrix nonsquare(2, 3);
    require(!determinant(nonsquare, result), "nonsquare determinant rejected");

    Matrix complexMatrix(1, 1);
    complexMatrix.at(0, 0) = {1, 2};
    require(determinant(complexMatrix, result), "complex determinant succeeds");
    require(complexNear(result, {1, 2}), "complex determinant result");
    printComplex("determinant complex", result);

    std::cout << "test_determinant: REAL PASS\n";
    std::cout << "test_determinant: COMPLEX PASS\n";
    return 0;
}
