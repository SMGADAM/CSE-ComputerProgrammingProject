#include "TestHelper.h"
#include "Matrix.h"
#include "Parser.h"

int main() {
    Matrix matrix;
    require(parseMatrix("[10 2.13 3;-5 0 4;16.5 1 8]", matrix), "real matrix");
    require(matrix.rowCount() == 3 && matrix.columnCount() == 3, "real dimensions");
    require(complexNear(matrix.at(0, 1), std::complex<double>(2.13, 0)), "floating point");

    require(parseMatrix("[1+2i 3-4i;5i -2]", matrix), "complex matrix");
    require(complexNear(matrix.at(0, 0), std::complex<double>(1, 2)), "3+4i form");
    require(complexNear(matrix.at(0, 1), std::complex<double>(3, -4)), "3-4i form");
    require(complexNear(matrix.at(1, 0), std::complex<double>(0, 5)), "pure imaginary");

    require(parseMatrix("[5]", matrix) && matrix.rowCount() == 1 && matrix.columnCount() == 1, "single element");
    require(parseMatrix("[1 2 3]", matrix) && matrix.rowCount() == 1, "single row");
    require(parseMatrix("[1;2;3]", matrix) && matrix.columnCount() == 1, "single column");
    require(parseMatrix("[i -i 1e2]", matrix), "i forms and exponent");

    require(!parseMatrix("", matrix), "empty input");
    require(!parseMatrix("[1 2", matrix), "missing closing bracket");
    require(!parseMatrix("1 2]", matrix), "missing opening bracket");
    require(!parseMatrix("[]", matrix), "empty matrix");
    require(!parseMatrix("[1 2;3]", matrix), "inconsistent rows");
    require(!parseMatrix("[1 x]", matrix), "invalid character");
    require(!parseMatrix("[1+ i]", matrix), "malformed complex");
    require(!parseMatrix("[1 2]3", matrix), "extra bracket text");
    require(!parseMatrix("[1;;2]", matrix), "empty row");

    std::string maximum;
    maximum = "[";
    for (int r = 0; r < 100; ++r) {
        if (r > 0) maximum += ';';
        for (int c = 0; c < 100; ++c) {
            if (c > 0) maximum += ' ';
            maximum += '1';
        }
    }
    maximum += ']';
    require(parseMatrix(maximum, matrix) && matrix.rowCount() == 100 && matrix.columnCount() == 100, "100x100");

    std::string tooLarge = "[";
    for (int r = 0; r < 101; ++r) {
        if (r > 0) tooLarge += ';';
        tooLarge += '1';
    }
    tooLarge += ']';
    require(!parseMatrix(tooLarge, matrix), "over 100 rows");

    int exponent = 0;
    require(parsePositiveInteger("2", exponent) && exponent == 2, "valid exponent");
    require(!parsePositiveInteger("0", exponent), "zero exponent");
    require(!parsePositiveInteger("-2", exponent), "negative exponent");
    require(!parsePositiveInteger("2.5", exponent), "fraction exponent");

    std::cout << "test_parser: PASS\n";
    return 0;
}
