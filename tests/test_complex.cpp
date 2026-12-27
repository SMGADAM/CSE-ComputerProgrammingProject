#include "TestHelper.h"
#include "Matrix.h"
#include "Parser.h"
#include "Operations.h"

int main() {
    Matrix first, second;
    require(parseMatrix("[1+2i 3;4i 5]",first), "parse complex first");
    require(parseMatrix("[2-i 1;0 -1+3i]",second), "parse complex second");

    Matrix result;
    require(addMatrices(first,second,result), "complex addition");
    require(complexNear(result.at(0,0),std::complex<double>(3,1)), "complex addition value");

    require(subtractMatrices(first,second,result), "complex subtraction");
    require(complexNear(result.at(0,0),std::complex<double>(-1,3)), "complex subtraction value");

    require(multiplyMatrices(first,second,result), "complex multiplication");
    require(complexNear(result.at(0,0),std::complex<double>(4,3)), "complex multiplication value");

    Matrix transpose=transposeMatrix(first);
    require(complexNear(transpose.at(1,0),std::complex<double>(3,0)), "complex transpose");

    std::complex<double> det;
    require(determinant(first,det), "complex determinant");

    Matrix inverse;
    require(inverseMatrix(first,inverse), "complex inverse");
    Matrix product;
    require(multiplyMatrices(first,inverse,product), "complex inverse product");
    require(complexNear(product.at(0,0),std::complex<double>(1,0),1e-8), "complex inverse identity");

    Matrix power;
    require(powerMatrix(first,2,power), "complex power");

    Matrix divided;
    require(divideMatrices(first,second,divided), "complex division");

    std::cout << "test_complex: PASS\n";
    return 0;
}
