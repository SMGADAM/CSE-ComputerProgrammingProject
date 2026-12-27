#include "TestHelper.h"
#include "Matrix.h"
#include "Operations.h"

int main() {
    std::complex<double> det;

    Matrix one(1,1); one.at(0,0)=std::complex<double>(-7,0);
    require(determinant(one,det) && complexNear(det,std::complex<double>(-7,0)), "1x1 determinant");

    Matrix two(2,2); two.at(0,0)=1; two.at(0,1)=2; two.at(1,0)=3; two.at(1,1)=4;
    require(determinant(two,det) && complexNear(det,std::complex<double>(-2,0)), "2x2 determinant");

    Matrix three(3,3);
    three.at(0,0)=6; three.at(0,1)=1; three.at(0,2)=1;
    three.at(1,0)=4; three.at(1,1)=-2; three.at(1,2)=5;
    three.at(2,0)=2; three.at(2,1)=8; three.at(2,2)=7;
    require(determinant(three,det) && complexNear(det,std::complex<double>(-306,0)), "3x3 determinant");

    Matrix swapped(2,2); swapped.at(0,0)=0; swapped.at(0,1)=1; swapped.at(1,0)=1; swapped.at(1,1)=0;
    require(determinant(swapped,det) && complexNear(det,std::complex<double>(-1,0)), "row swap determinant");

    Matrix singular(2,2); singular.at(0,0)=1; singular.at(0,1)=2; singular.at(1,0)=2; singular.at(1,1)=4;
    require(determinant(singular,det) && complexNear(det,std::complex<double>(0,0)), "singular determinant");

    Matrix inverse;
    require(inverseMatrix(two,inverse), "inverse");
    require(complexNear(inverse.at(0,0),std::complex<double>(-2,0)), "inverse value");
    require(complexNear(inverse.at(0,1),std::complex<double>(1,0)), "inverse value");

    require(!inverseMatrix(singular,inverse), "singular inverse");

    Matrix nonsquare(2,3); nonsquare.at(0,0)=1;
    require(!inverseMatrix(nonsquare,inverse), "nonsquare inverse");
    require(!determinant(nonsquare,det), "nonsquare determinant");

    Matrix powerResult;
    require(powerMatrix(two,2,powerResult), "power 2");
    require(complexNear(powerResult.at(0,0),std::complex<double>(7,0)), "power value");
    require(complexNear(powerResult.at(1,1),std::complex<double>(22,0)), "power value");
    require(!powerMatrix(nonsquare,2,powerResult), "nonsquare power");
    require(!powerMatrix(two,0,powerResult), "zero power");

    Matrix identity=Matrix::identity(2); Matrix divided;
    require(divideMatrices(two,identity,divided), "divide by identity");
    require(complexNear(divided.at(0,0),std::complex<double>(1,0)), "division value");
    require(!divideMatrices(two,singular,divided), "divide by singular");

    std::cout << "test_advanced_operations: PASS\n";
    return 0;
}
