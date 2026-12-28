// Inputs: [2 4;6 8] / [2 0;0 2]
// Expected: [1 2;3 4]. Singular divisors and incompatible dimensions fail.
#include "TestHelper.h"
#include "Matrix.h"
#include "Operations.h"

int main() {
    Matrix first(2, 2);
    first.at(0, 0) = 2; first.at(0, 1) = 4;
    first.at(1, 0) = 6; first.at(1, 1) = 8;

    Matrix second(2, 2);
    second.at(0, 0) = 2; second.at(0, 1) = 0;
    second.at(1, 0) = 0; second.at(1, 1) = 2;

    Matrix result;
    require(divideMatrices(first, second, result), "division succeeds");
    require(complexNear(result.at(0, 0), {1, 0}) &&
            complexNear(result.at(0, 1), {2, 0}) &&
            complexNear(result.at(1, 0), {3, 0}) &&
            complexNear(result.at(1, 1), {4, 0}), "division result");
    printMatrix("divide real", result);

    Matrix singular(2, 2);
    singular.at(0, 0) = 1; singular.at(0, 1) = 2;
    singular.at(1, 0) = 2; singular.at(1, 1) = 4;
    require(!divideMatrices(first, singular, result), "singular divisor rejected");

    Matrix rectangular(2, 3);
    Matrix incompatibleDivisor(2, 2);
    require(!divideMatrices(rectangular, incompatibleDivisor, result),
            "incompatible division dimensions rejected");

    Matrix nonsquareDivisor(2, 3);
    require(!divideMatrices(first, nonsquareDivisor, result), "nonsquare divisor rejected");

    Matrix complexFirst(1, 1);
    Matrix complexSecond(1, 1);
    complexFirst.at(0, 0) = {1, 2};
    complexSecond.at(0, 0) = {1, -1};
    require(divideMatrices(complexFirst, complexSecond, result), "complex division succeeds");
    require(complexNear(result.at(0, 0), {-0.5, 1.5}), "complex division result");
    printMatrix("divide complex", result);

    std::cout << "test_divide_matrices: REAL PASS\n";
    std::cout << "test_divide_matrices: COMPLEX PASS\n";
    return 0;
}
