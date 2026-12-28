// Input: [1 2;3 4]
// Expected inverse: [-2 1;1.5 -0.5]. Singular and nonsquare matrices fail.
#include "TestHelper.h"
#include "Matrix.h"
#include "Operations.h"

int main() {
    Matrix matrix(2, 2);
    matrix.at(0, 0) = 1; matrix.at(0, 1) = 2;
    matrix.at(1, 0) = 3; matrix.at(1, 1) = 4;

    Matrix result;
    require(inverseMatrix(matrix, result), "inverse succeeds");
    require(complexNear(result.at(0, 0), {-2, 0}) &&
            complexNear(result.at(0, 1), {1, 0}) &&
            complexNear(result.at(1, 0), {1.5, 0}) &&
            complexNear(result.at(1, 1), {-0.5, 0}), "inverse result");
    printMatrix("inverse real", result);

    Matrix singular(2, 2);
    singular.at(0, 0) = 1; singular.at(0, 1) = 2;
    singular.at(1, 0) = 2; singular.at(1, 1) = 4;
    require(!inverseMatrix(singular, result), "singular inverse rejected");

    Matrix nonsquare(2, 3);
    require(!inverseMatrix(nonsquare, result), "nonsquare inverse rejected");

    Matrix complexMatrix(1, 1);
    complexMatrix.at(0, 0) = {1, 1};
    require(inverseMatrix(complexMatrix, result), "complex inverse succeeds");
    require(complexNear(result.at(0, 0), {0.5, -0.5}), "complex inverse result");
    printMatrix("inverse complex", result);

    std::cout << "test_inverse_matrix: REAL PASS\n";
    std::cout << "test_inverse_matrix: COMPLEX PASS\n";
    return 0;
}
