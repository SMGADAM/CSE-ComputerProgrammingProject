#include "Matrix.h"

Matrix::Matrix() : rows(0), columns(0), elements() {}

Matrix::Matrix(int rowCount, int columnCount)
    : rows(rowCount), columns(columnCount),
      elements(rowCount, std::vector<std::complex<double>>(columnCount, std::complex<double>(0.0, 0.0))) {}

int Matrix::rowCount() const {
    return rows;
}

int Matrix::columnCount() const {
    return columns;
}

std::complex<double>& Matrix::at(int row, int column) {
    return elements[row][column];
}

const std::complex<double>& Matrix::at(int row, int column) const {
    return elements[row][column];
}

Matrix Matrix::zero(int rowCount, int columnCount) {
    return Matrix(rowCount, columnCount);
}

Matrix Matrix::identity(int size) {
    Matrix result = zero(size, size);
    for (int i = 0; i < size; ++i) {
        result.at(i, i) = std::complex<double>(1.0, 0.0);
    }
    return result;
}
