#include "TestHelper.h"
#include "Matrix.h"
#include "Formatter.h"

int main() {
    Matrix matrix(4,1);
    matrix.at(0,0)=std::complex<double>(5,0);
    matrix.at(1,0)=std::complex<double>(0,3);
    matrix.at(2,0)=std::complex<double>(2,-4);
    matrix.at(3,0)=std::complex<double>(0,-1);

    require(formatComplex(std::complex<double>(5,0)) == "5", "real format");
    require(formatComplex(std::complex<double>(0,3)) == "3i", "imaginary format");
    require(formatComplex(std::complex<double>(2,-4)) == "2-4i", "negative imag format");
    require(formatComplex(std::complex<double>(0,-1)) == "-i", "minus i format");
    require(formatComplex(std::complex<double>(0,1)) == "i", "i format");
    require(formatComplex(std::complex<double>(-0.0,-0.0)) == "0", "negative zero format");
    require(formatMatrix(matrix) == "[5;3i;2-4i;-i]", "matrix separators");

    std::cout << "test_formatter: PASS\n";
    return 0;
}
