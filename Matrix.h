#ifndef MATRIX_H
#define MATRIX_H

#include <complex>
#include <vector>

class Matrix {
public:
    Matrix();
    Matrix(int rows, int columns);

    int rowCount() const;
    int columnCount() const;

    std::complex<double>& at(int row, int column);
    const std::complex<double>& at(int row, int column) const;

    static Matrix zero(int rows, int columns);
    static Matrix identity(int size);

private:
    int rows;
    int columns;
    std::vector<std::vector<std::complex<double>>> elements;
};

#endif
