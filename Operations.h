#ifndef OPERATIONS_H
#define OPERATIONS_H

#include <complex>
#include "Matrix.h"

bool addMatrices(const Matrix& first, const Matrix& second, Matrix& result);
bool subtractMatrices(const Matrix& first, const Matrix& second, Matrix& result);
bool multiplyMatrices(const Matrix& first, const Matrix& second, Matrix& result);
bool powerMatrix(const Matrix& matrix, int exponent, Matrix& result);
Matrix transposeMatrix(const Matrix& matrix);
bool determinant(const Matrix& matrix, std::complex<double>& result);
bool inverseMatrix(const Matrix& matrix, Matrix& result);
bool divideMatrices(const Matrix& first, const Matrix& second, Matrix& result);

#endif
