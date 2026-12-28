// Input: [1 2 3;4 5 6]
// Expected transpose: [1 4;2 5;3 6]
#include "TestHelper.h"
#include "Matrix.h"
#include "Operations.h"

int main() {
    Matrix matrix(2, 3);
    matrix.at(0, 0) = 1; matrix.at(0, 1) = 2; matrix.at(0, 2) = 3;
    matrix.at(1, 0) = 4; matrix.at(1, 1) = 5; matrix.at(1, 2) = 6;

    Matrix result = transposeMatrix(matrix);
    require(result.rowCount() == 3 && result.columnCount() == 2, "transpose dimensions");
    require(complexNear(result.at(0, 0), {1, 0}) &&
            complexNear(result.at(0, 1), {4, 0}) &&
            complexNear(result.at(1, 0), {2, 0}) &&
            complexNear(result.at(1, 1), {5, 0}) &&
            complexNear(result.at(2, 0), {3, 0}) &&
            complexNear(result.at(2, 1), {6, 0}), "transpose result");
    printMatrix("transpose real", result);

    Matrix complexMatrix(1, 2);
    complexMatrix.at(0, 0) = {1, 2};
    complexMatrix.at(0, 1) = {3, -4};
    Matrix complexResult = transposeMatrix(complexMatrix);
    require(complexNear(complexResult.at(0, 0), {1, 2}) &&
            complexNear(complexResult.at(1, 0), {3, -4}), "complex transpose result");
    printMatrix("transpose complex", complexResult);

    std::cout << "test_transpose_matrix: REAL PASS\n";
    std::cout << "test_transpose_matrix: COMPLEX PASS\n";
    return 0;
}
