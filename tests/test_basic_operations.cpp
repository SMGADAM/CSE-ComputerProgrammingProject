#include "TestHelper.h"
#include "Matrix.h"
#include "Operations.h"

int main() {
    Matrix first(2, 2); first.at(0,0)=1; first.at(0,1)=2; first.at(1,0)=3; first.at(1,1)=4;
    Matrix second(2, 2); second.at(0,0)=5; second.at(0,1)=6; second.at(1,0)=7; second.at(1,1)=8;

    Matrix result;
    require(addMatrices(first, second, result), "addition");
    require(complexNear(result.at(0,0), std::complex<double>(6,0)), "addition value");

    require(subtractMatrices(second, first, result), "subtraction");
    require(complexNear(result.at(1,1), std::complex<double>(4,0)), "subtraction value");

    require(multiplyMatrices(first, second, result), "multiplication");
    require(complexNear(result.at(0,0), std::complex<double>(19,0)), "multiplication 19");
    require(complexNear(result.at(1,1), std::complex<double>(50,0)), "multiplication 50");

    Matrix transpose = transposeMatrix(first);
    require(complexNear(transpose.at(1,0), std::complex<double>(2,0)), "transpose");

    Matrix identity = Matrix::identity(2);
    require(multiplyMatrices(first, identity, result), "multiply identity");
    require(complexNear(result.at(0,1), std::complex<double>(2,0)), "identity value");

    Matrix zero = Matrix::zero(2, 2);
    require(addMatrices(first, zero, result), "add zero");
    require(complexNear(result.at(1,0), std::complex<double>(3,0)), "add zero value");

    Matrix rectangular(2, 3);
    for (int r=0;r<2;++r) for(int c=0;c<3;++c) rectangular.at(r,c)=r+c+1;
    Matrix right(3,1); right.at(0,0)=1; right.at(1,0)=2; right.at(2,0)=3;
    require(multiplyMatrices(rectangular,right,result) && result.rowCount()==2 && result.columnCount()==1, "rectangular multiplication");

    Matrix mismatch(3,2);
    require(!addMatrices(first,mismatch,result), "invalid addition dimensions");
    require(!subtractMatrices(first,mismatch,result), "invalid subtraction dimensions");
    require(!multiplyMatrices(first,mismatch,result), "invalid multiplication dimensions");

    std::cout << "test_basic_operations: PASS\n";
    return 0;
}
