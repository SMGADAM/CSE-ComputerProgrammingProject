#include "TestHelper.h"
#include "Matrix.h"
#include "Parser.h"
#include "Operations.h"
#include "Formatter.h"

int main() {
    Matrix first, second, result;
    require(parseMatrix("[1 2;3 4]",first), "integration first");
    require(parseMatrix("[5 6;7 8]",second), "integration second");

    require(addMatrices(first,second,result));
    require(formatMatrix(result) == "[6 8;10 12]", "addition exact output");

    require(subtractMatrices(second,first,result));
    require(formatMatrix(result) == "[4 4;4 4]", "subtraction exact output");

    require(multiplyMatrices(first,second,result));
    require(formatMatrix(result) == "[19 22;43 50]", "multiplication exact output");

    Matrix transpose=transposeMatrix(first);
    require(formatMatrix(transpose) == "[1 3;2 4]", "transpose exact output");

    std::complex<double> det;
    require(determinant(first,det));
    Matrix detMatrix(1,1); detMatrix.at(0,0)=det;
    require(formatMatrix(detMatrix)=="[-2]", "determinant exact output");

    Matrix inverse;
    require(inverseMatrix(first,inverse));
    require(formatMatrix(inverse)=="[-2 1;1.5 -0.5]", "inverse exact output");

    Matrix power;
    require(powerMatrix(first,2,power));
    require(formatMatrix(power)=="[7 10;15 22]", "power exact output");

    Matrix identity=Matrix::identity(2);
    require(divideMatrices(first,identity,result));
    require(formatMatrix(result)=="[1 2;3 4]", "division exact output");

    Matrix zero=Matrix::zero(2,2);
    require(addMatrices(first,zero,result) && formatMatrix(result)=="[1 2;3 4]", "A + 0 property");
    require(subtractMatrices(first,first,result) && formatMatrix(result)=="[0 0;0 0]", "A - A property");

    std::cout << "test_integration: PASS\n";
    return 0;
}
